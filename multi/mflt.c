/* MULTIFILTER (OctaZach 253): on a MULTI track whose FX1 is FILTER, every voice gets its own filter
 * and its own filter envelope, run in MULTI's ColdFire render before the voices are summed
 * (mu_call), and the DSP's FILTER is held open (mflt_dsp).
 *
 * The filter is stock FILTER's band: a highpass at BASE and a lowpass at BASE + WIDTH, each edge its
 * own resonance (QHP, QLP) and slope (12 dB: one state-variable stage; 24 dB: two). The envelope
 * (ATK DEC SUS REL, Q16) moves the band by DPTH (bipolar, 64 = none, +-10 octaves at full scale);
 * KEYT 0..127 is 0..200 % key tracking around C4 (64 ~ 100 %: the band follows the note 1:1); VEL
 * adds velocity to DPTH (no note velocity reaches MULTI yet: velocity is taken as 127).
 *
 * Parameters (mflt_fill, the one place that says where they come from; the UI is not final):
 * DEC SUS REL BASE WIDTH DPTH from FX1's main knobs A..F in the live lane (0x80000810 + 72 t +
 * 18..23, locks included); ATK (the LEVEL knob), QHP QLP, SHP SLP (slopes), KEYT, VEL from
 * FX1's SETUP bytes and the FLEX TSNS byte (255, mflt_fill).
 *
 * Signal: a track's render buffer holds SOURCE frames (stereo, PCM << 16), which the DSP resamples by
 * the primary's increment (Q26), so the buffer's rate is 44100 * inc / 2^26 and the coefficients
 * follow it. Each edge is the trapezoidal (TPT) state-variable filter: stable to Nyquist. Values run
 * at PCM << 10 (36 dB of headroom for resonance); coefficients Q31, updated once a chunk; the
 * per-sample loop is EMAC assembly (mflt_stages). No 64-bit C arithmetic (no libgcc). */
#define U8(a) (*(volatile unsigned char *)(a))
#define U32(a) (*(volatile unsigned *)(a))
#define DATA __attribute__((section(".data")))
typedef unsigned int u32;
typedef unsigned char u8;

#define PART() (U32(0x46c82456u) + 6322u * (U8(0x100b14cfu) & 3u))
#define LANE(t, k) U8(0x80000810u + 72u * (t) + (k))
#define FX1_FILTER 4u

enum { E_OFF, E_ATK, E_DEC, E_SUS, E_REL };
extern unsigned char mu_env_st[64], mu_env_fast[64];

/* per track: ATK, QHP, QLP, SHP, SLP (slopes: 0 12 dB, else 24 dB), KEYT, VEL */
enum { X_ATK, X_QHP, X_QLP, X_SHP, X_SLP, X_KEYT, X_VEL, X_N };
u8 mflt_ext[8][8] DATA = {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}};

struct mflt_par { u8 on, atk, dec, sus, rel, base, width, depth, qhp, qlp, shp, slp, keyt, vel;
                  u32 s_atk, s_dec, s_rel, susv;          /* Q10: once a chunk: the envelope's steps, */
                  int dep, ph0, pl0; };                   /* the depth, the band's edges before ENV / KEYT */
static struct mflt_par par[8] DATA;

/* per voice (t * 8 + v): the envelope, the note (for KEYT), the filter states [ch][stage][2] */
static u32 fe_lvl[64] DATA;
static u8 fe_st[64] DATA, fe_note[64] DATA;
static int fs[64][2][4][2] DATA;
struct stage;
static u8 sc_key[64] DATA;
/* Q10: each voice's KEYT offset (its note's, 1/64 octave) and the KEYT it was made with + 1, 0 none */
static int kt_val[64] DATA;
static u8 kt_key[64] DATA;
/* Q10: each voice's coefficients are recomputed only when what they are made from changes: per edge
 * (0 HP, 1 LP) 1 << 31 | slope << 23 | Q << 16 | L (16 bits); 0 none kept */
static u32 sc_sig[64][2] DATA;
#define DTCN0 (*(volatile u32 *)0xfc07000cu)
/* R1: one load figure for all of MULTI: DTCN0 counts (4096 a chunk) of MULTI's render over every MULTI
 * track of the chunk, the primary's stock render and the last voice's filter and mix included
 * (mflt_begin / mflt_end around each track's render in mu_call). The guards, the voice cap and the AMP
 * page's CPU readout all read it. Per voice with MULTIFILTER on: the primary ~8 %, an extension ~13 %;
 * the OS's own work is ~38 %, so a fifth filtered voice is the freeze. */
