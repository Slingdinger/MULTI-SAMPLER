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
typedef unsigned short u16;

/* S9: the Part's index from mu_pidx (multi.s: read once a frame in mu_dsp_hook), not from 0x100b14cf
 * (the settings memory, CS1, not cached: a slow read) every time. mu_pcs1 0 reads it. */
extern u8 mu_pidx, mu_pcs1;
#define PART() (U32(0x46c82456u) + 6322u * ((mu_pcs1 ? mu_pidx : U8(0x100b14cfu)) & 3u))
#define LANE(t, k) U8(0x80000810u + 72u * (t) + (k))
#define FX1_FILTER 4u

enum { E_OFF, E_ATK, E_DEC, E_SUS, E_REL };
extern unsigned char mu_env_st[64], mu_env_fast[64];
extern unsigned mu_env_lvl[64];                 /* each voice's envelope level, Q16 (multi.s) */

/* per track: ATK, QHP, QLP, SHP, SLP (slopes: 0 12 dB, else 24 dB), KEYT, VEL */
enum { X_ATK, X_QHP, X_QLP, X_SHP, X_SLP, X_KEYT, X_VEL, X_N };
u8 mflt_ext[8][8] DATA = {{0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}};

struct mflt_par { u8 on, atk, dec, sus, rel, base, width, depth, qhp, qlp, shp, slp, keyt, vel;
                  u8 hp_ok, lp_ok, any;                    /* R5: an edge that can act; either */
                  u8 envm;                                 /* V2: what ENV moves: 0 both edges, 1 BASE's, 2 the top one */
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
/* S2: the three limits are cells (mu_lim: cap, soft, hard), so a host changes them on a unit (POKE) */
u16 mu_lim[4] DATA = { 1640u, 1802u, 2130u, 0u };
/* U5: the limits while a track's filter runs on the DSP (VOICE LINK): 46 / 50 / 58 %. The figure they are
 * compared with holds about 15 % that is not MULTI's (the transfer chain's handlers and stock's DELAY
 * routine interrupt the render every frame), and with the filter off the ColdFire a frame at these
 * limits ends where one at 40 / 44 / 52 % did with the filter on it. On Zach's unit (28 Nov) runs of
 * eight notes lost one or two voices to the cap at 40 % and none at 46 %, with the frames no later.
 * vl_live: chunks since a voice's slot was written for the DSP (8 = just now, 0 = none lately). */
u16 mu_lim2[4] DATA = { 1884u, 2048u, 2376u, 0u };
static u8 vl_live DATA;
#define MU_LIM(i) ((u32)(vl_live ? mu_lim2[i] : mu_lim[i]))
#define MU_TSOFT MU_LIM(1)                     /* releasing voices fade past ~44 % */
#define MU_THARD MU_LIM(2)                     /* any extension past ~52 % */
static u32 mu_t0 DATA, mu_sum DATA;            /* this track's start; the chunk's finished tracks */
u32 mflt_chunk DATA, mflt_gseen[8] DATA;       /* chunks rendered; the render guard's last fade */
u32 mflt_elshow DATA;                          /* the peak of the last second, for the AMP page */
static u32 mflt_elpk DATA, mflt_pkn DATA;
static u32 mflt_elnow DATA, mflt_ellast DATA, mflt_elavg DATA;
/* The voice cap. The renderer runs in the frame interrupt (362.8 us a 16-sample frame). A new note
 * takes a free voice while MULTI's work was under MU_TCAP, or while fewer than MU_TCAP_MIN voices
 * sound on all MULTI tracks; else it takes the quietest sounding one (declicked), so the load stops
 * growing at the note, not mid-sound. The work is the chunks' running average (mflt_elavg, a quarter
 * of each chunk's difference: about four chunks). R7: before, the last chunk alone, and the chunk
 * before a chord's later notes holds the earlier notes' starts (a stock render for each new record),
 * so the cap took voices from a chord the steady load had room for. One chunk past MU_THARD still
 * takes the quietest at once. */
#define MU_TCAP MU_LIM(0)                      /* ~40 % of a chunk */
/* U7: how late the frame interrupt is running, the thing a freeze is made of. mu_late: the lateness of
 * this frame's entry in DMA timer 3 counts (47,891 a frame), summed from the gaps between entries
 * (REMOTE's trace): a gap over a frame's length adds, one under it takes away, never below 0. On Zach's unit
 * (U5, 28 Nov 2026) an arpeggio with chords over it, eight voices, froze twice: MULTI's work reached
 * 57 % of a chunk, a frame ended at 101.8 %, several note starts in a row each made the next entry
 * later, and stock's last transfer to the DSP never finished (the frame interrupt stays masked until
 * it does: the output loops). The limits above look at MULTI's own work in the chunk before; this
 * looks at the frame itself. Past mu_latelim[0] (15 % of a frame) a new note takes the quietest voice
 * and releasing voices fade; past mu_latelim[1] (22 %) every extension fades, as past MU_THARD. The DSP
 * stops taking stock's blocks at about 150 us (41 %) late with stock's chain; VOICE LINK's block makes
 * the chain up to 41 us longer. */
u32 mu_late DATA, mu_latemax DATA;
static u32 lt_acc DATA, lt_per DATA;
u32 mu_latelim[2] DATA = { 0x7fffffffu, 0x7fffffffu };   /* V1: off (see mflt_begin) */
#define MU_TCAP_MIN 4u
static u32 mu_hcap DATA;                       /* S2: the cap's yeses, for the history */
u32 mflt_cap(u32 t) {
    if (t > 7) return 0;
    if (mflt_ellast > MU_THARD || mu_late > mu_latelim[0]) { mu_hcap++; return 1; }
    if (mflt_elavg <= MU_TCAP) return 0;
    u32 n = 0;
    for (u32 x = 0; x < 64; x++) if (mu_env_st[x] != E_OFF) n++;
    if (n >= MU_TCAP_MIN) mu_hcap++;
    return n >= MU_TCAP_MIN;
}
/* Q9 timing build: DTCN0 counts by phase over all MULTI tracks (multi.s TBEG / TEND), a second's sum
 * shown in turn on the AMP page's F cell (mf.c). 0 TOT (MULTI's render), 1 PRI (the primary's stock
 * render), 2 ENV (envelope steps), 3 REXT (.render_ext), 4 RND (its stock renders), 5 FLT (mflt_run),
 * 6 MIX (gain and mix), 7 voice-chunks (a count). */
u32 mt_ts[8] DATA, mt_acc[8] DATA, mt_show[8] DATA;
/* S6: sixteen more over the parts of an extension's chunk (multi.s PBEG / PEND), the same second */
u32 mp_ts[16] DATA, mp_acc[16] DATA, mp_show[16] DATA;
static u32 mt_win DATA;
/* S1: the phases are timed only while the AMP page's F cell shows one (mt_on, set by mf.c): about a
 * dozen timer reads a voice otherwise spent for nothing. The cell's first reading needs none of them:
 * the second's peak (mflt_elshow) and average (mflt_avshow) of the load the guards measure. */
u8 mt_on DATA;
u32 mflt_avshow DATA;
static u32 mflt_avsum DATA;
static u32 tg_last DATA;
/* S2: a second's figures kept for a host (REMOTE's PEEK over USB), the last 128 seconds: record
 * mu_hist.head & 127 is being written next. pk / av: MULTI's own work, worst chunk and average (DTCN0
 * counts, 4096 a chunk). With REMOTE's trace of the frame interrupt's entries (DMA timer 3, 132 MHz,
 * 47,891 a frame; halved here): ivmax the longest gap between two entries and late the gaps over
 * 1.05 frames (the frame before overran); flmax / flav the time from the entry to the end of MULTI's
 * render, fbav to its start. vmax voices in a chunk, notes pressed, capyes notes the cap answered yes
 * to, cuts sounding voices overwritten, ghard / gsoft the render guard's fades, pkv / pkn the voices
 * and the notes pressed in the worst chunk. */
struct mu_hrec { u32 sec; u16 pk, av, ivmax, late; u8 vmax, notes, capyes, cuts, ghard, gsoft, timed, pkv;
                 u16 flmax, flav, fbav; u8 pkn, x0; u32 x1; };
struct mu_hist_t { u32 magic, head; struct mu_hrec r[128]; };
struct mu_hist_t mu_hist DATA;
static u32 h_sec DATA, h_ivmax DATA, h_late DATA, h_vmax DATA, h_notes DATA, h_cuts DATA;
static u32 h_gh DATA, h_gs DATA, h_vn DATA, h_pkel DATA, h_pkv DATA, h_pkn DATA, h_cn DATA, h_pn DATA;
static u32 h_flmax DATA, h_flsum DATA, h_fbsum DATA, h_st DATA, h_fb DATA, h_fl DATA;
extern u32 RMT_TRACE[];                        /* {count, 0, 512 x {pc, stamp}}; address 0 without REMOTE */
#define DTCN3 (*(volatile u32 *)0xfc07c00cu)
static u32 *h_trace(void) {
    u32 a = (u32)RMT_TRACE;
    __asm__("" : "+d"(a));                     /* the linker's value, not the compiler's guess */
    return (u32 *)a;
}
static u32 sat16(u32 v) { return v > 65535u ? 65535u : v; }
u8 mflt_on[8] DATA;

static u32 env_step(u32 v);
/* S7: the parameters are a function of fourteen bytes (FX1's type, thirteen of the track's lane), and
 * working them out cost about 10 us a chunk on the unit (three env_steps, four divides): now only when
 * one of the bytes changed. mu_fillc 0 works them out every chunk. */
u8 mu_fillc DATA = 1;
/* ZT: one filter for the track. With ENV at none and KEYT 0 every voice's filter has the same coefficients
 * all the time, and the filter is linear: the voices' sum through one filter is the sum of the voices each
 * through its own. So the voices are mixed as with no filter (multi.s, one pass a voice, mflt_on 0; none
 * goes to the DSP, mflt_any) and the track's mix is filtered once (mflt_mix): the cost of one voice's
 * filter whatever the voices, where each paid its own. mu_onef 0: a filter a voice, as before ZT. */
u8 mu_onef DATA = 1;
#define ONE(p) (mu_onef && (p)->any && (p)->dep == 0 && (p)->keyt == 0)
u32 mu_fill_n DATA;
static u32 fill_sig[8][4] DATA;
static unsigned short par_ver[8] DATA;           /* U3: counts mflt_fill's refills of a track's values */
static void mflt_fill(u32 t) {
    struct mflt_par *p = &par[t];
    u32 on = U8(PART() + 0x8ed80u + t) == FX1_FILTER;
    u32 s0 = (u32)LANE(t, 18) << 24 | (u32)LANE(t, 19) << 16 | (u32)LANE(t, 20) << 8 | LANE(t, 21);
    u32 s1 = (u32)LANE(t, 22) << 24 | (u32)LANE(t, 23) << 16 | (u32)LANE(t, 0x25) << 8 | LANE(t, 50);
    u32 s2 = (u32)LANE(t, 51) << 24 | (u32)LANE(t, 52) << 16 | (u32)LANE(t, 53) << 8 | LANE(t, 54);
    /* V2: what the envelope moves, a click of F on MULTIFILTER's page (mf.c): the Part's FLEX TSTR byte
     * (PLAYBACK SETUP's block, slot 4), which MULTI never plays (mu_config_tstr holds the live TSTR
     * off) and whose knob is blank on a MULTI track, as ATK is in TSNS beside it: 2 BASE alone, 3 WDTH
     * alone, anything else (stock's OFF and AUTO) both, as before V2. Saved with the Part and in a
     * MULTI preset (its SRC2 block). */
    /* W6: the choice is FX1 SETUP's ENV switch now (W9: slot F, lane 55; VEL's old byte; mf.c draws it as a switch in
     * thirds): 0 BOTH, 1 BASE, 2 WDTH. A Part that still holds V2's choice in the TSTR byte keeps it
     * until mf.c carries it over, the first time the track's page is drawn. */
    u32 em = U8(PART() + 0x8ed80u + 0x1dau + 30u * t + 6u + 4u), sw = LANE(t, 55) & 127u;
    em = sw == 1u ? 1u : sw == 2u ? 2u : em == 2u ? 1u : em == 3u ? 2u : 0u;
    u32 s3 = 0x10000u | em << 20 | (u32)LANE(t, 55) << 8 | on;
    u32 *g = fill_sig[t];
    if (mu_fillc && g[0] == s0 && g[1] == s1 && g[2] == s2 && g[3] == s3) { mflt_on[t] = p->any && !ONE(p); return; }
    g[0] = s0; g[1] = s1; g[2] = s2; g[3] = s3;
    mu_fill_n++;
    par_ver[t]++;
    p->on = on;
    p->dec = LANE(t, 18) & 127u; p->sus = LANE(t, 19) & 127u; p->rel = LANE(t, 20) & 127u;
    p->base = LANE(t, 21) & 127u; p->width = LANE(t, 22) & 127u; p->depth = LANE(t, 23) & 127u;
    /* 255: FX1's SETUP bytes (W9, lane 50..55: HP slope, LP slope, KEYT, HPQ, LPQ, the ENV switch) and ATK in the
     * track's FLEX TSNS byte (lane 0x25), stored ATK + 64 (mf.c) */
    p->atk = (LANE(t, 0x25) + 64u) & 127u;
    p->vel = LANE(t, 55) & 127u; p->qhp = LANE(t, 53) & 127u; p->qlp = LANE(t, 54) & 127u;
    p->shp = LANE(t, 50) == 1u; p->slp = LANE(t, 51) == 1u; p->keyt = LANE(t, 52) & 127u;
    p->s_atk = env_step(p->atk); p->s_dec = env_step(p->dec); p->s_rel = env_step(p->rel);
    p->susv = p->sus * 65536u / 127u;
    int dep = (int)p->depth - 64;                 /* W6: VEL (SETUP A, a fixed extra depth) is gone: A is the ENV switch */
    p->dep = dep > 64 ? 64 : dep < -64 ? -64 : dep;
    p->ph0 = (int)p->base * 640 / 127;
    p->pl0 = ((int)p->base + (int)p->width) * 640 / 127;
    /* R5: an edge at the end of its knob with no envelope depth is off, whatever key tracking adds:
     * BASE 0 is no highpass, BASE + WDTH 127 no lowpass. (With KEYT 64 every note off C4 ran a stage
     * there: a highpass at 20-80 Hz under high notes, a lowpass at 5-10 kHz over low ones, on every
     * voice of a filter left open.) A filter with no edge costs the track nothing: multi.s mixes its
     * voices in one pass (mflt_on), in stereo. */
    p->envm = (u8)em;
    p->hp_ok = !(p->base == 0 && (em == 2u || p->dep == 0));
    p->lp_ok = !((u32)p->base + (u32)p->width >= 127u && (em == 1u || p->dep == 0));
    p->any = p->on && (p->hp_ok || p->lp_ok);
    mflt_on[t] = p->any && !ONE(p);
}

/* A new primary on track t (owner: its key, 0xff none); the old one moved to extension slot e (0..6),
 * 255 none. Called with mu_env_press's arguments, after it. */
static u8 mu_trig[8] DATA;
/* U2, VOICE LINK stage 3: the filter and the gain of a MULTI track's voices run on the DSP (multi.s,
 * modules/voicelink). vl_ctl: where mflt_run writes a voice's slot for the DSP (its flags at word 0, its
 * stages' coefficients from word 20; the uncached alias of the block being built) in place of running
 * the stages here; 0: here. vl_flag: what the next slot written for a voice must tell the DSP about its
 * filter memory (1: take slot 0's first, 2: clear it): a new note's bookkeeping, mflt_press. */
unsigned short *vl_ctl DATA;
u8 vl_flag[64] DATA;
u8 vl_wrote DATA;                              /* mflt_run has a slot for the voice (multi.s clears it) */
/* U3: the slot's flags go back to multi.s in vl_fw (it writes them with the gains, one long), and the
 * coefficients are written only in a chunk that changed them, with flag $200 (the DSP keeps a copy a
 * slot). A voice whose slot was not written in the frame before (vl_fc counts frames, vl_seen the
 * voice's last) gets them again whatever changed. vl_last: the flags of the voice's last slot, without
 * the one-chunk ones; fk_ver / fk_inc what they were made from (par_ver counts mflt_fill's refills). */
unsigned short vl_fw DATA;
static u32 vl_fc DATA, vl_seen[64] DATA, fk_inc[64] DATA;
static unsigned short vl_last[64] DATA, fk_ver[64] DATA;
static u8 vl_fid DATA;
extern void mf_vg_press(u32 t, u32 owner, u32 e);
void mflt_press(u32 t, u32 owner, u32 e) {
    if (t > 7) return;
    mf_vg_press(t, owner, e);                    /* ZW: the voice's velocity and layer move with it (mf.c) */
    mu_trig[t] = 1;                              /* 261: the next chunk's jump is declicked */
    h_notes++; h_cn++;
    u32 b = t * 8u;
    if (e < 7u) {
        u32 x = b + 1u + e;
        fe_lvl[x] = fe_lvl[b]; fe_st[x] = fe_st[b]; fe_note[x] = fe_note[b];
        sc_key[x] = 0; sc_sig[x][0] = sc_sig[x][1] = 0; kt_key[x] = 0;
        int *s = &fs[b][0][0][0], *d = &fs[x][0][0][0];
        for (u32 i = 0; i < 16; i++) d[i] = s[i];
        /* the DSP's copy of that memory moves with it; a primary that never reached the DSP (a second
         * note in the same chunk) has none to take: its slot's is cleared */
        vl_flag[x] = (vl_flag[b] & 2u) ? 2u : 1u;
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
    vl_flag[b] = 2u;
}

static u32 env_step(u32 v) {                     /* MULTI ADSR's curve: 0.3 v^2 + 1 ms over the range */
    if (!v) return 65536u;
    u32 chunks = (v * v * 3u * 2756u) / 10000u + 3u;
    return 65536u / chunks + 1u;
}

extern u32 mu_g0;
static u32 fenv(u32 t, u32 x) {
    const struct mflt_par *p = &par[t];
    u32 l = fe_lvl[x], sus = p->susv;
    u8 a = mu_env_st[x];
    /* S0: a voice whose envelope just reached 0 still plays the chunk that ramps down to it (mu_g0,
     * multi.s): its filter stays where it was for that chunk */
    if (a == E_OFF) { u32 l0 = fe_lvl[x]; fe_st[x] = E_OFF; fe_lvl[x] = 0; return mu_g0 ? l0 : 0; }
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

/* S7: what single operations cost on the unit, timed where MULTI runs (inside the frame interrupt, at
 * the chunk's first MULTI track). mu_bench 1: one test a chunk in turn, its DTCN0 counts summed in
 * mb_sum and its runs counted in mb_n (bench/opbench.py reads them). Tests 0..13 are 256 passes of a
 * loop (mu_bench_loop): 0 the empty loop, 1 one mac.l, 2 two mac.l to two accumulators, 3 mac.l and
 * movclr.l, 4 two mac.l to one accumulator and movclr.l, 5 muls.l, 6 muls.w, 7 a load from cached
 * SDRAM, 8 a store to it, 9 a load from the on-chip SRAM, 10 lea then a load through it, 11 bsr and
 * rts, 12 movclr.l alone, 13 three mac.l to three accumulators and three movclr.l. Tests 14..17 are
 * one call of mflt_stages over 16 frames: 14 one lowpass stage, 15 one highpass stage, 16 a 12 dB
 * highpass and a 24 dB lowpass (three stages), 17 a 24 dB lowpass (two). */
u8 mu_bench DATA;
u32 mb_sum[40] DATA, mb_n[40] DATA;
u32 mb_cell[4] DATA;
static u32 mb_next DATA;
static int mb_buf[32] DATA, mb_st[8] DATA;
static u32 mb_data[132] DATA;
u32 mu_bench_blk(void);
u32 mu_bench_dat(u32 *p);
u32 mu_bench_rd(u32 addr);
static struct stage mb_c[4] DATA;
u32 mu_bench_loop(u32 test, u32 *cell);
__asm__(
"	.text\n"
"	.macro MB_HEAD n\n"
"	cmpi.l #\\n,%d7\n"
"	bne.w 8f\n"
"	move.l 0xfc07000c,%d5\n"
"7:\n"
"	.endm\n"
"	.macro MB_TAIL\n"
"	subq.l #1,%d6\n"
"	bne.w 7b\n"
"	bra.w 9f\n"
"8:\n"
"	.endm\n"
"	.align 2\n"
"	.global mu_bench_loop\n"
"mu_bench_loop:\n"
"	lea -48(%sp),%sp\n"
"	movem.l %d2-%d7/%a2-%a6,(%sp)\n"
"	move.l %macsr,%d0\n"
"	move.l %d0,44(%sp)\n"
"	move.l #0xa0,%d0\n"
"	move.l %d0,%macsr\n"
"	movclr.l %acc0,%d0\n"
"	movclr.l %acc1,%d0\n"
"	movclr.l %acc2,%d0\n"
"	move.l 52(%sp),%d7\n"
"	movea.l 56(%sp),%a0\n"
"	lea 0x80000000,%a1\n"
"	move.l #0x12345679,%d1\n"
"	move.l #0x23456789,%d2\n"
"	moveq #0,%d3\n"
"	moveq #3,%d0\n"
"	move.l #256,%d6\n"
"	moveq #0,%d5\n"
"	MB_HEAD 0\n"
"	MB_TAIL\n"
"	MB_HEAD 1\n"
"	mac.l %d1,%d2,%acc0\n"
"	MB_TAIL\n"
"	MB_HEAD 2\n"
"	mac.l %d1,%d2,%acc0\n"
"	mac.l %d1,%d2,%acc1\n"
"	MB_TAIL\n"
"	MB_HEAD 3\n"
"	mac.l %d1,%d2,%acc0\n"
"	movclr.l %acc0,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 4\n"
"	mac.l %d1,%d2,%acc0\n"
"	mac.l %d1,%d2,%acc0\n"
"	movclr.l %acc0,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 5\n"
"	muls.l %d2,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 6\n"
"	muls.w %d2,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 7\n"
"	move.l (%a0),%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 8\n"
"	move.l %d0,(%a0)\n"
"	MB_TAIL\n"
"	MB_HEAD 9\n"
"	move.l (%a1),%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 10\n"
"	lea (%a0,%d3.l),%a2\n"
"	move.l (%a2),%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 11\n"
"	bsr.w 6f\n"
"	MB_TAIL\n"
"	MB_HEAD 12\n"
"	movclr.l %acc0,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 13\n"
"	mac.l %d1,%d2,%acc0\n"
"	mac.l %d1,%d2,%acc1\n"
"	mac.l %d1,%d2,%acc2\n"
"	movclr.l %acc0,%d0\n"
"	movclr.l %acc1,%d3\n"
"	movclr.l %acc2,%d4\n"
"	MB_TAIL\n"
"	MB_HEAD 18\n"
"	tst.b mb_cell\n"
"	MB_TAIL\n"
"	MB_HEAD 19\n"
"	addq.l #1,mb_cell+4\n"
"	MB_TAIL\n"
"	MB_HEAD 20\n"
"	lea -36(%sp),%sp\n"
"	movem.l %d2-%d7/%a2-%a4,(%sp)\n"
"	movem.l (%sp),%d2-%d7/%a2-%a4\n"
"	lea 36(%sp),%sp\n"
"	MB_TAIL\n"
"	MB_HEAD 21\n"
"	lea mb_cell,%a2\n"
"	move.l (%a2,%d3.l*4),%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 22\n"
"	mulu.l %d2,%d0\n"
"	MB_TAIL\n"
"	MB_HEAD 23\n"
"	jsr mu_bench_ret\n"
"	MB_TAIL\n"
"	moveq #0,%d0\n"
"	bra.w 5f\n"
"6:	rts\n"
"	.global mu_bench_ret\n"
"mu_bench_ret:\n"
"	rts\n"
"9:	move.l 0xfc07000c,%d0\n"
"	sub.l %d5,%d0\n"
"5:	move.l %d0,%d5\n"
"	movclr.l %acc0,%d0\n"
"	movclr.l %acc1,%d0\n"
"	movclr.l %acc2,%d0\n"
"	move.l 44(%sp),%d0\n"
"	move.l %d0,%macsr\n"
"	move.l %d5,%d0\n"
"	movem.l (%sp),%d2-%d7/%a2-%a6\n"
"	lea 48(%sp),%sp\n"
"	rts\n"
/* 512 bytes of straight-line code (32 lines of the instruction cache), run once: DTCN0 counts */
"	.align 4\n"
"	.global mu_bench_blk\n"
"mu_bench_blk:\n"
"	move.l 0xfc07000c,%d1\n"
"	moveq #0,%d0\n"
"	.rept 256\n"
"	addq.l #1,%d0\n"
"	.endr\n"
"	move.l 0xfc07000c,%d0\n"
"	sub.l %d1,%d0\n"
"	rts\n"
/* S9: four byte reads of one address: DTCN0 counts */
"	.global mu_bench_rd\n"
"mu_bench_rd:\n"
"	movea.l 4(%sp),%a0\n"
"	move.l 0xfc07000c,%d1\n"
"	tst.b (%a0)\n"
"	tst.b (%a0)\n"
"	tst.b (%a0)\n"
"	tst.b (%a0)\n"
"	move.l 0xfc07000c,%d0\n"
"	sub.l %d1,%d0\n"
"	rts\n"
/* a read of each of 33 lines of a buffer: DTCN0 counts */
"	.global mu_bench_dat\n"
"mu_bench_dat:\n"
"	movea.l 4(%sp),%a0\n"
"	moveq #33,%d0\n"
"	move.l 0xfc07000c,%d1\n"
"1:	tst.l (%a0)\n"
"	lea 16(%a0),%a0\n"
"	subq.l #1,%d0\n"
"	bne.s 1b\n"
"	move.l 0xfc07000c,%d0\n"
"	sub.l %d1,%d0\n"
"	rts\n"
);
/* S8: is MULTI's code still in the instruction cache a frame later, and its data in the data cache?
 * The block of code and the buffer, each timed once and at once again: the first less the second is
 * what bringing them back cost. Slots 24..27 with the other tests (once in 26 chunks, 9 ms apart),
 * 28..31 with mu_bench 2 (every chunk, a frame apart). */
static void mb_blocks(u32 at) {
    u32 a = mu_bench_blk(), b = mu_bench_blk();
    u32 c = mu_bench_dat(mb_data), d = mu_bench_dat(mb_data);
    mb_sum[at] += a; mb_sum[at + 1u] += b; mb_sum[at + 2u] += c; mb_sum[at + 3u] += d;
    mb_n[at]++; mb_n[at + 1u]++; mb_n[at + 2u]++; mb_n[at + 3u]++;
}
static void mb_step(void) {
    if (mu_bench == 2u) { mb_blocks(28u); return; }
    u32 k = mb_next; mb_next = k + 1u >= 26u ? 0u : k + 1u;
    u32 d;
    if (k == 24u) { mb_blocks(24u); return; }
    if (k == 25u) {                      /* S9: four reads each of the Part's index (CS1), a slot's settings (CS1), SDRAM */
        mb_sum[32] += mu_bench_rd(0x100b14cfu); mb_sum[33] += mu_bench_rd(0x100b1614u); mb_sum[34] += mu_bench_rd(0x46c82456u);
        mb_n[32]++; mb_n[33]++; mb_n[34]++;
        return;
    }
    if (k < 14u || k >= 18u) d = mu_bench_loop(k, mb_cell);
    else {
        static const u32 plan[4] = {0x80u | 6u << 2 | 2u,                                   /* LP, first and last */
                                    0x80u | 7u << 2 | 0u,                                   /* HP, first and last */
                                    (0x80u | 3u << 2 | 0u) | (0x80u | 0u << 2 | 2u) << 8 | (0x80u | 4u << 2 | 3u) << 16,
                                    (0x80u | 2u << 2 | 2u) | (0x80u | 4u << 2 | 3u) << 8};
        if (!mb_c[0].a1) { coef(&mb_c[0], 9000u, 92682u); coef(&mb_c[1], 9000u, 50135u);
                           coef(&mb_c[2], 20000u, 121110u); coef(&mb_c[3], 20000u, 50135u); }
        for (u32 i = 0; i < 32; i++) mb_buf[i] = (int)((i * 0x9e3779b1u) & 0x3fff0000u) - 0x20000000;
        u32 t0 = DTCN0;
        mflt_stages(mb_buf, 16, mb_st, mb_c, plan[k - 14u]);
        d = DTCN0 - t0;
    }
    mb_sum[k] += d; mb_n[k]++;
}

/* S8: the frame a note starts in. mu_voice_trigger (multi.s) stamps DMA timer 3 at its entry and at its
 * end (mu_tg_t) and sets mu_tg_new; the chunk's opening here keeps, for the last 32 notes: the time from
 * the frame interrupt's entry to the trigger's entry (what stock did before its voice initializer), the
 * trigger's own time (MULTI's handoff), the time from the interrupt's entry to MULTI's start, MULTI's
 * work in the chunk before (DTCN0), and, a chunk later, MULTI's work in the note's chunk (DTCN0) and
 * the frame's time at MULTI's end. Timer 3 counts, 132 MHz, 47,891 a frame. */
struct mu_tgrec { int pre; u32 own, tomulti, before, work, end; };
struct mu_tgrec mu_tg[32] DATA;
/* S9: with the timers on (mt_on), what each phase and probe took in the note's own chunk: the sums'
 * change over that chunk, for the last 8 notes (mu_tgp, record mu_tgp_n & 7 next). */
struct mu_tgprof { u32 t[8], p[16]; };
struct mu_tgprof mu_tgp[8] DATA;
u32 mu_tgp_n DATA;
static u32 tp_t[8] DATA, tp_p[16] DATA;
static u8 tp_live DATA;
u32 mu_tg_n DATA;
u32 mu_tg_t[2] DATA;
/* Z8: where a note's frame goes before stock's voice initializer: the pacer arming the key (multi.s
 * mu_pace_in, around .queue_pop / .arm_key: mu_ak_t) and step 0 (vx_t0), from the interrupt's entry, the
 * last 32 notes beside mu_tg (timer 3 counts; a stamp from another frame reads over 47,891). */
u32 mu_ak_t[4] DATA;
u32 mu_tg_rt[32] DATA, mu_tg_ws[32] DATA;   /* ZB: the arm's parts: MIDI ROUTING's locks, mw_strt to the arm's end */
int mu_tg_arm[32] DATA, mu_tg_s0[32] DATA;
u32 mu_cw_f DATA, mu_cw_t DATA, mu_cw_n DATA;      /* Z10: the config walk's first entry in a frame (multi.s), its count */
int mu_tg_cw[32] DATA;
u32 mu_tg_cwn[32] DATA;
u32 mu_tg_aown[32] DATA;
extern u32 vx_t0;
u8 mu_tg_new DATA;
static u8 tg_pend DATA;

/* MULTI's render of track t starts (mu_call, before the primary's render). DTCN0 runs at 11.2896 MHz
 * (256 fs): a render chunk (16 samples) is 4096 counts. The chunk's first MULTI track opens the chunk:
 * the load of the one before for mflt_cap, the second's peak and phase sums for the AMP page. */
extern u32 mf_voices(u32 t), mf_fvelf(u32 t, u32 x);
/* X4: PERF's VOICES: past a track's count, the quietest sounding voice past its attack fades (~2 ms), never
 * the primary (the newest note); once a chunk, each track */
static void voices_cap(void) {
    for (u32 t = 0; t < 8u; t++) {
        u32 nv = mf_voices(t), n = 0, b = t * 8u;
        if (nv >= 8u) continue;
        for (u32 v = 0; v < 8u; v++) if (mu_env_st[b + v] != E_OFF && mu_env_fast[b + v] != 1u && mu_env_fast[b + v] != 3u) n++;
        while (n > nv) {
            u32 best = 64u, bl = 0xffffffffu;
            for (u32 v = 1; v < 8u; v++) {
                u32 x = b + v, l = (mu_env_st[x] == E_ATK ? 0x10000u : mu_env_lvl[x]) + (mu_env_st[x] == E_REL ? 0u : 0x20000u);
                if (mu_env_st[x] != E_OFF && mu_env_fast[x] != 1u && l < bl) { bl = l; best = x; }
            }
            if (best == 64u) break;
            mu_env_st[best] = E_REL; mu_env_fast[best] = 1; n--;
        }
    }
}
/* Z4: room for a note. A note's frame carries stock's trigger work (on Zach's unit MULTI started at 74 % of
 * that frame against 29 % in others) and MULTI's chunk with the new voice: with RHODES8's eight voices ringing
 * under a 1/32 arp at 190 BPM the frame ended at 116 % and the DSP's frame exchange stopped. The pacer
 * (multi.s mu_pace_in) asks here before it arms a key: with MULTI's last chunk over mu_room_lim (in 4096ths
 * of a chunk: 1024 = 25 %) the track's quietest releasing voice (else its quietest past its attack) fades
 * as W5's steal does (fast 2, 12 chunks) and the key waits; PACE_MAX frames on it goes regardless. */
/* ZU: 1311 = 32 %. Z4's 25 % was set when a note's frame reached MULTI at 74 %; since ZO-ZS it does at about
 * 55 %, and at 25 % the guard faded a ringing voice at every new note once five or six rang (seven voices are
 * about 30 % of a chunk, eight 32 %): eight never rang together. At 32 % a note over seven ringing voices has
 * its room (on Zach's unit, 5 Dec: eight voices held, a note's frame ending at 98 % at worst, entries up to
 * 15 % late, two fades in 20 s where 25 % made a hundred). mu_room_lim2, 25 % still, while voices are filtered
 * one by one on the DSP (vl_live: ENV or KEYT on): their block makes the transfer chain longer, and at 35 %
 * that froze the unit. mu_room_lim 0 turns the guard off for both. */
u32 mu_room_lim DATA = 1311u, mu_room_lim2 DATA = 1024u, mu_roomw DATA, mu_roomf DATA;
u32 mflt_room(u32 t) {
    if (t > 7u || !mu_room_lim || mflt_ellast <= (vl_live ? mu_room_lim2 : mu_room_lim)) return 1;
    mu_roomw++;
    u32 b = t * 8u, best = 64u, bl = 0xffffffffu;
    for (u32 x = b; x < b + 8u; x++)
        if (mu_env_st[x] != E_OFF && mu_env_fast[x]) return 0;     /* one fading already: wait for it */
    for (u32 x = b; x < b + 8u; x++) {
        if (mu_env_st[x] == E_OFF || mu_env_st[x] == E_ATK) continue;
        u32 l = mu_env_lvl[x] + (mu_env_st[x] == E_REL ? 0u : 0x20000u);   /* a releasing one first */
        if (l < bl) { bl = l; best = x; }
    }
    if (best < 64u) { mu_env_st[best] = E_REL; mu_env_fast[best] = 2; mu_roomf++; }
    return 0;
}
extern u32 mu_debt;
u32 mu_fel[2] DATA = { 7920u, 11220u }, mu_fe_soft DATA, mu_fe_hard DATA;   /* X6: the late-frame guard */
u32 mu_twice DATA;                             /* U7: calls of mu_call beyond a frame's first, counted (a note's frame) */
extern u8 mw_on[8];
void mflt_begin(u32 t) {
    /* Y0: MULTIWAV, a layered track's SLIC held on in the live config (mf.c mw_config) */
    if (t < 8u && mw_on[t]) *(volatile u8 *)(0x80000831u + 72u * t) = 1;   /* the page record: mw_frame */
    if (t <= tg_last) {
        mflt_chunk++;
        if (vl_live) vl_live--;
        /* U7: over the soft limit in the chunk before, or the frame running late: one releasing voice
         * fades, the quietest of all MULTI tracks; the next chunk takes the next if it is still over.
         * Release tails are shortened from their quiet end, and no note is singled out. */
        /* X2 (Zach's unit, 30 Nov: froze with CHORDS over the SL MkIII, MULTI's own work at 44 % of a
         * chunk, under every limit above): the late-frame guard. X6: on how late this frame was entered
         * (mu_debt, multi.s, timer 3 counts, 132 a us), not where MULTI's work ended: an end past 95 % is
         * common in plain playing (a note's frame runs MULTI twice), and X2's guard on it faded a voice
         * hundreds of times a session ("only playing a few notes at a time"). Entries up to 71 us late
         * play on; the freeze came at about 109 us. Past mu_fel[0] (60 us) a releasing voice fades, as the
         * soft limit's; past mu_fel[1] (85 us) the quietest sounding voice past its attack too. */
        voices_cap();
        u32 fe = mu_debt;
        if (fe > mu_fel[1]) {
            u32 best = 64u, bl = 0xffffffffu;
            for (u32 x = 0; x < 64u; x++)
                if (mu_env_st[x] != E_OFF && mu_env_st[x] != E_ATK && mu_env_fast[x] != 1u && mu_env_lvl[x] < bl) { bl = mu_env_lvl[x]; best = x; }
            if (best < 64u) { mu_env_st[best] = E_REL; mu_env_fast[best] = 1; mu_fe_hard++; mflt_gseen[best >> 3] = mflt_chunk; }
        }
        if (fe > mu_fel[0]) mu_fe_soft++;
        if (mflt_elnow > MU_TSOFT || mu_late > mu_latelim[0] || fe > mu_fel[0]) {
            u32 best = 64u, bl = 0xffffffffu;
            for (u32 x = 0; x < 64u; x++)
                if (mu_env_st[x] == E_REL && !mu_env_fast[x] && mu_env_lvl[x] < bl) { bl = mu_env_lvl[x]; best = x; }
            /* X9: fades over 50 ms (fast 3, mu.c), not 15: the shortened tail no longer ticks */
            if (best < 64u) { mu_env_fast[best] = 3; h_gs++; mflt_gseen[best >> 3] = mflt_chunk; }
        }
        if (mu_bench) mb_step();
        if (++mt_win >= 2756u) {                         /* a second's phase sums */
            mt_win = 0;
            for (u32 i = 0; i < 8; i++) { mt_show[i] = mt_acc[i]; mt_acc[i] = 0; }
            for (u32 i = 0; i < 16; i++) { mp_show[i] = mp_acc[i]; mp_acc[i] = 0; }
            tp_live = 0;
        }
        mflt_avsum += mflt_elnow;
        if (tg_pend) {
            struct mu_tgrec *g = &mu_tg[(mu_tg_n - 1u) & 31u];
            g->work = mflt_elnow; g->end = h_fl; tg_pend = 0;
            if (tp_live) {
                struct mu_tgprof *q = &mu_tgp[mu_tgp_n & 7u];
                for (u32 i = 0; i < 8; i++) q->t[i] = mt_acc[i] - tp_t[i];
                for (u32 i = 0; i < 16; i++) q->p[i] = mp_acc[i] - tp_p[i];
                mu_tgp_n++; tp_live = 0;
            }
        }
        /* S2: the chunk that just ended, for the history */
        if (h_vn > h_vmax) h_vmax = h_vn;
        if (mflt_elnow >= h_pkel) { h_pkel = mflt_elnow; h_pkv = h_vn; h_pkn = h_pn; }
        h_vn = 0; h_pn = h_cn; h_cn = 0;
        h_flsum += h_fl >> 4; h_fl = 0;
        u32 *tr = h_trace();
        if (tr) {
            u32 st = tr[2u + 2u * ((tr[0] - 1u) & 511u) + 1u];
            if (h_st) {
                u32 d = st - h_st;
                if (d > h_ivmax) h_ivmax = d;
                if (d > 50286u) h_late++;
                /* U7: this entry's lateness, against the frame's own length: the mean of the gaps
                 * (lt_per, 1/256 counts, about 256 frames), since the audio clock that makes the frame
                 * interrupt and the CPU's timer are two crystals and a nominal 47,891 would drift. A gap
                 * of 0 is the frame's second call of mu_call; one far from a frame is MULTI's silence
                 * between renders. */
                if (!d) mu_twice++;
                /* V1: the sum leaks (1/1024 a frame) and the mean is rounded. U7's mean was floored: it sat
                 * half a count under the gaps' own, the sum gained half a count a frame for ever, and
                 * within a minute of power-up read 60 % of a frame with every entry on time: the net cut
                 * every voice but the newest (Zach's unit, "it's monophonic"). The limits are off
                 * (mu_latelim): this figure is only read until the sum is replaced, since it also drops
                 * a gap over 424 us, which is what a note's start under eight voices makes. */
                if (d > 40000u && d < 56000u) {
                    if (!lt_per) lt_per = d << 8;
                    int l = (int)lt_acc + (int)(d << 8) - (int)lt_per;
                    if (l < 0) l = 0;
                    l -= l >> 10;
                    lt_acc = (u32)l;
                    lt_per = (u32)((int)lt_per + (((int)(d << 8) - (int)lt_per + 128) >> 8));
                    mu_late = lt_acc >> 8;
                } else if (d) { lt_acc = 0; mu_late = 0; }
                if (mu_late > mu_latemax) mu_latemax = mu_late;
            }
            h_st = st; h_fb = DTCN3 - st; h_fbsum += h_fb >> 4;
            if (mu_tg_new) {
                struct mu_tgrec *g = &mu_tg[mu_tg_n & 31u];
                mu_tg_new = 0;
                g->pre = (int)(mu_tg_t[0] - st); g->own = mu_tg_t[1] - mu_tg_t[0];
                mu_tg_arm[mu_tg_n & 31u] = (int)(mu_ak_t[0] - st); mu_tg_aown[mu_tg_n & 31u] = mu_ak_t[1] - mu_ak_t[0];
                mu_tg_s0[mu_tg_n & 31u] = (int)(vx_t0 - st);
                mu_tg_cw[mu_tg_n & 31u] = (int)(mu_cw_t - st); mu_tg_cwn[mu_tg_n & 31u] = mu_cw_n;
                mu_tg_rt[mu_tg_n & 31u] = mu_ak_t[3] - mu_ak_t[2]; mu_tg_ws[mu_tg_n & 31u] = mu_ak_t[1] - mu_ak_t[3];
                g->tomulti = h_fb; g->before = mflt_elnow; g->work = 0; g->end = 0;
                mu_tg_n++; tg_pend = 1;
                if (mt_on) {
                    for (u32 i = 0; i < 8; i++) tp_t[i] = mt_acc[i];
                    for (u32 i = 0; i < 16; i++) tp_p[i] = mp_acc[i];
                    tp_live = 1;
                }
            }
        }
        if (++mflt_pkn >= 2756u) {
            struct mu_hrec *q = &mu_hist.r[mu_hist.head & 127u];
            q->sec = h_sec++; q->pk = (u16)sat16(mflt_elpk); q->av = (u16)(mflt_avsum / 2756u);
            q->ivmax = (u16)sat16(h_ivmax >> 1); q->late = (u16)sat16(h_late);
            q->vmax = (u8)h_vmax; q->notes = (u8)(h_notes > 255u ? 255u : h_notes);
            q->capyes = (u8)(mu_hcap > 255u ? 255u : mu_hcap); q->cuts = (u8)(h_cuts > 255u ? 255u : h_cuts);
            q->ghard = (u8)(h_gh > 255u ? 255u : h_gh); q->gsoft = (u8)(h_gs > 255u ? 255u : h_gs);
            q->timed = mt_on; q->pkv = (u8)h_pkv; q->pkn = (u8)h_pkn;
            q->flmax = (u16)sat16(h_flmax >> 1); q->flav = (u16)sat16(h_flsum / 345u);
            q->fbav = (u16)sat16(h_fbsum / 345u);
            mu_hist.magic = 0x4d554831u; mu_hist.head++;
            h_ivmax = h_late = h_vmax = h_notes = mu_hcap = h_cuts = h_gh = h_gs = 0;
            h_pkel = h_pkv = h_pkn = h_flmax = h_flsum = h_fbsum = 0;
            mflt_pkn = 0; mflt_elshow = mflt_elpk; mflt_elpk = 0;
            mflt_avshow = mflt_avsum / 2756u; mflt_avsum = 0;
        }
        mflt_ellast = mflt_elnow; mflt_elavg += (u32)(((int)mflt_elnow - (int)mflt_elavg) >> 2);
        mflt_elnow = 0; mu_sum = 0;
    }
    tg_last = t; mu_t0 = DTCN0;
}

/* ... and ends, every voice mixed */
void mflt_end(u32 t) {
    (void)t;
    mu_sum += DTCN0 - mu_t0; mu_t0 = DTCN0;
    mflt_elnow = mu_sum;
    if (mu_sum > mflt_elpk) mflt_elpk = mu_sum;
    if (h_st) {                                           /* S2: this track's end, from the frame's entry */
        u32 fl = DTCN3 - h_st;
        if (fl > h_flmax) h_flmax = fl;
        h_fl = fl;                                        /* the chunk's last track's stays */
    }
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
    if (mu_env_st[t * 8u + v] != E_OFF) h_vn++;
    if (v && mu_env_st[t * 8u + v] != E_OFF) {
        u32 el = mu_sum + (DTCN0 - mu_t0);
        mflt_elnow = el;
        if (el > mflt_elpk) mflt_elpk = el;
        /* U7: the soft limit's fades are chosen once a chunk, the quietest releasing voice first
         * (mflt_begin). Here it faded every releasing voice whose turn in the render came after the
         * chunk's work had passed the limit: with three ColdFire-filtered voices under an arpeggio
         * that was all of them but slot 1's, which rang its whole release -- one note a loop held over
         * the others cut short (Zach, 28 Nov 2026). */
        u32 hard = el > MU_THARD || mu_late > mu_latelim[1];
        if (hard) {
            if (!mu_env_fast[t * 8u + v]) h_gh++;
            mu_env_st[t * 8u + v] = E_REL; mu_env_fast[t * 8u + v] = 1;
            mflt_gseen[t] = mflt_chunk;               /* the UI's '!' for a second */
        }
    }
    if (!p->on || !n || !inc) return;
    u32 x = t * 8u + v;
    /* no edge: 1 = ran open, so an edge brought in is seeded (263). S0: before the filter's envelope,
     * which has nothing to move then (no edge means no envelope depth): about 60 instructions a voice */
    if (!p->any || ONE(p)) { sc_key[x] = 1; return; }      /* ZT: or one filter for the mix */
    if (!vl_ctl) vl_seen[x] = 0;                 /* filtered here: the DSP's copy of its coefficients is not kept up */
    /* U3: a held voice whose filter envelope rests at SUS, with the track's values, the rate and its
     * own state as they were when its last slot was made, in the frame before: the same slot again.
     * (About 60 instructions for the walk below.) */
    else if (fe_st[x] == E_SUS && mu_env_st[x] != E_REL && mu_env_st[x] != E_OFF && !vl_flag[x] && vl_last[x]
             && fk_ver[x] == par_ver[t] && fk_inc[x] == inc && vl_fc - vl_seen[x] <= 1u) {
        vl_fw = vl_last[x]; vl_wrote = 1; vl_seen[x] = vl_fc; vl_live = 8;
        return;
    }
    u32 e = fenv(t, x);
    if (mu_env_st[x] == E_OFF && !mu_g0) return;

    /* the band in 1/64 octave over 20 Hz: BASE 0..640, the LP BASE + WIDTH */
    int sh = (int)(((int)(e >> 4) * p->dep * 10) >> 12);                  /* e Q16: 640 * e * dep / 64 */
    { u32 fv = mf_fvelf(t, x); if (fv < 65536u) sh = sh * (int)(fv >> 4) >> 12; }   /* X4: FILT VEL */
    if (kt_key[x] != (u8)(p->keyt + 1u)) {                              /* 64 / 12 a semitone, 0..200 % */
        kt_key[x] = (u8)(p->keyt + 1u);
        kt_val[x] = ((int)fe_note[x] - 60) * (int)p->keyt * 128 / (12 * 127);
    }
    /* V2: ENV on both edges (the band slides), on BASE's alone (the top one stays: the band narrows,
     * to nothing at most) or on the top one alone (BASE stays). KEYT moves both. */
    int ph = p->ph0 + kt_val[x] + (p->envm == 2u ? 0 : sh);
    int pl = p->pl0 + kt_val[x] + (p->envm == 1u ? 0 : sh);
    if (p->envm == 1u && ph > pl) ph = pl;
    if (p->envm == 2u && pl < ph) pl = ph;
    int do_hp = p->hp_ok && ph > 0, do_lp = p->lp_ok && pl < 640;
    if (!do_hp && !do_lp) {
        sc_key[x] = 1;
        if (vl_ctl) {
            vl_fw = (unsigned short)(1u | (u32)(vl_flag[x] & 1u) << 7 | (u32)(vl_flag[x] & 2u) << 7);
            vl_flag[x] = 0; vl_wrote = 1; vl_live = 8;
            vl_last[x] = 1; fk_ver[x] = par_ver[t]; fk_inc[x] = inc; vl_seen[x] = vl_fc;
        }
        return;
    }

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
    u32 seed = 0;                               /* for the DSP: $20 the highpass from rest, $40 the lowpass at the signal */
    if (was) {
        if (do_hp && !(was & 2u)) { int *h = &fs[x][0][0][0]; h[0] = h[1] = h[2] = h[3] = 0; seed |= 0x20u; }
        if (do_lp && !(was & 4u)) {
            int x0 = do_hp ? 0 : (buf[0] >> 7) + (buf[1] >> 7);
            int *l = &fs[x][0][2][0]; l[0] = 0; l[1] = x0; l[2] = 0; l[3] = x0; seed |= 0x40u;
        }
    }
    sc_key[x] = (u8)key;
    u32 newc = was != key;                      /* the stages' coefficients changed this chunk (for the DSP's copy) */
    /* Q10: coefficients when the edge's cutoff, Q or slope changed (269 recomputed them every chunk:
     * the same values while the envelope holds) */
    if (do_hp) {
        u32 sig = 0x80000000u | (ns[0] - 1u) << 23 | (u32)p->qhp << 16 | ((u32)(L0 + ph) & 0xffffu);
        if (sc_sig[x][0] != sig) {
            sc_sig[x][0] = sig; newc = 1;
            u32 g = g_of(L0 + ph);
            if (ns[0] == 1) coef(&s[0][0], g, K12(p->qhp));
            else { coef(&s[0][0], g, K24A); coef(&s[0][1], g, K24(p->qhp)); }
        }
    } else sc_sig[x][0] = 0;
    if (do_lp) {
        u32 sig = 0x80000000u | (ns[1] - 1u) << 23 | (u32)p->qlp << 16 | ((u32)(L0 + pl) & 0xffffu);
        if (sc_sig[x][1] != sig) {
            sc_sig[x][1] = sig; newc = 1;
            u32 g = g_of(L0 + pl);
            if (ns[1] == 1) coef(&s[1][0], g, K12(p->qlp));
            else { coef(&s[1][0], g, K24A); coef(&s[1][1], g, K24(p->qlp)); }
        }
    } else sc_sig[x][1] = 0;

    /* PCM << 16; one channel (Zach, 254: mono samples): a stereo source is summed to mono by the first
     * stage, the last writes both sides. Stage i (0..1 HP, 2..3 LP) at fs[x][0][i], sc[x][i / 2][i & 1]. */
    static u32 sc_plan[64] DATA;                /* R5: the stage plan, kept while the edges and slopes stand */
    u32 plan = sc_plan[x];
    if (was != key) {
        u32 last = (do_lp ? 2u + ns[1] : ns[0]) - 1u;
        u32 sh8 = 0, first = 2u;
        plan = 0;
        if (do_hp) for (u32 k = 0; k < ns[0]; k++) {
            plan |= (0x80u | (1u | first | (k == last ? 4u : 0u)) << 2 | k) << sh8;
            sh8 += 8; first = 0;
        }
        if (do_lp) for (u32 k = 0; k < ns[1]; k++) {
            plan |= (0x80u | (first | (2u + k == last ? 4u : 0u)) << 2 | (2u + k)) << sh8;
            sh8 += 8; first = 0;
        }
        sc_plan[x] = plan;
    }
    if (vl_ctl) {
        /* the DSP runs the stages (voicelink.asm, vl_mix): the flags, and when they changed each stage's
         * a1 a2 a3 b1 b2 as Q16 (they are Q16 values here, kept << 15) */
        unsigned short *o = vl_ctl;
        u32 f = 1u | (u32)do_hp << 1 | (u32)do_lp << 2 | (u32)(ns[0] == 2u) << 3 | (u32)(ns[1] == 2u) << 4;
        if (vl_fc - vl_seen[x] > 1u) newc = 1;
        if (newc) {
            for (u32 i = 0; i < 4; i++) {
                if (!(i < 2 ? (do_hp && i < ns[0]) : (do_lp && i - 2u < ns[1]))) continue;
                const struct stage *c = &s[i >> 1][i & 1];
                unsigned int *q = (unsigned int *)(o + 20 + 5 * i);       /* two longs and a word: a write each */
                q[0] = (c->a1 >> 15) << 16 | (c->a2 >> 15); q[1] = (c->a3 >> 15) << 16 | (c->b1 >> 15);
                o[24 + 5 * i] = (unsigned short)(c->b2 >> 15);
            }
        }
        vl_fw = (unsigned short)(f | seed | (u32)(vl_flag[x] & 1u) << 7 | (u32)(vl_flag[x] & 2u) << 7 | (newc ? 0x200u : 0u));
        vl_flag[x] = 0;
        vl_wrote = 1; vl_live = 8;
        vl_last[x] = (unsigned short)f; fk_ver[x] = par_ver[t]; fk_inc[x] = inc; vl_seen[x] = vl_fc;
        return;
    }
    mflt_stages(buf, n, &fs[x][0][0][0], &s[0][0], plan);
}

/* The track's one filter (ZT), over its mix: buf, n stereo frames (PCM << 16) after the declick, in place;
 * inc the rate of the track's buffer, 0 when no voice sounds (multi.s .idle: stock's render has cleared the
 * buffer): the filter then rings out over the silence at the last rate, until its memory is under a PCM
 * step, so a release's end is not cut where the last voice stops. Its memory and coefficients are a
 * voice's (four stages, mflt_stages); f1key what it ran as in the chunk before (0 not at all, 1 open or a
 * filter a voice: an edge then starts as a voice's does, the highpass from rest and the lowpass at the
 * signal), f1seen that chunk. */
static int f1s[8][8] DATA, f1lr[8] DATA;
static struct stage f1c[8][2][2] DATA;
static u32 f1sig[8][2] DATA, f1plan[8] DATA, f1seen[8] DATA, f1inc[8] DATA, f1idle[8] DATA;
static u8 f1key[8] DATA;
u32 mflt_one_n DATA;                           /* chunks filtered so */
void mflt_mix(u32 t, int *buf, u32 n, u32 inc) {
    if (t > 7 || !n) return;
    u32 idle = !inc, fresh = mflt_chunk - f1seen[t] <= 1u;
    if (idle) {
        if (!fresh || f1key[t] < 2u) return;
        mflt_fill(t);
        inc = f1inc[t];
    }
    const struct mflt_par *p = &par[t];
    int do_hp = p->hp_ok && p->ph0 > 0, do_lp = p->lp_ok && p->pl0 < 640;
    if (!ONE(p) || (!do_hp && !do_lp)) { f1key[t] = idle ? 0u : 1u; f1seen[t] = mflt_chunk; return; }
    if (inc != f1inc[t]) { f1inc[t] = inc; f1lr[t] = log2_64(inc) - 26 * 64; }
    int L0 = -711 - f1lr[t];
    u32 ns[2] = {p->shp ? 2u : 1u, p->slp ? 2u : 1u};
    u32 key = 1u | (u32)do_hp << 1 | (u32)do_lp << 2 | ns[0] << 3 | ns[1] << 5;
    u32 was = fresh ? f1key[t] : 0u;
    int *st = f1s[t];
    if (!was) for (u32 i = 0; i < 8; i++) st[i] = 0;
    else {
        if (do_hp && !(was & 2u)) st[0] = st[1] = st[2] = st[3] = 0;
        if (do_lp && !(was & 4u)) {
            int x0 = do_hp ? 0 : (buf[0] >> 7) + (buf[1] >> 7);
            st[4] = 0; st[5] = x0; st[6] = 0; st[7] = x0;
        }
    }
    f1key[t] = (u8)key; f1seen[t] = mflt_chunk;
    struct stage (*s)[2] = f1c[t];
    if (do_hp) {
        u32 sig = 0x80000000u | (ns[0] - 1u) << 23 | (u32)p->qhp << 16 | ((u32)(L0 + p->ph0) & 0xffffu);
        if (f1sig[t][0] != sig) {
            f1sig[t][0] = sig;
            u32 g = g_of(L0 + p->ph0);
            if (ns[0] == 1) coef(&s[0][0], g, K12(p->qhp));
            else { coef(&s[0][0], g, K24A); coef(&s[0][1], g, K24(p->qhp)); }
        }
    } else f1sig[t][0] = 0;
    if (do_lp) {
        u32 sig = 0x80000000u | (ns[1] - 1u) << 23 | (u32)p->qlp << 16 | ((u32)(L0 + p->pl0) & 0xffffu);
        if (f1sig[t][1] != sig) {
            f1sig[t][1] = sig;
            u32 g = g_of(L0 + p->pl0);
            if (ns[1] == 1) coef(&s[1][0], g, K12(p->qlp));
            else { coef(&s[1][0], g, K24A); coef(&s[1][1], g, K24(p->qlp)); }
        }
    } else f1sig[t][1] = 0;
    u32 plan = f1plan[t];
    if (was != key) {
        u32 last = (do_lp ? 2u + ns[1] : ns[0]) - 1u;
        u32 sh8 = 0, first = 2u;
        plan = 0;
        if (do_hp) for (u32 k = 0; k < ns[0]; k++) {
            plan |= (0x80u | (1u | first | (k == last ? 4u : 0u)) << 2 | k) << sh8;
            sh8 += 8; first = 0;
        }
        if (do_lp) for (u32 k = 0; k < ns[1]; k++) {
            plan |= (0x80u | (first | (2u + k == last ? 4u : 0u)) << 2 | (2u + k)) << sh8;
            sh8 += 8; first = 0;
        }
        f1plan[t] = plan;
    }
    mflt_stages(buf, n, st, &s[0][0], plan);
    mflt_one_n++;
    if (!idle) { f1idle[t] = 0; return; }
    u32 m = 0;                                  /* the tail: over when every stage's memory is under a PCM step */
    for (u32 i = 0; i < 8; i++) m |= (u32)(st[i] < 0 ? -st[i] : st[i]);
    if (m < 1024u || ++f1idle[t] > 8192u) f1key[t] = 0;
}

/* What filters track t's voices this chunk: 0 nothing (no edge of MULTIFILTER is on), 1 a filter a voice
 * (multi.s .vl_open: the voices' block for the DSP is the filtered kind then), 2 one filter for the mix
 * (ZT: the ColdFire mixes them, mflt_mix filters). Fills the track's values as mflt_run's first call of
 * the chunk does. */
u32 mflt_any(u32 t) {
    if (t > 7) return 0;
    u8 id = U8(0x46104d03u);                     /* stock's count of frames, mod 8 */
    if (id != vl_fid) { vl_fid = id; vl_fc++; }
    mflt_fill(t);
    return !par[t].any ? 0u : ONE(&par[t]) ? 2u : 1u;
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
/* R9. With every voice pitched on its own (mu_unity) the handoff is continuous, and the mix's step
 * from one chunk to the next at a note is mostly the held notes' own movement: taken as a jump, it put
 * a step of that size under every new note (a tick, louder the brighter the held notes). So the jump
 * is now what really starts or stops at the note: the new primary's own first frame (mu_dc_prim,
 * after its gain and filter: nothing under an attack), added to the offset still decaying; and only
 * where a sounding voice was overwritten (mu_cut, multi.s) the mix's whole step, as before. */
extern u8 mu_unity;
u8 mu_cut[8] DATA;
static int mu_dcp[8][2] DATA;
void mu_dc_prim(u32 t, int *buf) {
    if (t < 8 && mu_trig[t]) { mu_dcp[t][0] = buf[0]; mu_dcp[t][1] = buf[1]; }
}
void mu_dc_apply(u32 t, int *buf, u32 n) {
    if (t > 7 || !n) return;
    int l = mu_dc[t][0], r = mu_dc[t][1];
    if (mu_trig[t]) {
        mu_trig[t] = 0;
        if (mu_cut[t]) h_cuts++;
        if (mu_cut[t] || !mu_unity) { l = mu_out[t][0] - buf[0]; r = mu_out[t][1] - buf[1]; }
        else { l = sat_add(l, -mu_dcp[t][0]); r = sat_add(r, -mu_dcp[t][1]); }
        mu_cut[t] = 0;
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