#define MU_TSOFT 1802u                         /* releasing voices fade past ~44 % */
#define MU_THARD 2130u                         /* any extension past ~52 % */
static u32 mu_t0 DATA, mu_sum DATA;            /* this track's start; the chunk's finished tracks */
u32 mflt_chunk DATA, mflt_gseen[8] DATA;       /* chunks rendered; the render guard's last fade */
u32 mflt_elshow DATA;                          /* the peak of the last second, for the AMP page */
static u32 mflt_elpk DATA, mflt_pkn DATA;
static u32 mflt_elnow DATA, mflt_ellast DATA;
/* The voice cap. The renderer runs in the frame interrupt (362.8 us a 16-sample frame). A new note
 * takes a free voice while the last chunk's MULTI work was under MU_TCAP, or while fewer than
 * MU_TCAP_MIN voices sound on all MULTI tracks; else it takes the quietest sounding one (declicked),
 * so the load stops growing at the note, not mid-sound. Past MU_THARD it always takes the quietest. */
#define MU_TCAP 1640u                          /* ~40 % of a chunk */
#define MU_TCAP_MIN 4u
u32 mflt_cap(u32 t) {
    if (t > 7 || mflt_ellast <= MU_TCAP) return 0;
    if (mflt_ellast > MU_THARD) return 1;
    u32 n = 0;
    for (u32 x = 0; x < 64; x++) if (mu_env_st[x] != E_OFF) n++;
    return n >= MU_TCAP_MIN;
}
/* Q9 timing build: DTCN0 counts by phase over all MULTI tracks (multi.s TBEG / TEND), a second's sum
 * shown in turn on the AMP page's F cell (mf.c). 0 TOT (MULTI's render), 1 PRI (the primary's stock
 * render), 2 ENV (envelope steps), 3 REXT (.render_ext), 4 RND (its stock renders), 5 FLT (mflt_run),
 * 6 MIX (gain and mix), 7 voice-chunks (a count). */
u32 mt_ts[8] DATA, mt_acc[8] DATA, mt_show[8] DATA;
static u32 mt_win DATA;
static u32 tg_last DATA;

static u32 env_step(u32 v);
static void mflt_fill(u32 t) {
    struct mflt_par *p = &par[t];
    p->on = U8(PART() + 0x8ed80u + t) == FX1_FILTER;
    p->dec = LANE(t, 18) & 127u; p->sus = LANE(t, 19) & 127u; p->rel = LANE(t, 20) & 127u;
    p->base = LANE(t, 21) & 127u; p->width = LANE(t, 22) & 127u; p->depth = LANE(t, 23) & 127u;
    /* 255: FX1's SETUP bytes (lane 50..55: VEL, HPQ, LPQ, HP slope, LP slope, KEYT) and ATK in the
     * track's FLEX TSNS byte (lane 0x25), stored ATK + 64 (mf.c) */
    p->atk = (LANE(t, 0x25) + 64u) & 127u;
    p->vel = LANE(t, 50) & 127u; p->qhp = LANE(t, 51) & 127u; p->qlp = LANE(t, 52) & 127u;
    p->shp = LANE(t, 53) == 1u; p->slp = LANE(t, 54) == 1u; p->keyt = LANE(t, 55) & 127u;
    p->s_atk = env_step(p->atk); p->s_dec = env_step(p->dec); p->s_rel = env_step(p->rel);
    p->susv = p->sus * 65536u / 127u;
    int dep = (int)p->depth - 64 + (int)((p->vel * 127u) / 254u) * (p->depth >= 64 ? 1 : -1);
    p->dep = dep > 64 ? 64 : dep < -64 ? -64 : dep;
    p->ph0 = (int)p->base * 640 / 127;
    p->pl0 = ((int)p->base + (int)p->width) * 640 / 127;
}

/* A new primary on track t (owner: its key, 0xff none); the old one moved to extension slot e (0..6),
 * 255 none. Called with mu_env_press's arguments, after it. */
static u8 mu_trig[8] DATA;
void mflt_press(u32 t, u32 owner, u32 e) {
    if (t > 7) return;
    mu_trig[t] = 1;                              /* 261: the next chunk's jump is declicked */
    u32 b = t * 8u;
    if (e < 7u) {
        u32 x = b + 1u + e;
        fe_lvl[x] = fe_lvl[b]; fe_st[x] = fe_st[b]; fe_note[x] = fe_note[b];
        sc_key[x] = 0; sc_sig[x][0] = sc_sig[x][1] = 0; kt_key[x] = 0;
        int *s = &fs[b][0][0][0], *d = &fs[x][0][0][0];
        for (u32 i = 0; i < 16; i++) d[i] = s[i];
    }
    int n = 60;                                  /* the note for KEYT: a MIDI note, else a panel key */
    if (owner >= 0x88u && owner < 0xffu) n = (int)owner - 0x80;    /* MIDI: 0x80 + note (8..126) */
    else if (owner < 136u) n = 60 + (int)owner - 12;                /* panel: key 12 = the sample's note */
    if (n < 0) n = 0;
    if (n > 127) n = 127;
    fe_note[b] = (u8)n;
    fe_lvl[b] = 0; fe_st[b] = E_ATK; sc_key[b] = 0; sc_sig[b][0] = sc_sig[b][1] = 0; kt_key[b] = 0;
    int *s = &fs[b][0][0][0];
    for (u32 i = 0; i < 16; i++) s[i] = 0;
}

static u32 env_step(u32 v) {                     /* MULTI ADSR's curve: 0.3 v^2 + 1 ms over the range */
    if (!v) return 65536u;
    u32 chunks = (v * v * 3u * 2756u) / 10000u + 3u;
    return 65536u / chunks + 1u;
}

static u32 fenv(u32 t, u32 x) {
    const struct mflt_par *p = &par[t];
    u32 l = fe_lvl[x], sus = p->susv;
    u8 a = mu_env_st[x];
    if (a == E_OFF) { fe_st[x] = E_OFF; fe_lvl[x] = 0; return 0; }
    if (a == E_REL && fe_st[x] != E_REL && fe_st[x] != E_OFF) fe_st[x] = E_REL;
    switch (fe_st[x]) {
    case E_ATK: {
        u32 s = p->s_atk;
        l = l + s >= 65536u ? 65536u : l + s;
        if (l >= 65536u) fe_st[x] = E_DEC;
        break;
    }
    case E_DEC: {
        u32 s = p->s_dec;
        if (l <= sus + s) { l = sus; fe_st[x] = E_SUS; } else l -= s;
        break;
    }
    case E_SUS:
        l = sus;
        break;
    case E_REL: {
        u32 s = p->s_rel;
        if (l <= s) { l = 0; fe_st[x] = E_OFF; } else l -= s;
        break;
    }
    default:
        l = 0;
    }
    fe_lvl[x] = l;
    return l;
}

/* 2^(i/64), Q16 */
static const unsigned short ex2[64] = {
    0, 714, 1435, 2164, 2902, 3647, 4400, 5162, 5932, 6710, 7496, 8292, 9096, 9908, 10730, 11560,
    12400, 13249, 14106, 14974, 15850, 16737, 17633, 18538, 19454, 20379, 21315, 22260, 23216, 24183, 25160, 26148,
    27146, 28155, 29175, 30207, 31249, 32303, 33369, 34446, 35534, 36635, 37747, 38872, 40009, 41158, 42320, 43495,
    44682, 45882, 47095, 48322, 49562, 50815, 52082, 53363, 54658, 55966, 57289, 58627, 59979, 61346, 62727, 64124};
/* tan(pi 2^(L/64)), Q16, L = -320, -316 .. -68 */
static const u32 tanq[64] = {
    6455, 6742, 7043, 7358, 7686, 8030, 8389, 8765, 9158, 9569, 9999, 10449, 10920, 11413, 11929, 12470,
    13036, 13629, 14251, 14903, 15587, 16305, 17058, 17849, 18681, 19555, 20475, 21443, 22464, 23540, 24676, 25876,
    27146, 28491, 29917, 31432, 33043, 34761, 36595, 38559, 40665, 42932, 45379, 48028, 50909, 54054, 57504, 61311,
    65536, 70260, 75584, 81643, 88613, 96737, 106352, 117946, 132251, 150415, 174351, 207501, 256746, 338141, 499842, 982619};

/* 64 log2(x), x > 0 (the increment) */
static int log2_64(u32 x) {
    int n = 31;
    while (!(x & 0x80000000u)) { x <<= 1; n--; }
    u32 m = (x >> 15) & 0xffffu;                 /* the mantissa's fraction, Q16 */
    int f = 0;                                   /* the largest i with ex2[i] <= m */
    for (int s = 32; s; s >>= 1) if (f + s < 64 && ex2[f + s] <= m) f += s;
    return n * 64 + f;
}

/* g = tan(pi w), w = 2^(L/64) the cutoff over the buffer's rate; Q16 */
static u32 g_of(int L) {
    if (L > -68) L = -68;
    if (L >= -320) {
        u32 i = (u32)(L + 320), k = i >> 2, fr = i & 3u;
        if (k >= 63) return tanq[63];
        return tanq[k] + (((tanq[k + 1] - tanq[k]) * fr) >> 2);
    }
    int e = L + 24 * 64;                         /* w in Q24 */
    if (e < 0) return 0;
    u32 m = 65536u + ex2[e & 63], sh = (u32)e >> 6;
    u32 w = sh >= 16u ? m << (sh - 16u) : m >> (16u - sh);
    return (w * 3217u) >> 18;                    /* pi w, Q16 */
}

/* a stage's coefficients, Q31: a1 a2 a3 the TPT SVF's, b1 = k/2 a1, b2 = k/2 a2 (the highpass's k v1) */
struct stage { u32 a1, a2, a3, b1, b2; };
static struct stage sc[64][2][2] DATA;          /* 258: each voice's coefficients, kept a chunk */
static void coef(struct stage *c, u32 g, u32 k) {
    u32 gg = g < 65536u ? (g * g) >> 16 : (g >> 8) * (g >> 8);
    u32 gk = g < 32768u ? (g * k) >> 16 : (g >> 8) * (k >> 8);
    u32 den = 65536u + gg + gk;
    u32 a1 = 0xffffffffu / den;
    if (a1 > 65535u) a1 = 65535u;
    u32 a2 = (g * a1) >> 16;
    if (a2 > 65535u) a2 = 65535u;
    u32 ka = (k * a2) >> 16;
    int a3 = 65536 - (int)a1 - (int)ka;
    if (a3 < 0) a3 = 0;
    if (a3 > 65535) a3 = 65535;
    u32 kh = k >> 1;
    c->a1 = a1 << 15; c->a2 = a2 << 15; c->a3 = (u32)a3 << 15;
    c->b1 = (kh * a1) >> 1; c->b2 = (kh * a2) >> 1;
}

/* A voice's stages over n frames (stride 8 bytes), in place, on the EMAC (signed fractional, saturating:
 * MACSR 0xa0, as stock's render sets it; saved and restored here; the accumulators are not live across
 * MULTI's render calls, stock's render clobbers them too). Per stage:
 *   v3 = x - ic2, v1 = a1 ic1 + a2 v3, v2 = ic2 + a2 ic1 + a3 v3, ic1 = 2 v1 - ic1, ic2 = 2 v2 - ic2;
 *   lowpass v2, highpass x - 2 (b1 ic1 + b2 v3) - v2.
 * mflt_stages(b, n, st, c, plan): st the voice's states (stage i at st + 2 i: ic1, ic2), c its
 * coefficients (stage i at c + i); plan a byte a stage from the low end, 0x80 | mode << 2 | i, ended by
 * a byte without 0x80. mode bit 0 highpass, bit 1 the first stage (262: x = (left >> 7) + (right >> 7),
 * the stereo frame summed to mono at PCM << 16 >> 6), bit 2 the last (out clamped to 26 bits, << 6
 * back to PCM << 16, written to left and right).
 * Q10: one call a voice (was one a stage), the loop two frames a pass with the states alternating
 * between d1 / d2 and d4 / d5 (no moves back); the arithmetic and its order are 253's. */
void mflt_stages(int *b, u32 n, int *st, const struct stage *c, u32 plan);
__asm__(
"	.text\n"
"	.macro MF_BODY hp, out, first, i1, i2, v1, v2\n"
"	move.l (%a0),%d0\n"
"	.if \\first\n"
"	asr.l #7,%d0\n"
"	move.l 4(%a0),%d3\n"
"	asr.l #7,%d3\n"
"	add.l %d3,%d0\n"
"	.endif\n"
"	move.l %d0,%d3\n"
"	sub.l \\i2,%d3\n"
"	mac.l %a3,\\i1,%acc0\n"
"	mac.l %a4,\\i1,%acc1\n"
"	.if \\hp\n"
"	mac.l %a6,\\i1,%acc2\n"
"	.endif\n"
"	mac.l %a4,%d3,%acc0\n"
"	mac.l %a5,%d3,%acc1\n"
"	.if \\hp\n"
"	mac.l %d6,%d3,%acc2\n"
"	.endif\n"
"	movclr.l %acc0,\\v1\n"
"	movclr.l %acc1,\\v2\n"
"	add.l \\i2,\\v2\n"
"	.if \\hp\n"
"	sub.l \\v2,%d0\n"
"	movclr.l %acc2,%d3\n"
"	sub.l %d3,%d0\n"
"	sub.l %d3,%d0\n"
"	.else\n"
"	move.l \\v2,%d0\n"
"	.endif\n"
"	.if \\out\n"
"	cmp.l #0x01ffffff,%d0\n"
"	ble.s 3f\n"
"	move.l #0x01ffffff,%d0\n"
"3:	cmp.l #-0x2000000,%d0\n"
"	bge.s 4f\n"
"	move.l #-0x2000000,%d0\n"
"4:	asl.l #6,%d0\n"
"	move.l %d0,4(%a0)\n"
"	.endif\n"
"	move.l %d0,(%a0)\n"
"	addq.l #8,%a0\n"
"	add.l \\v1,\\v1\n"
"	sub.l \\i1,\\v1\n"
"	add.l \\v2,\\v2\n"
"	sub.l \\i2,\\v2\n"
"	.endm\n"
"	.macro MF_LOOP hp, out, first\n"
"	move.l 56(%sp),%d0\n"
"	btst #0,%d0\n"
"	beq.w 2f\n"
"	MF_BODY \\hp, \\out, \\first, %d1, %d2, %d4, %d5\n"
"	move.l %d4,%d1\n"
"	move.l %d5,%d2\n"
"	cmpa.l %a2,%a0\n"
"	beq.w 9f\n"
"2:\n"
"1:	MF_BODY \\hp, \\out, \\first, %d1, %d2, %d4, %d5\n"
"	MF_BODY \\hp, \\out, \\first, %d4, %d5, %d1, %d2\n"
"	cmpa.l %a2,%a0\n"
"	bne.w 1b\n"
"	bra.w 9f\n"
"	.endm\n"
"	.align 2\n"
"	.global mflt_stages\n"
"mflt_stages:\n"
"	lea -48(%sp),%sp\n"
"	movem.l %d2-%d7/%a2-%a6,(%sp)\n"
"	move.l %macsr,%d0\n"
"	move.l %d0,44(%sp)\n"
"	move.l #0xa0,%d0\n"
"	move.l %d0,%macsr\n"
"	tst.l 56(%sp)\n"
"	beq.w 20f\n"
"	move.l 68(%sp),%d7\n"
"5:	btst #7,%d7\n"
"	beq.w 20f\n"
"	move.l %d7,%d0\n"
"	andi.l #3,%d0\n"
"	move.l %d0,%d3\n"
"	lsl.l #3,%d3\n"
"	movea.l 60(%sp),%a1\n"
"	adda.l %d3,%a1\n"
"	lsl.l #2,%d0\n"
"	move.l %d0,%d3\n"
"	lsl.l #2,%d3\n"
"	add.l %d3,%d0\n"
"	movea.l 64(%sp),%a2\n"
"	adda.l %d0,%a2\n"
"	movea.l (%a2),%a3\n"
"	movea.l 4(%a2),%a4\n"
"	movea.l 8(%a2),%a5\n"
"	movea.l 12(%a2),%a6\n"
"	move.l 16(%a2),%d6\n"
"	movea.l 52(%sp),%a0\n"
"	move.l 56(%sp),%d0\n"
"	lsl.l #3,%d0\n"
"	lea (%a0,%d0.l),%a2\n"
"	move.l (%a1),%d1\n"
"	move.l 4(%a1),%d2\n"
"	movclr.l %acc0,%d0\n"
"	movclr.l %acc1,%d0\n"
"	movclr.l %acc2,%d0\n"
"	move.l %d7,%d3\n"
"	lsr.l #2,%d3\n"
"	andi.l #7,%d3\n"
"	beq.w 10f\n"
"	cmpi.l #1,%d3\n"
"	beq.w 11f\n"
"	cmpi.l #4,%d3\n"
"	beq.w 12f\n"
"	cmpi.l #2,%d3\n"
"	beq.w 13f\n"
"	cmpi.l #3,%d3\n"
"	beq.w 14f\n"
"	cmpi.l #6,%d3\n"
"	beq.w 15f\n"
"	cmpi.l #7,%d3\n"
"	beq.w 16f\n"
"	MF_LOOP 1, 1, 0\n"
"10:	MF_LOOP 0, 0, 0\n"
"11:	MF_LOOP 1, 0, 0\n"
"12:	MF_LOOP 0, 1, 0\n"
"13:	MF_LOOP 0, 0, 1\n"
"14:	MF_LOOP 1, 0, 1\n"
"15:	MF_LOOP 0, 1, 1\n"
"16:	MF_LOOP 1, 1, 1\n"
"9:	move.l %d1,(%a1)\n"
"	move.l %d2,4(%a1)\n"
"	lsr.l #8,%d7\n"
"	bra.w 5b\n"
"20:	move.l 44(%sp),%d0\n"
"	move.l %d0,%macsr\n"
"	movem.l (%sp),%d2-%d7/%a2-%a6\n"
"	lea 48(%sp),%sp\n"
"	rts\n"
);

/* MULTI's render of track t starts (mu_call, before the primary's render). DTCN0 runs at 11.2896 MHz
 * (256 fs): a render chunk (16 samples) is 4096 counts. The chunk's first MULTI track opens the chunk:
 * the load of the one before for mflt_cap, the second's peak and phase sums for the AMP page. */
void mflt_begin(u32 t) {
    if (t <= tg_last) {
        mflt_chunk++;
        if (++mt_win >= 2756u) {                         /* a second's phase sums */
            mt_win = 0;
            for (u32 i = 0; i < 8; i++) { mt_show[i] = mt_acc[i]; mt_acc[i] = 0; }
        }
        if (++mflt_pkn >= 2756u) { mflt_pkn = 0; mflt_elshow = mflt_elpk; mflt_elpk = 0; }
        mflt_ellast = mflt_elnow; mflt_elnow = 0; mu_sum = 0;
    }
    tg_last = t; mu_t0 = DTCN0;
}

/* ... and ends, every voice mixed */
void mflt_end(u32 t) {
    (void)t;
    mu_sum += DTCN0 - mu_t0; mu_t0 = DTCN0;
    mflt_elnow = mu_sum;
    if (mu_sum > mflt_elpk) mflt_elpk = mu_sum;
}

/* k (Q16) from Q 0..127: 12 dB 1.414 .. 0.05; 24 dB, the resonant stage 0.765 .. 0.05 (the other 1.848) */
#define K12(q) (92682u - (q) * 704u)
#define K24(q) (50135u - (q) * 369u)
#define K24A 121110u

/* Voice v (0 primary, 1..7 extension) of MULTI track t: buf, n stereo source frames (PCM << 16),
 * inc the primary's increment (Q26). In place, before the voice is mixed. */
void mflt_run(u32 t, u32 v, int *buf, u32 n, u32 inc) {
    if (t > 7 || v > 7) return;
    if (v == 0) mflt_fill(t);
    const struct mflt_par *p = &par[t];
    /* The render guard: MULTI's work this chunk up to this voice (rendered, not yet filtered or
     * mixed). Past MU_TSOFT a voice in its release fades out (MULTI's ~2 ms release); past MU_THARD
     * any extension does: notes are dropped before the ColdFire misses the audio (the freeze, its
     * output looping). */
    if (v && mu_env_st[t * 8u + v] != E_OFF) {
        u32 el = mu_sum + (DTCN0 - mu_t0);
        mflt_elnow = el;
        if (el > mflt_elpk) mflt_elpk = el;
        if (el > MU_THARD || (el > MU_TSOFT && mu_env_st[t * 8u + v] == E_REL)) {
            mu_env_st[t * 8u + v] = E_REL; mu_env_fast[t * 8u + v] = 1;
            mflt_gseen[t] = mflt_chunk;               /* the UI's '!' for a second */
        }
    }
    if (!p->on || !n || !inc) return;
    u32 x = t * 8u + v;
    u32 e = fenv(t, x);
    if (mu_env_st[x] == E_OFF) return;

    /* the band in 1/64 octave over 20 Hz: BASE 0..640, the LP BASE + WIDTH */
    int sh = (int)(((int)(e >> 4) * p->dep * 10) >> 12);                  /* e Q16: 640 * e * dep / 64 */
    if (kt_key[x] != (u8)(p->keyt + 1u)) {                              /* 64 / 12 a semitone, 0..200 % */
        kt_key[x] = (u8)(p->keyt + 1u);
        kt_val[x] = ((int)fe_note[x] - 60) * (int)p->keyt * 128 / (12 * 127);
    }
    sh += kt_val[x];
    int ph = p->ph0 + sh;
    int pl = p->pl0 + sh;
    int do_hp = ph > 0, do_lp = pl < 640;
    if (!do_hp && !do_lp) return;

    /* L = 64 log2(fc / rate): 20 Hz over 44100 * inc / 2^26 */
    static u32 inc_k[8] DATA;                   /* 262: log2 only when the track's rate changes */
    static int lr_k[8] DATA;
    if (inc != inc_k[t]) { inc_k[t] = inc; lr_k[t] = log2_64(inc) - 26 * 64; }
    int lr = lr_k[t];                                                   /* 64 log2(inc) */
    int L0 = -711 - lr;
    u32 ns[2] = {p->shp ? 2u : 1u, p->slp ? 2u : 1u};
    struct stage (*s)[2] = sc[x];
    u32 key = 1u | (u32)do_hp << 1 | (u32)do_lp << 2 | ns[0] << 3 | ns[1] << 5;
    /* 263: an edge switched on starts from where its output meets the signal, not from an old state:
     * the highpass from rest (it passes the signal), the lowpass at the signal (turning WDTH down
     * past full brought the LP in from 0: a click) */
    u32 was = sc_key[x];
    if (was) {
        if (do_hp && !(was & 2u)) { int *h = &fs[x][0][0][0]; h[0] = h[1] = h[2] = h[3] = 0; }
        if (do_lp && !(was & 4u)) {
            int x0 = do_hp ? 0 : (buf[0] >> 7) + (buf[1] >> 7);
            int *l = &fs[x][0][2][0]; l[0] = 0; l[1] = x0; l[2] = 0; l[3] = x0;
        }
    }
    sc_key[x] = (u8)key;
    /* Q10: coefficients when the edge's cutoff, Q or slope changed (269 recomputed them every chunk:
     * the same values while the envelope holds) */
    if (do_hp) {
        u32 sig = 0x80000000u | (ns[0] - 1u) << 23 | (u32)p->qhp << 16 | ((u32)(L0 + ph) & 0xffffu);
        if (sc_sig[x][0] != sig) {
            sc_sig[x][0] = sig;
            u32 g = g_of(L0 + ph);
            if (ns[0] == 1) coef(&s[0][0], g, K12(p->qhp));
            else { coef(&s[0][0], g, K24A); coef(&s[0][1], g, K24(p->qhp)); }
        }
    } else sc_sig[x][0] = 0;
    if (do_lp) {
        u32 sig = 0x80000000u | (ns[1] - 1u) << 23 | (u32)p->qlp << 16 | ((u32)(L0 + pl) & 0xffffu);
        if (sc_sig[x][1] != sig) {
            sc_sig[x][1] = sig;
            u32 g = g_of(L0 + pl);
            if (ns[1] == 1) coef(&s[1][0], g, K12(p->qlp));
            else { coef(&s[1][0], g, K24A); coef(&s[1][1], g, K24(p->qlp)); }
        }
    } else sc_sig[x][1] = 0;

    /* PCM << 16; one channel (Zach, 254: mono samples): a stereo source is summed to mono by the first
     * stage, the last writes both sides. Stage i (0..1 HP, 2..3 LP) at fs[x][0][i], sc[x][i / 2][i & 1]. */
    u32 last = (do_lp ? 2u + ns[1] : ns[0]) - 1u;
    u32 plan = 0, sh8 = 0, first = 2u;
    if (do_hp) for (u32 k = 0; k < ns[0]; k++) {
        plan |= (0x80u | (1u | first | (k == last ? 4u : 0u)) << 2 | k) << sh8;
        sh8 += 8; first = 0;
    }
    if (do_lp) for (u32 k = 0; k < ns[1]; k++) {
        plan |= (0x80u | (first | (2u + k == last ? 4u : 0u)) << 2 | (2u + k)) << sh8;
        sh8 += 8; first = 0;
    }
    mflt_stages(buf, n, &fs[x][0][0][0], &s[0][0], plan);
}

/* After the frame builder's copy (mu_dsp_hook): a MULTIFILTER track's DSP FILTER is open (BASE 0,
 * WDTH 127, Q 0, DPTH 64 = none, ATK 0, DEC 64). rec = 0x80000110 + ping + 0x40 t, FX1's knobs at
 * +0xc.. as value << 8. */
void mflt_dsp(u32 ping) {
    u32 part = PART();
    for (u32 t = 0; t < 8; t++) {
        if (U8(part + 0x8eda2u + t) != 5u || U8(part + 0x8ed80u + t) != FX1_FILTER) continue;
        volatile unsigned short *r = (volatile unsigned short *)(0x80000110u + ping + 0x40u * t + 0xcu);
        r[0] = 0; r[1] = 127u << 8; r[2] = 0; r[3] = 64u << 8; r[4] = 0; r[5] = 64u << 8;
        /* 257: and FX1's SETUP bytes (rec + 0x24..0x29, stock FILTER's HP LP ENV HOLD Q DIST) at stock's
         * defaults: they hold MULTIFILTER's VEL HPQ LPQ slopes KEYT, and KEYT reached the DSP as DIST */
        volatile unsigned char *b = (volatile unsigned char *)(0x80000110u + ping + 0x40u * t + 0x24u);
        b[0] = 0; b[1] = 0; b[2] = 1; b[3] = 0; b[4] = 3; b[5] = 0;
    }
}

/* ---- 261: MULTI's declick. A note on a MULTI track (a voice taken while it sounded, the primary's
 * handoff, a sample starting mid-wave) made the track's mix jump between two chunks and click. The
 * jump goes into an offset added to the track's mix, decaying by 1/32 a frame (to -40 dB in ~150
 * source frames, ~3.4 ms at the sample's own rate): the jump becomes a short slope. */
static int mu_dc[8][2] DATA;
static int sat_add(int a, int b) {
    int s = (int)((u32)a + (u32)b);
    if (a >= 0 && b >= 0 && s < 0) return 0x7fff0000;
    if (a < 0 && b < 0 && s >= 0) return (int)0x80000000u;
    return s;
}
/* after the track's mix. A chunk after a note (mu_trig, set at every press): the jump from the last
 * chunk's final frame to this chunk's first is the cut (a voice taken, the primary's handoff, a
 * sample starting mid-wave) and goes into the offset, so the mix starts where it left off; the offset
 * decays. 1.0: the new note's own first frame is part of the jump, and starts from the old level. */
static int mu_out[8][2] DATA;
void mu_dc_apply(u32 t, int *buf, u32 n) {
    if (t > 7 || !n) return;
    int l = mu_dc[t][0], r = mu_dc[t][1];
    if (mu_trig[t]) {
        mu_trig[t] = 0;
        l = mu_out[t][0] - buf[0]; r = mu_out[t][1] - buf[1];
    }
    if (l || r) {
        for (u32 i = 0; i < n; i++) {
            buf[2 * i] = sat_add(buf[2 * i], l); buf[2 * i + 1] = sat_add(buf[2 * i + 1], r);
            l -= l >> 5; r -= r >> 5;
        }
        if (l > -0x10000 && l < 0x10000) l = 0;          /* under one PCM step: done */
        if (r > -0x10000 && r < 0x10000) r = 0;
    }
    mu_dc[t][0] = l; mu_dc[t][1] = r;
    mu_out[t][0] = buf[2 * n - 2]; mu_out[t][1] = buf[2 * n - 1];
}
