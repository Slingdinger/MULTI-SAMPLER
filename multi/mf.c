/* MULTI FOLDERS (OctaZach 234) and the MULTI window (237): a MULTI track loads a multisample from a
 * folder in the Set's audio pool, AUDIO/MULTI/<set>/, one file a FLEX slot, in a row, and keeps
 * presets of its pages in the set's folder, AUDIO/MULTI/<set>/PRESETS/<name>.TXT.
 *
 * On a MULTI track's PLAYBACK page knob E is SET: its box shows the loaded set's first 4 characters
 * with NOTE SETUP's click arrow under it, and turning it does nothing (RTRG and RTIM are not used on
 * MULTI; F is blank). Pushing E opens the MULTI window (the whole screen, 237):
 *   MULTI SETS  the sets, full names, 7 rows; >: the loaded one; a folder of sets ends in / and
 *               opens (YES / RIGHT; LEFT back up), up to 4 deep (246). YES loads its files (stops
 *               playback, cuts the track's notes; the run the track's set already holds when the new
 *               one fits there, else the first run of free slots). FUNC + YES, then YES: clears every
 *               FLEX slot holding the set's files (238; NO keeps them). RIGHT: the set's presets.
 *               A set with a preset named DEFAULT loads it with the samples (242).
 *               NO closes.
 *   <set>       NO PRESET and the set's presets; '>' the one the track's values match. YES loads it
 *               (and the set, when another is loaded); FUNC + YES saves the track's values under a
 *               name (the stock name editor; on a preset row, its name). LEFT: the sets. NO closes.
 * A preset is the track's whole sound but the samples: PLAYBACK, LFO, AMP, FX1 and FX2, both pages
 * of each (SETUP), the FX types and the LFO design, as the Part holds them, so it loads the same in
 * any project. It is written into the Part the pages edit (stock's Part paste: working and CS1
 * copies, the unsaved mark, the engine applied).
 *
 *   PLAYBACK descriptor (FLEX's, MULTI's too) 0x400d31ae: labels +0x16 + 6 k, knob handlers
 *   +0x12a + 4 k (0: stock's generic). Main view table, key 0x3c (E pushed): 0x400bffd2 / 0x400c05b6,
 *   stock 0x4004ecfc(key, state). FLEX slot record 0x100b14f0 + 0x448 s (path at +0); FLEX slot
 *   state 0x46c922c4 + 44 s, +8 == 1 free (0x400240e8). Load request: as 0x40023f1c posts it to the
 *   engine queue 0x460d17ce (0x40084b38: +2 slot, +6 keep trim, +10 markers, +14, +18 callback).
 *   The window: CHORDS FACTORY's (WCREATE class 6, a key layer pushed), PARTS.md for the Part. */
#define U8(a) (*(volatile unsigned char *)(a))
#define U32(a) (*(volatile unsigned *)(a))
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;

#define SETTINGS(s) (0x100b14f0u + 0x448u * (s))
#define FSTATE(s) (0x46c922c4u + 44u * (s))
#define PART() (U32(0x46c82456u) + 6322u * (U8(0x100b14cfu) & 3u))
#define SLOTB(t) (PART() + 0x8f04bu + 5u * (t))
#define MACHINE(t) U8(PART() + 0x8eda2u + (t))
#define TRACK() (U8(0x100b14ccu) & 7u)
#define MIDIMODE() U32(0x80000012u)
#define PAGE() U32(0x460d1684u)
#define DESC 0x400d31aeu
#define PART_AT() (U32(0x46c82456u) + 0x8ed80u + 6322u * (U8(0x100b14cfu) & 3u))
#define PART_LEN 6322u
/* DRAM .bss is not zeroed on the unit (TRAPS trap-dram-bss): state read before it is written here */
#define DATA __attribute__((section(".data")))

#define FILL ((void (*)(void *, int, int, int, int, int))0x40012254u)
#define TEXT ((void (*)(const void *, void *, int, int, int, int, const char *, const char *, ...))0x40013904u)
#define SPRINTF ((int (*)(char *, const char *, ...))0x40013a08u)
#define DIRSCAN ((int (*)(const char *, void *, const char *, u32, u32))0x4007f598u)
#define POPUP ((void (*)(const char *, u32, const char *const *, u32, u32))0x4006d57cu)
#define MESSAGE ((void (*)(const char *, u32))0x4005a2b8u)
#define Q_SEND ((int (*)(void *, void *))0x40000c3cu)
#define LOADED_UI ((void (*)(u32))0x40022d80u)
#define STOCK_PUSH ((void (*)(u32, u32))0x4004ecfcu)
#define STOP_KEY ((void (*)(u32, u32))0x4004aca4u)
#define VOICE_STOP ((void (*)(u32))0x40006820u)
#define CLEAR_SLOT ((void (*)(u32, u32))0x40025288u)
#define PLANE ((void *)0x400bf10au)
#define WCREATE ((u32 (*)(int, int, int, int, int, void (*)(void)))0x4005829cu)
#define WDESTROY ((void (*)(u32 *))0x40055db4u)
#define LPUSH ((void (*)(const void *))0x40031494u)
#define LPOP ((void (*)(const void *))0x4003146cu)
#define WCLEAR ((void (*)(u32))0x40035624u)
#define TEXTW ((void (*)(const void *, u32, int, int, int, const char *))0x40012bd8u)
#define TWIDTH ((int (*)(const void *, int, const char *))0x40012f30u)
#define SCRDIRTY U32(0x46c7c72cu)
#define NAMEED ((void (*)(u32, const char *, char *, u32, void (*)(u32)))0x4007e664u)
#define PASTE ((void (*)(const void *, u32))0x40029a4cu)
#define F_OPEN ((int (*)(void *, const char *, const char *, void *, u32))0x40016864u)
#define F_READ ((int (*)(void *, void *, u32))0x40016564u)
#define F_WRITE ((int (*)(void *, const void *, u32))0x400166b8u)
#define F_CLOSE ((void (*)(void *))0x4001677cu)
#define MKDIR (*(int (**)(const char *))0x46c8240au)
#define FONT ((const void *)0x400ba876u)
#define ENGINE_Q ((void *)0x460d17ceu)
#define SET_PATH ((const char *)0x100f8480u)
#define SCAN_STATE ((u8 *)0x460e76acu)
#define SCAN_STATE_LEN 0x10154u
#define SCAN_MAX 1024

extern unsigned char mu_extra_voices[];
extern unsigned char mu_env_st[64];

#define NMAX 64        /* folders listed */
#define FMAX 128       /* files a folder */
#define NLEN 32
#define DLBL 16
#define PATH_N 200

static const char pre[] = "../AUDIO/MULTI/";

static u32 len(const char *s) { u32 n = 0; while (s[n]) n++; return n; }
static void cpy(char *d, const char *s, u32 n) { u32 i = 0; for (; i + 1 < n && s[i]; i++) d[i] = s[i]; d[i] = 0; }
static int eq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
static int upc(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }

#define RLEN 112       /* a set's path under AUDIO/MULTI: up to MAXDEPTH folders (246) */
#define MAXDEPTH 4
/* the set's path in slot s's path ("../AUDIO/MULTI/<a>/<b>/<file>" -> "a/b"), into out; 0: not one */
static int folder_of(u32 s, char *out, u32 n) {
    const volatile char *p = (const volatile char *)SETTINGS(s);
    u32 i;
    for (i = 0; pre[i]; i++) if (p[i] != pre[i]) return 0;
    u32 k = 0, last = 0;
    while (p[i] && k + 1 < n) {
        if (p[i] == '/') last = k;
        out[k++] = p[i++];
    }
    out[last] = 0;
    /* a single cycle's octave copies (247) belong to their set */
    if (last > 7 && eq(out + last - 7, "/CYCLES")) out[last - 7] = 0;
    return last > 0;
}
/* the last folder of a set's path */
static const char *leaf(const char *r) {
    const char *l = r;
    for (; *r; r++) if (*r == '/') l = r + 1;
    return l;
}

static int is_multi(void) { return !MIDIMODE() && MACHINE(TRACK()) == 5u; }

/* ---- the PLAYBACK page: labels and handlers while a MULTI track is up ---- */
/* a knob handler (slot, detents, value) that leaves the value as it is (255: returned 0, which a
 * SETUP slot's generic path stored) */
u32 mf_noturn(u32 a, u32 b, u32 c) { (void)a; (void)b; return c; }
static u8 shown DATA;
static const char lab_set[6] = "SET", lab_rtrg[6] = "RTRG", lab_rtim[6] = "RTIM", lab_none[6] = "";
static u32 h_e DATA, h_f DATA;    /* stock's E / F handlers, read once */
static u8 h_read DATA;

static void put_label(u32 k, const char *l) { for (u32 i = 0; i < 6; i++) U8(DESC + 0x16u + 6u * k + i) = (u8)l[i]; }
static void put_handler(u32 k, u32 h) {
    u32 a = DESC + 0x12au + 4u * k;
    U8(a) = (u8)(h >> 24); U8(a + 1) = (u8)(h >> 16); U8(a + 2) = (u8)(h >> 8); U8(a + 3) = (u8)h;
}
static u32 get_handler(u32 k) {
    u32 a = DESC + 0x12au + 4u * k;
    return (u32)U8(a) << 24 | (u32)U8(a + 1) << 16 | (u32)U8(a + 2) << 8 | U8(a + 3);
}

/* 252: on MULTI, PLAYBACK's LEN (C) and SETUP's SLIC, LEN, RATE, TSTR and TSNS (slots 7-11) are blank
 * and do nothing; MULTI plays untimestretched, unsliced, its pitch from RATE, its whole sample
 * (mu_config_tstr forces SLIC, LEN and RATE mode off with TSTR). */
static const u8 blank_k[6] = {2, 7, 8, 9, 10, 11};
static char lab_keep[6][6] DATA;
static u32 h_keep[6] DATA;
/* 252: AMP SETUP (AMP, SYNC, ATCK, FX1, FX2, slots 6-10 of AMP's descriptor) is blank on MULTI too;
 * mu_config_tstr holds them at their defaults (RTRG, ON, LIN, ANLG, ANLG). */
#define ADESC 0x400d3988u
static char alab_keep[5][6] DATA;
static u8 en_keep[6] DATA, aen_keep[5] DATA;   /* the enable bytes as stock had them */
static void fl_defaults(void);
static void fl_ui(void);
static void fl_envlab(void);
void mf_ui(void) {
    fl_defaults();
    fl_ui();
    fl_envlab();
    u32 m = is_multi();
    if (!h_read) {
        h_e = get_handler(4); h_f = get_handler(5);
        for (u32 j = 0; j < 6; j++) {
            h_keep[j] = get_handler(blank_k[j]);
            for (u32 i = 0; i < 6; i++) lab_keep[j][i] = (char)U8(DESC + 0x16u + 6u * blank_k[j] + i);
        }
        static const u16 e_at[6] = {0x190, 0x18e, 0x18d, 0x18d, 0x18c, 0x18c};
        for (u32 j = 0; j < 6; j++) en_keep[j] = U8(DESC + e_at[j]);
        for (u32 j = 0; j < 5; j++) {
            static const u16 ae_at[5] = {0x18e, 0x18e, 0x18d, 0x18d, 0x18c};
            aen_keep[j] = U8(ADESC + ae_at[j]);
            for (u32 i = 0; i < 6; i++) alab_keep[j][i] = (char)U8(ADESC + 0x16u + 6u * (6u + j) + i);
        }
        h_read = 1;
    }
    if (m == shown) return;
    shown = (u8)m;
    put_label(4, m ? lab_set : lab_rtrg);
    put_label(5, m ? lab_none : lab_rtim);
    put_handler(4, m ? (u32)mf_noturn : h_e);
    put_handler(5, m ? (u32)mf_noturn : h_f);
    for (u32 j = 0; j < 6; j++) {
        put_label(blank_k[j], m ? lab_none : lab_keep[j]);
        put_handler(blank_k[j], m ? (u32)mf_noturn : h_keep[j]);
    }
    /* the draw-enable nibbles (bit 0 draws the knob: P + 0x18e params 0-7, + 0x18a params 8-11, the
     * low nibble first, the long big-endian): off for LEN, SLIC, LEN, RATE, TSTR, TSNS on MULTI */
    /* bit 1 is the link icon on the slot's left divider (LEN's beside STRT): off with the knob (253) */
    static const u16 en_at[6] = {0x190, 0x18e, 0x18d, 0x18d, 0x18c, 0x18c};
    static const u8 en_sh[6] = {0, 4, 0, 4, 0, 4};
    for (u32 j = 0; j < 6; j++) {
        u32 a = DESC + en_at[j];
        u8 bits = (u8)(3u << en_sh[j]);
        if (m) U8(a) = (u8)(U8(a) & ~bits);
        else U8(a) = (u8)((U8(a) & ~bits) | (en_keep[j] & bits));
    }
    static const u16 aen_at[5] = {0x18e, 0x18e, 0x18d, 0x18d, 0x18c};
    for (u32 j = 0; j < 5; j++) {
        for (u32 i = 0; i < 6; i++) U8(ADESC + 0x16u + 6u * (6u + j) + i) = (u8)(m ? 0 : alab_keep[j][i]);
        u32 a = ADESC + aen_at[j];
        u8 bits = (u8)(3u << en_sh[j]);
        if (m) U8(a) = (u8)(U8(a) & ~bits);
        else U8(a) = (u8)((U8(a) & ~bits) | (aen_keep[j] & bits));
    }
}

/* After the main view's page draw (STEP VIEW's sg_page, weak): E's box is the folder, F's empty.
 * The plane takes x, y from the bottom. E's box x 80-98, rows 36-55; the name rows 42-46, centred on
 * x 89; the arrow (NOTE SETUP's, 3 px over 1 px) rows 48-49. With a trig mode's box under the knobs
 * (CHROMATIC, SLOTS ...) the knobs take compact rows: the values at rows 25-29, the box below (238
 * drew over the box: Zach's photo, 21 Nov). */
/* 253: MULTI's AMP page. The LEVEL knob is ATK (AMP's p5, the live lane's byte 17, stored 127 - ATK)
 * instead of the track's level, and the LEV column is ATK's cell: the six cells' size (x 40-58), a
 * dotted line between it and A (x 59, rows 1-27), the cells' dotted line under it (row 28). A, B, C
 * are DEC, SUS, REL; F is blank (mu_amp_ui). Other pages and machines keep LEV. */
#define ENC_TURN ((void (*)(u32, int))0x40031944u)    /* stock's encoder event: (encoder, detents) */
#define WIDGET ((void (*)(int, int, u32, int, u32, u32, void *))0x400479b4u)
static int atk_page(void) { return is_multi() && PAGE() == 2u && !U32(0x46c7dd26u); }

/* 255: MULTIFILTER, FX1 FILTER on a MULTI track (the engine: mflt.c). FX1's page: LEVEL ATK, A DEC,
 * B SUS, C REL, D BASE, E WDTH, F ENV (bipolar); SETUP: A VEL, D HP and E LP (12 / 24 dB), F KEYT
 * (0..127 = 0..200 %), B HPQ, C LPQ (258; the click on D / E to come). The bytes are FX1's own (main page
 * lane 18..23, SETUP lane 50..55, saved with the Part); ATK has none of FX1's left and lives in the
 * MULTI track's FLEX TSNS byte (unused: MULTI never timestretches), stored ATK + 64 so its 64 default
 * is ATK 0. FILTER's descriptor is shared by every FILTER, so it is relabelled only while FX1's page
 * belongs to a MULTI track (not while FX2's page is up). */
#define FILT_P 0x400d47aau
#define FX1_TYPE(t) U8(PART() + 0x8ed80u + (t))
#define PG1_FX1(t) (PART() + 0x8ed80u + 0x11au + 24u * (t) + 12u)
#define SET_FX1(t) (PART() + 0x8ed80u + 0x2f2u + 30u * (t) + 12u)
#define TSNS_AT(t) (PART() + 0x8ed80u + 0x1dau + 30u * (t) + 6u + 5u)
#define LN(t, k) (0x80000810u + 72u * (t) + (k))
static int mflt_track(void) { return is_multi() && FX1_TYPE(TRACK()) == 4u; }
static int mflt_page(void) { return mflt_track() && PAGE() == 3u && !U32(0x46c7dd26u); }
static void put32(u32 a, u32 v) { U8(a) = (u8)(v >> 24); U8(a + 1) = (u8)(v >> 16); U8(a + 2) = (u8)(v >> 8); U8(a + 3) = (u8)v; }
static u32 get32(u32 a) { return (u32)U8(a) << 24 | (u32)U8(a + 1) << 16 | (u32)U8(a + 2) << 8 | U8(a + 3); }
static void part_edited(void) {           /* as stock's LEVEL edit marks its Part */
    u32 b = U32(0x46c82456u), bit = 1u << (U8(0x100b14cfu) & 3u);
    U8(b + 0x95048u) = (u8)(U8(b + 0x95048u) | bit);
    U8(0x100b145eu) = (u8)(U8(0x100b145eu) | bit);
    U32(b + 0x9b332u) = 1; U32(0x100f8598u) = 1;
}
u32 mf_atk_get(void) { return (U8(LN(TRACK(), 0x25u)) + 64u) & 127u; }
static void atk_set(u32 t, u32 v) {
    u8 b = (u8)((v + 64u) & 127u);
    U8(TSNS_AT(t)) = b; U8(LN(t, 0x25u)) = b;
}
/* stock FILTER's main slots relabelled: k, label, formatter, handler */
static const char fl_lab[12][6] = {"DEC", "SUS", "REL", "BASE", "WDTH", "ENV", "VEL", "HPQ", "LPQ", "HP", "LP", "KEYT"};
#define FL_N 0x192u
/* 256: only the fields relabelled are saved (at each relabel) and put back: other code changes this
 * descriptor at run time, and a whole-descriptor restore from the first draw's copy crashed the unit
 * on FX2 -> FX1 (EXCEPTION VEC:04). Offset, length. */
static const u16 fl_seg[][2] = {
    {0x09, 13}, {0x16, 72},
    {0x9a + 4 * 6, 20},
    {0xca + 4 * 3, 4}, {0xca + 4 * 5, 28},
    {0xfa + 4 * 6, 20},
    {0x12a + 4 * 3, 4}, {0x12a + 4 * 5, 24},
    {0x18c, 6},
};
#define FL_NSEG (sizeof fl_seg / sizeof fl_seg[0])
static u8 fl_keep[FL_N] DATA, fl_shown DATA;
static void fl_ui(void) {
    /* 258: on any MULTI track (not only with FX1 FILTER), so FX1's list already reads MULTIFILTER */
    u32 m = is_multi() && PAGE() != 4u, k, j;     /* FX1 SETUP opens from any page; FX2's FILTER stays stock */
    if (m == fl_shown) return;
    fl_shown = (u8)m;
    if (!m) {
        for (j = 0; j < FL_NSEG; j++) for (k = 0; k < fl_seg[j][1]; k++) U8(FILT_P + fl_seg[j][0] + k) = fl_keep[fl_seg[j][0] + k];
        return;
    }
    for (j = 0; j < FL_NSEG; j++) for (k = 0; k < fl_seg[j][1]; k++) fl_keep[fl_seg[j][0] + k] = U8(FILT_P + fl_seg[j][0] + k);
    for (k = 0; k < 2; k++) {                       /* D, E take stock HP's and LP's (slots 6, 7) */
        u32 d = 9u + k, s0 = 6u + k;
        put32(FILT_P + 0x9au + 4u * d, get32(FILT_P + 0x9au + 4u * s0));
        put32(FILT_P + 0xcau + 4u * d, get32(FILT_P + 0xcau + 4u * s0));
        put32(FILT_P + 0xfau + 4u * d, get32(FILT_P + 0xfau + 4u * s0));
        put32(FILT_P + 0x12au + 4u * d, 0);
    }
    const char *nm = "MULTIFILTER";
    for (k = 0; k < 13; k++) U8(FILT_P + 9u + k) = (u8)(k < 11 ? nm[k] : 0);
    for (k = 0; k < 12; k++) for (u32 i = 0; i < 6; i++) U8(FILT_P + 0x16u + 6u * k + i) = (u8)fl_lab[k][i];
    /* D BASE plain (stock D is DPTH, bipolar), F ENV bipolar (stock F is DEC) */
    put32(FILT_P + 0xcau + 4u * 3u, 0); put32(FILT_P + 0x12au + 4u * 3u, 0x40032814u);
    put32(FILT_P + 0xcau + 4u * 5u, 0x4003c7a0u); put32(FILT_P + 0x12au + 4u * 5u, 0x400328e4u);
    /* SETUP A VEL: a plain 0..127 knob; D / E: stock HP's and LP's slope widgets; F KEYT plain */
    put32(FILT_P + 0x9au + 4u * 6u, 128u); put32(FILT_P + 0xcau + 4u * 6u, 0); put32(FILT_P + 0xfau + 4u * 6u, 0);
    put32(FILT_P + 0x12au + 4u * 6u, 0x40032814u);
    for (k = 7; k < 9; k++) {                       /* 258: SETUP B HPQ, C LPQ: plain 0..127 knobs */
        put32(FILT_P + 0x9au + 4u * k, 128u); put32(FILT_P + 0xcau + 4u * k, 0);
        put32(FILT_P + 0xfau + 4u * k, 0); put32(FILT_P + 0x12au + 4u * k, 0x40032814u);
    }
    put32(FILT_P + 0xcau + 4u * 11u, 0);
    /* nibbles: all six main knobs, no link icon; all six SETUP knobs */
    U8(FILT_P + 0x18cu) = 0x11; U8(FILT_P + 0x18du) = 0x11; U8(FILT_P + 0x18eu) = 0x11;
    U8(FILT_P + 0x18fu) = 0x11; U8(FILT_P + 0x190u) = 0x11; U8(FILT_P + 0x191u) = 0x11;
}
/* FX1 turned to FILTER on a MULTI track (seen at the main view's draw): an open band, no envelope
 * movement, KEYT 100 %, ATK 0. A track first seen (the load) keeps what it has, unless its FILTER
 * is untouched (stock's own defaults: a narrow band under MULTI's mapping). */
static u8 fx1_seen[8] DATA = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
/* 257: a track turned MULTI starts with both ATKs at 0 (AMP's byte 127, FX1's TSNS 64);
 * Q8: and AMP DEC 0, SUS 127, REL 2 */
static u8 mach_seen[8] DATA = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
static void atk_defaults(void) {
    u32 t = TRACK(), m = MACHINE(t);
    if (!MIDIMODE() && m == 5u && mach_seen[t] != 0xffu && mach_seen[t] != 5u) {
        u32 a = PART() + 0x8ed80u + 0x11au + 24u * t + 11u;
        U8(a) = 127; U8(LN(t, 17u)) = 127;
        /* Q8: AMP DEC 0, SUS 127, REL 2 (A / B / C, the page's bytes 6-8, lanes 12-14) */
        static const u8 amp[3] = {0, 127, 2};
        for (u32 i = 0; i < 3; i++) { U8(a - 5u + i) = amp[i]; U8(LN(t, 12u + i)) = amp[i]; }
        atk_set(t, 0);
        part_edited();
    }
    if (!MIDIMODE()) mach_seen[t] = (u8)m;
}
static void fl_defaults(void) {
    u32 t = TRACK(), f = FX1_TYPE(t), i;
    atk_defaults();
    static const u8 stock1[6] = {0, 127, 0, 64, 0, 64};    /* FILTER's own defaults, untouched */
    u32 fresh = 1;
    for (i = 0; i < 6; i++) if (U8(PG1_FX1(t) + i) != stock1[i]) fresh = 0;
    if (is_multi() && f == 4u && (fresh || (fx1_seen[t] != 0xffu && fx1_seen[t] != 4u))) {
        static const u8 m1[6] = {0, 127, 0, 0, 127, 64}, s1[6] = {0, 0, 0, 0, 0, 64};
        for (i = 0; i < 6; i++) {
            U8(PG1_FX1(t) + i) = m1[i]; U8(LN(t, 18u + i)) = m1[i];
            U8(SET_FX1(t) + i) = s1[i]; U8(LN(t, 50u + i)) = s1[i];
        }
        atk_set(t, 0);
        part_edited();
    }
    if (is_multi() && f == 4u)                 /* HP / LP slope: 0 or 1 (stock Q's BOTH was 3) */
        for (i = 3; i < 5; i++) if (U8(SET_FX1(t) + i) > 1u) { U8(SET_FX1(t) + i) = 0; U8(LN(t, 50u + i)) = 0; }
    fx1_seen[t] = (u8)f;
}
/* from the LEVEL handler's entry (mu_lvl): 1 = taken. The turn is encoder F's, reversed (the byte is
 * 127 - ATK), with F's nibble on for it: F's own knob stays inert. */
#define MAIN_DRAW ((void (*)(int))0x4004d948u)
#define ACCEL ((int (*)(u32, int))0x4003249cu)    /* stock LEVEL's acceleration: (encoder, detents) */
/* 257: ATK steps as the other knobs do: stock's knob step (0x40032814 -> 0x4003240c: the per-encoder
 * speed and remainder at 0x46c7dede / 0x46c7d244 + 20 k, x7 while encoder k is pushed, key 0x38 + k,
 * the 0..127 clamp) for k = 6, LEVEL: its own speed record and its push (0x3e). */
#define KNOB_STEP ((int (*)(u32, int, int))0x40032814u)
/* 258: the knob's raised value display, as the others: encoder k's +4 in stock's state (0x46c7d244
 * + 20 k), 20 at a turn (stock's dispatcher, 0x40055444), run down by stock's timer (0x4005213c, k 0-6)
 * and drawn by the widget while over 3; ATK's widget is drawn as k 6 */
#define KNOB_ANIM U32(0x46c7d244u + 20u * 6u + 4u)
static int atk_step(int cur, int delta) {
    int v = KNOB_STEP(6u, delta, cur);
    return v < 0 ? 0 : v > 127 ? 127 : v;
}
u32 mf_lvl_take(u32 enc, int delta) {
    (void)enc;
    if (mflt_page()) {
        atk_set(TRACK(), (u32)atk_step((int)mf_atk_get(), delta));
        part_edited();
        KNOB_ANIM = 20;
        MAIN_DRAW(-1);
        return 1;
    }
    if (!atk_page()) return 0;
    /* 256: written here, not as encoder F's turn (which drew F's knob, reversed, over the blank slot) */
    u32 t = TRACK(), a = PART() + 0x8ed80u + 0x11au + 24u * t + 11u;
    u8 b = (u8)(127 - atk_step(127 - (int)(U8(a) & 127u), delta));
    U8(a) = b; U8(LN(t, 17u)) = b;
    part_edited();
    KNOB_ANIM = 20;
    MAIN_DRAW(-1);
    return 1;
}
/* 260: HPQ / LPQ on a click of encoder D / E (push and let go, no turn) on MULTIFILTER's page: D
 * reads HPQ instead of BASE, E LPQ instead of WDTH, until clicked again; push + turn is stock's
 * faster turn and toggles nothing. The Q values are FX1's SETUP B and C (lane 51, 52). Which one
 * shows is not saved: a load shows BASE and WDTH. */
static u8 q_on[8][2] DATA, q_turned[3] DATA;
/* V2: a click of F steps what ENV moves: both edges (ENV), BASE's alone (ENVB), the top one alone (ENVW).
 * It lives in the Part's FLEX TSTR byte (mflt.c mflt_fill): 0 both, 2 BASE, 3 WDTH. F's label says
 * which, written into FILTER's descriptor at each draw (fl_ui's saved segment covers the labels). */
#define ENVM_AT(t) (PART() + 0x8ed80u + 0x1dau + 30u * (t) + 6u + 4u)
static u32 envm_get(u32 t) { u32 v = U8(ENVM_AT(t)); return v == 2u ? 1u : v == 3u ? 2u : 0u; }
/* U6: only on MULTIFILTER's page itself. With FX1's SETUP window open over it (0x460d175c, the open
 * window's record, 0 with none) D and E are SETUP's HP and LP slope switches: with E clicked to LPQ a
 * turn of E in SETUP edited LPQ unseen and the switch never got it (Zach, 28 Nov 2026: "the lp24 knob
 * gets stuck there"). */
static int q_page(void) { return mflt_page() && !U32(0x460d175cu); }
#define ENC_HELD(e) (U32(0x46c7d8eeu + (0x38u + (e)) * 24u) != 0)
#define KNOB_ANIM_K(k) U32(0x46c7d244u + 20u * (k) + 4u)
/* from stock's key handler's entry (0x40031734, mu_qkey): never takes the key */
void mf_q_key(u32 code, u32 down) {
    if (code < 0x3bu || code > 0x3du) return;
    u32 e = code - 0x3bu;
    if (down) { q_turned[e] = 0; return; }
    if (!q_page() || q_turned[e]) return;
    if (e == 2u) {
        static const u8 next[3] = {2, 3, 0};
        u32 t = TRACK();
        U8(ENVM_AT(t)) = next[envm_get(t)];
        part_edited();
    } else q_on[TRACK()][e] ^= 1u;
    MAIN_DRAW(-1);
}
/* from stock's encoder dispatch (0x40031944, mu_qturn): 1 = taken (D / E showing a Q) */
extern u8 mt_on;
static u8 cpu_sel DATA;                 /* S1: the F cell's reading, stepped by a turn of F (mf_q_turn) */
u32 mf_q_turn(u32 enc, int delta) {
    if (enc == 5u && atk_page()) {              /* S1: F on MULTI's AMP page steps the load reading */
        int k = (int)cpu_sel + (delta > 0 ? 1 : -1);
        cpu_sel = (u8)(k < 0 ? 6 : k > 6 ? 0 : k);
        mt_on = cpu_sel != 0u;
        MAIN_DRAW(-1);
        return 1;
    }
    if (enc == 5u) {                            /* V2: F turned while pushed: the push is not a click */
        if (ENC_HELD(enc)) q_turned[2] = 1;
        return 0;
    }
    if (enc != 3u && enc != 4u) return 0;
    u32 e = enc - 3u;
    if (ENC_HELD(enc)) q_turned[e] = 1;
    if (!q_page() || !q_on[TRACK()][e]) return 0;
    u32 t = TRACK();
    int v = KNOB_STEP(enc, delta, (int)(U8(LN(t, 51u + e)) & 127u));
    u8 b = (u8)(v < 0 ? 0 : v > 127 ? 127 : v);
    U8(SET_FX1(t) + 1u + e) = b; U8(LN(t, 51u + e)) = b;
    part_edited();
    KNOB_ANIM_K(enc) = 20;
    MAIN_DRAW(-1);
    return 1;
}
/* D and E's cells on MULTIFILTER's page: a Q shown over the stock knob, and the click arrow */
extern unsigned mflt_chunk, mflt_gseen[8], mflt_elshow, mflt_avshow, mt_show[8];
static void q_cells(u32 page) {
    if (page != 3u || !mflt_track()) return;
    u32 t = TRACK(), boxed = U32(0x460d16f0u) != 0;

    int ky = boxed ? 32 : 8;
    for (u32 e = 0; e < 2; e++) {
        int x = 60 + 20 * (int)e;
        if (q_on[t][e]) {
            FILL(PLANE, x, ky, x + 18, ky + (boxed ? 13 : 26), 0);
            WIDGET(x, ky, 3u + e, (int)(U8(LN(t, 51u + e)) & 127u), boxed ? 6u : 0u, 0u, PLANE);
            TEXT(FONT, PLANE, x + 9, ky + (boxed ? 9 : 20), 1, 0, (const char *)0x400b451du, e ? "LPQ" : "HPQ");
        }
        if (!boxed) {                               /* the click arrow under the knob */
            FILL(PLANE, x + 8, 10, x + 10, 10, 1);
            FILL(PLANE, x + 9, 9, x + 9, 9, 1);
        }
    }
    if (!boxed) {                                   /* V2: and F's, the ENV switch */
        FILL(PLANE, 108, 10, 110, 10, 1);
        FILL(PLANE, 109, 9, 109, 9, 1);
    }
}
static void fl_envlab(void) {
    static const char lab[3][6] = {"ENV", "ENVB", "ENVW"};
    if (!fl_shown) return;
    u32 m = mflt_track() ? envm_get(TRACK()) : 0;
    for (u32 i = 0; i < 6; i++) U8(FILT_P + 0x16u + 6u * 5u + i) = (u8)lab[m][i];
}
static u8 atk_drawn DATA;
static void atk_cell(u32 page) {
    u32 fl = page == 3u && mflt_track();
    u32 on = (page == 2u && is_multi()) || fl, y;
    if (on) {
        u32 boxed = U32(0x460d16f0u) != 0;
        FILL(PLANE, 39, 63 - 30, 58, 63 - 1, 0);
        FILL(PLANE, 39, 63 - 30, 39, 63 - 1, 1);          /* ATK's left edge, where LEV's was (x 42) */
        for (y = 1; y <= 27; y++) FILL(PLANE, 59, 63 - (int)y, 59, 63 - (int)y, (y & 1u) ? 0 : 1);
        for (y = 41; y <= 57; y += 2) FILL(PLANE, (int)y, 63 - 28, (int)y, 63 - 28, 1);
        int ky = boxed ? 48 : 36;
        int av = fl ? (int)mf_atk_get() : 127 - (int)(U8(0x80000810u + 72u * TRACK() + 17u) & 127u);
        WIDGET(40, ky, 6u, av, boxed ? 6u : 0u, 0u, PLANE);
        TEXT(FONT, PLANE, 49, ky + (boxed ? 9 : 20), 1, 0, (const char *)0x400b451du, "ATK");  /* after: the knob clears row 7 */
        /* S1: on the AMP page, blank F shows MULTI's load, in % of a 16-sample chunk (4096 DTCN0
         * counts). A turn of F steps the reading and it stays. The first: above, the last second's
         * worst chunk; below, its average and the voices sounding on all MULTI tracks. Then the
         * phases, a second's average in tenths of %: PRI the primary's render, RND the extensions'
         * fetches, INT their interpolation, FLT the filters, MIX gains and mixes, ENV envelopes
         * (2756 chunks x 4096 counts / 1000 = 11289). They are timed only while one shows. */
        if (!fl) {
            static char pc[8], pl[8];
            static const char lab[7][4] = {"", "PRI", "RND", "INT", "FLT", "MIX", "ENV"};
            u32 k = cpu_sel, v;
            mt_on = k != 0u;
            if (!k) {
                u32 nv = 0;
                for (u32 x = 0; x < 64; x++) if (mu_env_st[x]) nv++;
                SPRINTF(pl, "%d", (int)(mflt_elshow * 100u / 4096u));         /* the upper row */
                SPRINTF(pc, "%d %d", (int)(mflt_avshow * 100u / 4096u), (int)nv);
            } else {
                static const u8 slot[7] = {0, 1, 4, 0, 5, 6, 2};
                if (k == 3u) v = (mt_show[3] > mt_show[4] ? mt_show[3] - mt_show[4] : 0u) / 11289u;
                else v = mt_show[slot[k]] / 11289u;
                SPRINTF(pc, "%d.%d", (int)(v / 10u), (int)(v % 10u));
                for (u32 i = 0; i < 4; i++) pl[i] = lab[k][i];
            }
            TEXT(FONT, PLANE, 109, 28, 1, 0, "XXXX", pl);
            TEXT(FONT, PLANE, 109, 18, 1, 0, "XXXXX", pc);
        }
        /* 265: a CPU guard (MULTIFILTER's or MULTI's render guard) acted in the last second: "!" */
        if (mflt_chunk - mflt_gseen[TRACK()] < 2756u && mflt_gseen[TRACK()]) TEXT(FONT, PLANE, 56, ky + (boxed ? 9 : 20), 1, 0, "X", "!");
    } else if (atk_drawn) {
        FILL(PLANE, 39, 63 - 30, 41, 63 - 1, 0);
        FILL(PLANE, 42, 63 - 30, 42, 63 - 0, 1);          /* the frame's line right of the tempo */
    }
    atk_drawn = (u8)on;
}

void mf_page(u32 page) {
    static char nm[RLEN + 1], four[5];
    atk_cell(page);
    q_cells(page);
    if (page != 0 || !is_multi()) return;
    u32 i, n, boxed = U32(0x460d16f0u) != 0;   /* a trig mode's box (CHROMATIC ...): the knobs' compact rows */
    if (boxed) {
        FILL(PLANE, 80, 63 - 29, 98, 63 - 25, 0);
        FILL(PLANE, 100, 63 - 29, 118, 63 - 25, 0);
    } else {
        FILL(PLANE, 80, 63 - 55, 98, 63 - 36, 0);
        FILL(PLANE, 100, 63 - 55, 118, 63 - 36, 0);
    }
    u32 sl = U8(SLOTB(TRACK()));
    if (sl < 128u && folder_of(sl, nm, sizeof nm)) {
        const char *lf = leaf(nm);
        for (i = 0; i < 4 && lf[i]; i++) four[i] = (char)upc(lf[i]);
        four[i] = 0;
    } else {
        four[0] = '-'; four[1] = '-'; four[2] = 0;
    }
    n = len(four);
    if (boxed) {                   /* the value row, 25-29; no room for the arrow */
        TEXT(FONT, PLANE, 89 - (int)(4 * n - 1) / 2, 63 - 29, 0, 0, four, "%s", four);
        return;
    }
    TEXT(FONT, PLANE, 89 - (int)(4 * n - 1) / 2, 63 - 46, 0, 0, four, "%s", four);
    FILL(PLANE, 88, 63 - 48, 90, 63 - 48, 1);
    FILL(PLANE, 89, 63 - 49, 89, 63 - 49, 1);
}

/* ---- scanning the card ---- */
static u8 scan_save[SCAN_STATE_LEN];
static u8 scan_tab[SCAN_MAX * 12];
static const char scan_ext[] = "";

#define PMAX 48        /* presets a set */
static char dir_name[NMAX][NLEN + 1];
static u32 dir_n;
static char file_name[FMAX][NLEN + 6];
static u32 file_n;
static char pre_name[PMAX][NLEN + 6];
static u32 pre_n;
static char path[PATH_N];
static const char *msg[3];

static void borrow(void) { for (u32 i = 0; i < SCAN_STATE_LEN; i++) scan_save[i] = SCAN_STATE[i]; }
static void restore(void) { for (u32 i = 0; i < SCAN_STATE_LEN; i++) SCAN_STATE[i] = scan_save[i]; }

static int ends(const char *s, const char *e) {
    u32 n = len(s), m = len(e);
    if (n <= m) return 0;
    for (u32 i = 0; i < m; i++) if (upc(s[n - m + i]) != e[i]) return 0;
    return 1;
}
static int is_audio(const char *s) { return ends(s, ".WAV") || ends(s, ".AIF") || ends(s, ".AIFF"); }

enum { K_DIRS, K_AUDIO, K_PRESETS };
/* the folders (K_DIRS), audio files or presets (.TXT, the extension cut) in path, sorted by name.
 * -1 the scan failed, -2 too many / too long. */
static int scan(int kind) {
    int n, i;
    u32 kept = 0, max = kind == K_DIRS ? NMAX : kind == K_AUDIO ? FMAX : PMAX;
    borrow();
    n = DIRSCAN(path, scan_tab, scan_ext, 0, 0);
    if (n < 0) { restore(); return kind == K_PRESETS ? 0 : -1; }   /* no PRESETS folder: none */
    for (i = 0; i < n && i < SCAN_MAX; i++) {
        u8 *rec = scan_tab + i * 12;
        const char *nm = *(const char **)rec;
        u32 d = *(u32 *)(rec + 4);
        if (!nm || !nm[0] || nm[0] == '.') continue;
        if (kind == K_DIRS ? !d : d) continue;
        if (kind == K_DIRS && (eq(nm, "PRESETS") || eq(nm, "CYCLES"))) continue;
        if (kind == K_AUDIO && !is_audio(nm)) continue;
        if (kind == K_PRESETS && !ends(nm, ".TXT")) continue;
        if (kept >= max || len(nm) > NLEN) {
            if (kind == K_PRESETS) continue;
            restore(); return -2;
        }
        if (kind == K_DIRS) cpy(dir_name[kept], nm, NLEN + 1);
        else if (kind == K_AUDIO) cpy(file_name[kept], nm, NLEN + 6);
        else { cpy(pre_name[kept], nm, NLEN + 6); pre_name[kept][len(nm) - 4] = 0; }
        kept++;
    }
    restore();
    return (int)kept;
}

/* what folder path holds, the scan state borrowed: bit 0 audio files, bit 1 folders (PRESETS aside) */
static u32 probe(void) {
    int n = DIRSCAN(path, scan_tab, scan_ext, 0, 0);
    u32 r = 0;
    for (int i = 0; i < n && i < SCAN_MAX; i++) {
        u8 *rec = scan_tab + i * 12;
        const char *nm = *(const char **)rec;
        if (!nm || !nm[0] || nm[0] == '.') continue;
        if (*(u32 *)(rec + 4)) { if (!eq(nm, "PRESETS") && !eq(nm, "CYCLES")) r |= 2; }
        else if (is_audio(nm)) r |= 1;
    }
    return r;
}

/* path = <Set>/AUDIO/MULTI[/<set>[/PRESETS]] */
static void set_path(const char *set, int presets) {
    cpy(path, SET_PATH, PATH_N);
    u32 l = len(path);
    cpy(path + l, "/AUDIO/MULTI", PATH_N - l);
    if (!set) return;
    l = len(path); cpy(path + l, "/", PATH_N - l);
    l = len(path); cpy(path + l, set, PATH_N - l);
    if (!presets) return;
    l = len(path); cpy(path + l, "/PRESETS", PATH_N - l);
}

static void popup2(const char *a, const char *b) {
    msg[0] = a; msg[1] = b;
    POPUP("MULTI", 2, msg, 0, 0);
}

static int load_set(u32 t, const char *set);

/* ---- presets: the track's bytes in the Part ---- */
#define NB 6
static const struct { char name[6]; u16 off, stride, n; } blk[NB] = {
    {"FX1",   0x000,  1,  1},     /* FX1 type */
    {"FX2",   0x008,  1,  1},     /* FX2 type */
    {"SRC",   0x030, 30,  6},     /* PLAYBACK page 1, FLEX's block (+0x2a + 6) */
    {"PAGES", 0x11a, 24, 24},     /* LFO AMP FX1 FX2 page 1 */
    {"SRC2",  0x1e0, 30,  6},     /* PLAYBACK SETUP, FLEX's block (+0x1da + 6) */
    {"SETUP", 0x2f2, 30, 30},     /* LFO AMP FX1 FX2 page 2, LFO MULT / TRIG */
};
#define LFOD_OFF 0x1702u          /* the LFO design, 16 bytes a track */
#define BLOB 84
static u8 part_buf[PART_LEN] __attribute__((aligned(4)));
static u8 blob[BLOB], fblob[BLOB];
static char ftext[600];
static u8 fobj[24] __attribute__((aligned(4)));
static u8 iob[0x1000] __attribute__((aligned(4)));
static const char magic[] = "OZ MULTI PRESET 1\n";

static void get_blob(u32 t, u8 *b) {
    const volatile u8 *p = (const volatile u8 *)PART_AT();
    u32 k = 0;
    for (u32 i = 0; i < NB; i++)
        for (u32 j = 0; j < blk[i].n; j++) b[k++] = p[blk[i].off + blk[i].stride * t + j];
    for (u32 j = 0; j < 16; j++) b[k++] = p[LFOD_OFF + 16u * t + j];
}

static void put_blob(u32 t, const u8 *b) {
    const volatile u8 *p = (const volatile u8 *)PART_AT();
    for (u32 i = 0; i < PART_LEN; i++) part_buf[i] = p[i];
    u32 k = 0;
    for (u32 i = 0; i < NB; i++)
        for (u32 j = 0; j < blk[i].n; j++) part_buf[blk[i].off + blk[i].stride * t + j] = b[k++];
    for (u32 j = 0; j < 16; j++) part_buf[LFOD_OFF + 16u * t + j] = b[k++];
    PASTE(part_buf, U8(0x100b14cfu) & 3u);
}

static const char hexd[] = "0123456789ABCDEF";
/* the text of a blob: the magic, then a line a block, its name and its bytes in hex */
static u32 to_text(const u8 *b, char *o) {
    u32 n = 0, k = 0;
    for (const char *m = magic; *m; m++) o[n++] = *m;
    for (u32 i = 0; i <= NB; i++) {
        const char *nm = i < NB ? blk[i].name : "LFOD";
        u32 c = i < NB ? blk[i].n : 16;
        while (*nm) o[n++] = *nm++;
        for (u32 j = 0; j < c; j++) { o[n++] = ' '; o[n++] = hexd[b[k] >> 4]; o[n++] = hexd[b[k] & 15]; k++; }
        o[n++] = '\n';
    }
    return n;
}

static int hexv(int c) {
    c = upc(c);
    return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}

/* the blob of a text as to_text writes it; 0 not one */
static int from_text(const char *s, u32 n, u8 *b) {
    u32 i = 0, k = 0;
    for (const char *m = magic; *m; m++, i++) if (i >= n || s[i] != *m) return 0;
    for (u32 l = 0; l <= NB; l++) {
        u32 c = l < NB ? blk[l].n : 16;
        while (i < n && s[i] != ' ' && s[i] != '\n') i++;          /* the name */
        for (u32 j = 0; j < c; j++) {
            if (i + 2 >= n || s[i] != ' ') return 0;
            int hi = hexv(s[i + 1]), lo = hexv(s[i + 2]);
            if (hi < 0 || lo < 0) return 0;
            b[k++] = (u8)(hi << 4 | lo);
            i += 3;
        }
        while (i < n && s[i] != '\n') i++;
        i++;
    }
    return 1;
}

/* preset k of set's, into b; 0 failed */
static int read_preset(const char *set, const char *name, u8 *b) {
    static u8 dummy[BLOB];
    u32 n = to_text(dummy, ftext), l;
    set_path(set, 1);
    l = len(path); cpy(path + l, "/", PATH_N - l);
    l = len(path); cpy(path + l, name, PATH_N - l);
    l = len(path); cpy(path + l, ".TXT", PATH_N - l);
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) < 0) return 0;
    int ok = F_READ(fobj, ftext, n) == 1;
    F_CLOSE(fobj);
    return ok && from_text(ftext, n, b);
}

static int write_preset(const char *set, const char *name, const u8 *b) {
    u32 n = to_text(b, ftext), l;
    set_path(set, 1);
    l = len(path);
    cpy(path + l, "/", PATH_N - l);
    cpy(path + l + 1, name, PATH_N - l - 1);
    l = len(path); cpy(path + l, ".TXT", PATH_N - l);
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) {
        set_path(set, 1);
        MKDIR(path);                    /* the set's first preset */
        set_path(set, 1);
        l = len(path);
        cpy(path + l, "/", PATH_N - l);
        cpy(path + l + 1, name, PATH_N - l - 1);
        l = len(path); cpy(path + l, ".TXT", PATH_N - l);
        if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) return 0;
    }
    int ok = F_WRITE(fobj, ftext, n) == 1;
    F_CLOSE(fobj);
    return ok;
}

/* ---- the window ---- */
#define ROWS 7
#define TOP 9          /* the first row's top, from the screen's top */
#define PITCH 7
static u32 w_win DATA;
static u8 w_pushed DATA;
static u8 w_t, w_screen;          /* the track; 0 the sets, 1 a set's presets */
static u32 w_sel, w_top, w_set;   /* the cursor and first row shown; the set the presets screen shows */
static char w_rel[RLEN + 1];      /* the folder listed, under AUDIO/MULTI ("" the top; 246) */
static char w_full[RLEN + 1];     /* a row's set path: w_rel/<name> */
static char w_setp[RLEN + 1];     /* the presets screen's set */
static u8 w_grp[NMAX];            /* 1: a folder of folders (no audio files): opens */
static char w_rowb[NLEN + 2];
static const char *full(u32 i) {
    u32 l = 0;
    cpy(w_full, w_rel, RLEN + 1);
    l = len(w_full);
    if (l) { cpy(w_full + l, "/", RLEN + 1 - l); l++; }
    cpy(w_full + l, dir_name[i], RLEN + 1 - l);
    return w_full;
}
static int w_mark;                /* the row '>' marks, -1 none */
static char w_line[48];
static char ed_name[NLEN + 1];
static u8 w_func;                 /* YES came through FUNC's sub-map (mf_fmap) */
static const char *w_note;        /* a line in place of the footer's hints, until the next key */
static u8 w_clear;                /* FUNC + YES on a set: the next YES clears its slots */
static char w_buf[40];

extern u32 mf_layer_rec[];

static void w_closed(void) {
    w_win = 0;
    if (w_pushed) { w_pushed = 0; LPOP(mf_layer_rec); }
}

static void w_close(void) {
    if (w_win) WDESTROY(&w_win);
    w_closed();
    SCRDIRTY = 1;
}

/* screen coordinates from the top, as the mock; the surface counts y from the bottom */
static void box(u32 s, int x1, int top, int x2, int bottom, int m) { FILL((void *)s, x1, 63 - bottom, x2, 63 - top, m); }
static void put(u32 s, int x, int top, const char *t) { TEXTW(FONT, s, x, 59 - top, -1, t); }
static int wid(const char *t) { return TWIDTH(FONT, -1, t); }
/* t cut to w pixels, into w_line */
static const char *fit(const char *t, int w) {
    u32 n = 0;
    while (t[n] && n + 1 < sizeof w_line) { w_line[n] = (char)upc(t[n]); n++; }
    w_line[n] = 0;
    while (n && wid(w_line) > w) w_line[--n] = 0;
    return w_line;
}

static char *put_u(char *p, u32 v) {
    char d[6]; u32 n = 0;
    do { d[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *p++ = d[--n];
    return p;
}

static u32 rows_n(void) { return w_screen ? pre_n + 1 : dir_n; }
static const char *row_name(u32 r) {
    if (w_screen) return r ? pre_name[r - 1] : "NO PRESET";
    if (!w_grp[r]) return dir_name[r];
    cpy(w_rowb, dir_name[r], NLEN + 1);
    u32 l = len(w_rowb);
    w_rowb[l] = '/'; w_rowb[l + 1] = 0;
    return w_rowb;
}

static void note(const char *m);
static void w_draw(void) {
    if (!w_win) return;
    u32 s = w_win + 36;
    char right[16], *p;
    WCLEAR(s);
    box(s, 0, 0, 127, 63, 0);
    /* the title band, white on black: MULTI SETS or the set's name; the track (and n/N on the sets) */
    p = right; *p++ = 'T'; p = put_u(p, w_t + 1u);
    if (!w_screen) { *p++ = ' '; *p++ = ' '; p = put_u(p, w_sel + 1u); *p++ = '/'; p = put_u(p, dir_n); }
    *p = 0;
    int rw = wid(right);
    put(s, 127 - rw, 1, right);
    put(s, 1, 1, fit(w_screen ? leaf(w_setp) : w_rel[0] ? leaf(w_rel) : "MULTI SETS", 127 - rw - 5));
    box(s, 0, 0, 127, 6, -1);
    /* the rows */
    u32 n = rows_n();
    for (u32 r = 0; r < ROWS && w_top + r < n; r++) {
        u32 i = w_top + r;
        int y = TOP + PITCH * (int)r;
        if ((int)i == w_mark) put(s, 1, y, ">");
        put(s, 6, y, fit(row_name(i), 115));
        if (i == w_sel) box(s, 0, y - 1, 121, y + 5, -1);
    }
    /* the scroll bar, when the rows don't fit */
    if (n > ROWS) {
        int h = PITCH * ROWS, a = TOP - 1 + h * (int)w_top / (int)n, b = a + (h * ROWS / (int)n > 3 ? h * ROWS / (int)n : 3) - 1;
        box(s, 124, TOP - 1, 124, TOP - 2 + h, 1);
        box(s, 123, a, 125, b, 1);
    }
    /* the footer */
    if (w_note) put(s, 1, 58, w_note);
    else {
        put(s, 1, 58, w_screen ? "YES:LOAD  FUNC+YES:SAVE" : "YES:LOAD F+YES:CLEAR");
        const char *r = w_screen ? "LEFT:SETS" : "RIGHT:PRESETS";
        put(s, 127 - wid(r), 58, r);
    }
    box(s, 0, 57, 127, 63, -1);
    SCRDIRTY = 1;
}

static void note(const char *m) { w_note = m; w_draw(); }

static void w_scroll(void) {
    if (w_sel < w_top) w_top = w_sel;
    else if (w_sel >= w_top + ROWS) w_top = w_sel - (ROWS - 1);
}

/* the set the track's sample is in: its row, -1 none */
static int loaded_set(void) {
    static char cur[RLEN + 1];
    if (!folder_of(U8(SLOTB(w_t)), cur, sizeof cur)) return -1;
    for (u32 i = 0; i < dir_n; i++) if (eq(full(i), cur)) return (int)i;
    return -1;
}

static int same(const u8 *a, const u8 *b) { for (u32 i = 0; i < BLOB; i++) if (a[i] != b[i]) return 0; return 1; }

/* the presets screen of set i: its presets, '>' the one the track's values match */
static void show_presets(u32 i, const char *select) {
    w_screen = 1; w_set = i;
    cpy(w_setp, full(i), RLEN + 1);
    set_path(w_setp, 1);
    int n = scan(K_PRESETS);
    pre_n = n > 0 ? (u32)n : 0;
    get_blob(w_t, blob);
    w_mark = 0; w_sel = 0; w_top = 0;
    for (u32 k = 0; k < pre_n; k++) {
        if (w_mark == 0 && read_preset(w_setp, pre_name[k], fblob) && same(fblob, blob)) w_mark = (int)k + 1;
        if (select && eq(pre_name[k], select)) w_sel = k + 1;
    }
    if (!select) w_sel = (u32)w_mark;
    w_scroll();
    w_draw();
}

static void show_sets(void) {
    w_screen = 0;
    w_mark = loaded_set();
    w_sel = w_mark >= 0 ? (u32)w_mark : 0;
    if (w_set < dir_n && w_mark < 0) w_sel = w_set;
    w_top = 0;
    w_scroll();
    w_draw();
}

/* the folders of w_rel into dir_name, each marked set or folder of sets; the count, <= 0 none */
static int list_level(void) {
    set_path(w_rel[0] ? w_rel : 0, 0);
    int n = scan(K_DIRS);
    if (n <= 0) return n;
    dir_n = (u32)n;
    borrow();
    for (u32 i = 0; i < dir_n; i++) {
        set_path(full(i), 0);
        u32 r = probe();
        w_grp[i] = (u8)(!(r & 1) && (r & 2));
    }
    restore();
    return n;
}

static int w_create(void);
static void w_open(void) {
    static char cur[RLEN + 1];
    w_t = (u8)TRACK();
    w_note = 0; w_func = 0;
    /* open in the loaded set's folder, else the top */
    w_rel[0] = 0;
    if (folder_of(U8(SLOTB(w_t)), cur, sizeof cur)) {
        const char *lf = leaf(cur);
        if (lf != cur) { cpy(w_rel, cur, (u32)(lf - cur)); }
    }
    int n = list_level();
    if (n <= 0 && w_rel[0]) { w_rel[0] = 0; n = list_level(); }
    if (n <= 0) { popup2(n == 0 ? "NO FOLDERS IN" : "CAN'T READ", "AUDIO/MULTI"); return; }
    w_set = 0xffff;
    if (!w_create()) return;
    show_sets();
}

static u32 depth(void) {
    u32 d = w_rel[0] ? 1 : 0;
    for (const char *p = w_rel; *p; p++) if (*p == '/') d++;
    return d;
}

/* into row i's folder of sets */
static void enter(u32 i) {
    if (depth() >= MAXDEPTH) { note("FOLDERS GO 4 DEEP"); return; }
    static char keep[RLEN + 1];
    cpy(keep, w_rel, RLEN + 1);
    cpy(w_rel, full(i), RLEN + 1);
    int n = list_level();
    if (n <= 0) {
        cpy(w_rel, keep, RLEN + 1);
        list_level();
        note(n == 0 ? "EMPTY FOLDER" : "CAN'T READ");
        return;
    }
    w_set = 0xffff;
    show_sets();
}

/* up a level, the cursor on the folder left */
static void up(void) {
    static char was[NLEN + 1];
    const char *lf = leaf(w_rel);
    cpy(was, lf, NLEN + 1);
    if (lf == w_rel) w_rel[0] = 0; else w_rel[lf - w_rel - 1] = 0;
    if (list_level() <= 0) { w_rel[0] = 0; list_level(); }
    w_set = 0xffff;
    for (u32 i = 0; i < dir_n; i++) if (eq(dir_name[i], was)) w_set = i;
    show_sets();
}

/* ---- the window's keys (mf_layer) ---- */
void mf_k_ud(u32 key) {
    if (!w_win) { w_closed(); return; }
    w_note = 0; w_clear = 0;
    u32 n = rows_n();
    if (key == 0x33) { if (!w_sel) return; w_sel--; }
    else { if (w_sel + 1u >= n) return; w_sel++; }
    w_scroll();
    w_draw();
}

void mf_k_enc(u32 index, int delta) {
    (void)index;
    if (!w_win) { w_closed(); return; }
    mf_k_ud(delta < 0 ? 0x33 : 0x20);
}

void mf_k_no(void) {
    if (w_win && w_clear) { w_clear = 0; note("KEPT"); return; }
    w_close();
}
void mf_k_yes(void);
void mf_k_fyes(void) { w_func = 1; mf_k_yes(); w_func = 0; }
void mf_k_none(void) { if (!w_win) w_closed(); }

void mf_k_right(void) {
    if (!w_win) { w_closed(); return; }
    w_note = 0; w_clear = 0;
    if (!w_screen && w_sel < dir_n) { if (w_grp[w_sel]) enter(w_sel); else show_presets(w_sel, 0); }
}

void mf_k_left(void) {
    if (!w_win) { w_closed(); return; }
    w_note = 0; w_clear = 0;
    if (w_screen) show_sets();
    else if (w_rel[0]) up();
}

static void named(u32 confirmed);

/* the slots holding set's files: their number; clear != 0 clears them (the tracks playing from
 * them cut first) */
static u32 set_slots(const char *set, int clear) {
    static char nm[RLEN + 1], st[RLEN + 1];
    u32 n = 0;
    cpy(st, set, RLEN + 1);
    set = st;
    if (clear)
        for (u32 t = 0; t < 8; t++) {
            u32 sl = U8(SLOTB(t));
            if (sl < 128u && folder_of(sl, nm, sizeof nm) && eq(nm, set)) {
                VOICE_STOP(t);
                for (u32 e = 0; e < 7; e++) mu_extra_voices[(t * 7u + e) * 168u] = 0;
                for (u32 v = 0; v < 8; v++) mu_env_st[t * 8u + v] = 0;
            }
        }
    for (u32 s = 0; s < 128u; s++)
        if (folder_of(s, nm, sizeof nm) && eq(nm, set)) {
            n++;
            if (clear) CLEAR_SLOT(1, s);
        }
    return n;
}

void mf_k_yes(void) {
    if (!w_win) { w_closed(); return; }
    u32 clearing = w_clear;
    w_note = 0; w_clear = 0;
    if (!w_screen) {
        if (w_sel >= dir_n) return;
        if (w_grp[w_sel] && !clearing && !w_func) { enter(w_sel); return; }
        if (w_grp[w_sel]) { note("A FOLDER OF SETS"); return; }
        if (clearing) {
            u32 n = set_slots(full(w_sel), 1);
            char *p = put_u(w_buf, n);
            const char *m = n == 1 ? " SLOT CLEARED" : " SLOTS CLEARED";
            while (*m) *p++ = *m++;
            *p = 0;
            w_mark = loaded_set();
            note(w_buf);
            return;
        }
        if (w_func) {
            u32 n = set_slots(full(w_sel), 0);
            if (!n) { note("NOT LOADED"); return; }
            const char *m = "YES: CLEAR ";
            char *p = w_buf;
            while (*m) *p++ = *m++;
            p = put_u(p, n);
            m = n == 1 ? " SLOT  NO: KEEP" : " SLOTS  NO: KEEP";
            while (*m) *p++ = *m++;
            *p = 0;
            w_clear = 1;
            note(w_buf);
            return;
        }
        w_set = w_sel;
        /* 242: the set's DEFAULT preset, when it has one, comes with it (before the load: the Part
         * paste would put the old slot byte back) */
        if (read_preset(full(w_sel), "DEFAULT", fblob)) put_blob(w_t, fblob);
        if (load_set(w_t, full(w_sel))) { w_mark = (int)w_sel; w_draw(); }
        return;
    }
    if (w_func) {
        /* save: the stock name editor, on the preset's name or the next free PRESET n */
        if (w_sel) cpy(ed_name, pre_name[w_sel - 1], 17);
        else {
            for (u32 k = 1; k < 100; k++) {
                char *p = ed_name;
                const char *b = "PRESET ";
                while (*b) *p++ = *b++;
                p = put_u(p, k); *p = 0;
                u32 j = 0;
                while (j < pre_n && !eq(pre_name[j], ed_name)) j++;
                if (j == pre_n) break;
            }
        }
        NAMEED(16, "PRESET NAME", ed_name, 1, named);
        return;
    }
    if (!w_sel) { note("FUNC+YES SAVES A NEW ONE"); return; }
    if (!read_preset(w_setp, pre_name[w_sel - 1], fblob)) { popup2("CAN'T READ PRESET", pre_name[w_sel - 1]); return; }
    put_blob(w_t, fblob);
    static char cur[RLEN + 1];
    int l = !(folder_of(U8(SLOTB(w_t)), cur, sizeof cur) && eq(cur, w_setp)) && load_set(w_t, w_setp);
    w_mark = (int)w_sel;
    note(l ? "PRESET LOADED, SET LOADING" : "PRESET LOADED");
}

/* The name editor closes the window (class 6 gives way to it): saved or not, it opens again on the
 * set's presets. */
static int w_create(void) {
    w_win = WCREATE(128, 64, -1, 0, 6, w_closed);
    if (!w_win) return 0;
    LPUSH(mf_layer_rec);
    w_pushed = 1;
    return 1;
}

static void named(u32 confirmed) {
    static char nm[NLEN + 1];
    const char *err = 0;
    nm[0] = 0;
    if (confirmed) {
        /* the name as a file name: no characters FAT refuses, no trailing spaces */
        u32 n = 0;
        for (u32 i = 0; ed_name[i] && n < 16; i++) {
            char c = ed_name[i];
            if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') c = '_';
            nm[n++] = c;
        }
        while (n && nm[n - 1] == ' ') n--;
        nm[n] = 0;
        if (n) {
            get_blob(w_t, blob);
            if (!write_preset(w_setp, nm, blob)) err = "CAN'T WRITE THE PRESET";
        }
    }
    if (!w_win && !w_create()) return;
    if (w_set < dir_n) show_presets(w_set, nm[0] ? nm : 0);
    if (err) note(err);
    else if (nm[0]) note("PRESET SAVED");
}

/* Key 0x3c (E pushed) on the main view: on a MULTI track's PLAYBACK page the MULTI window, else stock. */
void mf_epush(u32 key, u32 state) {
    if (key == 0x3cu && is_multi() && PAGE() == 0) {
        if (state == 1u && !w_win) w_open();
        return;
    }
    STOCK_PUSH(key, state);
}

/* The key layer: UP / DOWN (stock's repeat), YES, NO, LEFT, RIGHT; the encoders scroll; their pushes
 * are swallowed; FUNC keeps stock's press and release, its sub-map (FUNC held) has YES only: save.
 * Records as CHORDS FACTORY's (code, 0, press, release, repeat, 0, 0, delay, rate). */
struct mf_key { u8 code, z; u32 press, release, repeat, a, b; u16 delay, rate; } __attribute__((packed));
struct mf_enc { u8 code, z; u32 h, a, b, c, d; } __attribute__((packed));
DATA struct mf_key mf_fkeys[] = {
    {0x31, 0, (u32)mf_k_fyes, 0, 0, 0, 0, 0, 0},
    {0xff, 0, 0, 0, 0, 0, 0, 0, 0},
};
DATA u32 mf_fmap[5] __attribute__((aligned(4))) = {0, (u32)mf_fkeys, 0, 0, 0};
#define KEY(c, f, r) {c, 0, (u32)(f), 0, (u32)(r), 0, 0, (r) ? 15 : 0, (r) ? 5 : 0}
DATA struct mf_key mf_keys[] = {
    KEY(0x33, mf_k_ud, mf_k_ud), KEY(0x20, mf_k_ud, mf_k_ud),
    {0x2d, 0, (u32)-1, (u32)-1, (u32)-1, (u32)mf_fmap, 0, 0, 0},   /* FUNC: stock's, its sub-map ours */
    KEY(0x31, mf_k_yes, 0), KEY(0x32, mf_k_no, 0), KEY(0x34, mf_k_left, 0), KEY(0x21, mf_k_right, 0),
    KEY(0x38, mf_k_none, 0), KEY(0x39, mf_k_none, 0), KEY(0x3a, mf_k_none, 0),
    KEY(0x3b, mf_k_none, 0), KEY(0x3c, mf_k_none, 0), KEY(0x3d, mf_k_none, 0),
    {0xff, 0, 0, 0, 0, 0, 0, 0, 0},
};
DATA struct mf_enc mf_encs[] = {
    {0, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {1, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {2, 0, (u32)mf_k_enc, 0, 0, 0, 0},
    {3, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {4, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {5, 0, (u32)mf_k_enc, 0, 0, 0, 0},
    {0xff, 0, 0, 0, 0, 0, 0},
};
DATA u32 mf_layer_rec[7] __attribute__((aligned(4))) = {0, (u32)mf_keys, (u32)mf_encs, 0, 0, (u32)-1, (u32)-1};

/* ---- loading ---- */
static u32 run0, ld_i, ld_t;
static char ld_dir[RLEN + 1];
static char ld_msg[24];
static struct { u8 type, pad; u32 slot, keep, markers, z, cb; } __attribute__((packed)) req;

static void post(void);

/* the engine's completion (stock's ASSIGN callback, then the next file) */
extern void mu_prep(unsigned t, int force);
void mf_loaded(u32 result) {
    LOADED_UI(result);
    /* 249: the track's note map again with this file in it. mu_prep keeps a map while the track's
     * slot and its first file's name are unchanged, so a map built before the run was all loaded
     * (a note played while it loaded) kept the files then present: notes on a few files, stretched */
    mu_prep(ld_t, 1);
    if (++ld_i < file_n) post();
    else if (w_win) note("SET LOADED");
    else MESSAGE("FOLDER LOADED", 0x60);
}

static void post(void) {
    u32 s = run0 + ld_i;
    SPRINTF((char *)SETTINGS(s), "%s%s/%s", pre, ld_dir, file_name[ld_i]);
    SPRINTF(ld_msg, "LOADING %d/%d", (int)(ld_i + 1), (int)file_n);
    if (w_win) note(ld_msg); else MESSAGE(ld_msg, 0x60);
    req.type = 0; req.pad = 0; req.slot = s; req.keep = 0; req.markers = 1; req.z = 0;
    req.cb = (u32)mf_loaded;
    Q_SEND(ENGINE_Q, &req);
}

/* a run of n slots from s0 that are free or the track's old folder's (old0..old1); 1 = fits */
static int fits(u32 s0, u32 n, u32 old0, u32 old1, int have) {
    if (s0 + n > 128u) return 0;
    for (u32 s = s0; s < s0 + n; s++)
        if (U32(FSTATE(s) + 8u) != 1u && !(have && s >= old0 && s <= old1)) return 0;
    return 1;
}

/* set's files into a run of FLEX slots for track t, posted one at a time; 1 started */
static int make_cycles(const char *set, const char *file);
static int load_set(u32 t, const char *set) {
    static char old[RLEN + 1], tmp[RLEN + 1];
    cpy(ld_dir, set, RLEN + 1);
    set_path(ld_dir, 0);
    int n = scan(K_AUDIO);
    if (n <= 0) {
        popup2(n == 0 ? "NO AUDIO FILES IN" : "CAN'T READ", leaf(ld_dir));
        return 0;
    }
    /* 247: a set of one short file is a single cycle: its band-limited octave copies are made in
     * <set>/CYCLES and loaded instead, a multisample over the whole keyboard */
    if (n == 1 && make_cycles(ld_dir, file_name[0])) {
        u32 l = len(ld_dir);
        cpy(ld_dir + l, "/CYCLES", RLEN + 1 - l);
        set_path(ld_dir, 0);
        n = scan(K_AUDIO);
        if (n <= 0) { popup2("CAN'T READ", "CYCLES"); return 0; }
    }
    file_n = (u32)n;
    /* the track's old folder: the run of slots around its sample with that folder's path */
    u32 cur = U8(SLOTB(t)), old0 = 0, old1 = 0;
    int have = cur < 128u && folder_of(cur, old, sizeof old);
    if (have) {
        old0 = old1 = cur;
        while (old0 > 0 && folder_of(old0 - 1, tmp, sizeof tmp) && eq(tmp, old)) old0--;
        while (old1 < 127 && folder_of(old1 + 1, tmp, sizeof tmp) && eq(tmp, old)) old1++;
    }
    u32 s0 = 200;
    if (have && fits(old0, file_n, old0, old1, have)) s0 = old0;
    else for (u32 s = 0; s + file_n <= 128u; s++) if (fits(s, file_n, old0, old1, have)) { s0 = s; break; }
    if (s0 == 200) {
        popup2("NOT ENOUGH FREE", "FLEX SLOTS");
        return 0;
    }
    /* stop: the transport, the track's voices, the old folder's slots past the new run */
    STOP_KEY(0x27, 1); STOP_KEY(0x27, 0);
    VOICE_STOP(t);
    for (u32 e = 0; e < 7; e++) mu_extra_voices[(t * 7u + e) * 168u] = 0;
    for (u32 v = 0; v < 8; v++) mu_env_st[t * 8u + v] = 0;
    if (have)
        for (u32 s = old0; s <= old1; s++)
            if (s < s0 || s >= s0 + file_n) CLEAR_SLOT(1, s);
    U8(SLOTB(t)) = (u8)s0;
    run0 = s0; ld_i = 0; ld_t = t;
    post();
    return 1;
}

/* ---- single cycle (OctaZach 245) ----
 * A MULTI track whose sample is short (SC_MAX frames or less) is a single cycle: one period of a
 * waveform. It loops (mu_config_tstr forces LOOP on) and every note is pitched from the cycle's own
 * frequency, 44100 / its length, over the whole keyboard: whole octaves through the voice's octave
 * shift (mu_increment_shift), the rest through the PTCH lock (5 a semitone). No note is needed in
 * its name; the CHROMATIC keys play C3 at key 12 (trig 1 = C2), MIDI notes their own pitch (C3 = 48).
 *   FLEX slot state 0x46c922c4 + 44 s: +16 the length in frames. */
#define SC_MAX 4096u
static u32 sc_len(u32 t) {
    u32 s = U8(SLOTB(t));
    if (s > 127u) return 0;
    u32 n = U32(FSTATE(s) + 16u);
    return n >= 8u && n <= SC_MAX ? n : 0;
}

/* 1: track t plays a single cycle (multi.s mu_config_tstr: LOOP on) */
/* the track's sample is one of a single cycle's octave copies (<set>/CYCLES/, 247) */
static int in_cycles(u32 t) {
    u32 sl = U8(SLOTB(t));
    if (sl > 127u) return 0;
    const volatile char *p = (const volatile char *)SETTINGS(sl);
    for (u32 i = 0; i < 200u && p[i]; i++)
        if (p[i] == '/' && p[i + 1] == 'C' && p[i + 2] == 'Y' && p[i + 3] == 'C' && p[i + 4] == 'L' && p[i + 5] == 'E'
            && p[i + 6] == 'S' && p[i + 7] == '/') return 1;
    return 0;
}
u32 mf_is_sc(u32 t) { return t < 8u && MACHINE(t) == 5u && (sc_len(t) != 0 || in_cycles(t)); }

/* log2(n) in Q16, n >= 1 */
static u32 log2q16(u32 n) {
    u32 e = 0;
    while (n >= 2u << e) e++;
    /* mantissa in Q15: n / 2^e, in [1, 2) */
    u32 m = e >= 15u ? n >> (e - 15u) : n << (15u - e);
    u32 r = e << 16;
    for (u32 b = 1u << 15; b; b >>= 1) {
        m = (m * m) >> 15;
        if (m >= 2u << 15) { m >>= 1; r += b; }
    }
    return r;
}

/* owner: a panel key 0..135 (12 = C3) or 0x80 + a MIDI note. 0: not a single cycle; else
 * 0x20000 | (octave shift & 0xff) << 8 | PTCH lock byte. */
u32 mf_sc(u32 t, u32 owner) {
    if (!mf_is_sc(t) || in_cycles(t)) return 0;    /* the octave copies play as a multisample */
    u32 len = sc_len(t);
    int n = owner < 136u ? 36 + (int)owner : (int)owner - 0x80;
    /* the cycle's pitch in fifths of a semitone, Q16: 5 * 69 + 60 * log2(44100 / 440 / len)
     * = 743.83 - 60 * log2(len); 60 * log2(44100 / 440) = 398.827 */
    int root = (int)(((345u + 398u) << 16) + 54198u) - (int)(60u * log2q16(len));   /* 0.827 * 65536 = 54198 */
    int off = 5 * n - ((root + 32768) >> 16);           /* fifths of a semitone from the cycle's pitch */
    int sh = off >= 0 ? (off + 30) / 60 : -((-off + 29) / 60);
    int r = off - 60 * sh;                              /* -30 .. 30 */
    if (sh > 7) sh = 7;
    if (sh < -7) sh = -7;
    return 0x20000u | ((u32)sh & 0xffu) << 8 | (u32)(64 + r);
}

/* ---- a single cycle's octave copies (OctaZach 247) ----
 * A set of one file of SC_MAX frames or less: make_cycles reads it (WAV, PCM 16 or 24 bit, mono or
 * stereo; its left channel), and writes <set>/CYCLES/CYC <note>.wav, mono 16 bit, for the notes from
 * C0 up an octave at a time: the cycle resampled to Lb = 44100 / f(N0) frames (N0 the nearest note to
 * its own pitch, so every copy is in tune within ~1.5 cents for Lb ~600), below N0 one cycle in Lb * 2^j,
 * above it 2^k cycles in Lb, each low-passed first (two box passes 1.5 source samples per output
 * sample wide) so its harmonics stay under Nyquist for notes up to 6 semitones above it. MULTI plays
 * them as a multisample: each note on the nearest copy, within 6 semitones. */
#define SC_FR_MAX 8192u
static u8 wav_raw[SC_MAX * 2u * 3u + 64u] __attribute__((aligned(4)));
static int sc_src[SC_MAX], sc_a[SC_MAX], sc_b[SC_MAX];
static short sc_out[SC_FR_MAX];
static u8 wav_hdr[44];
static char sc_path[PATH_N];

static u32 le32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }
static void put32le(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); p[2] = (u8)(v >> 16); p[3] = (u8)(v >> 24); }

/* the file's left channel into sc_src (16 bit << 2); its frames, 0 not a short PCM WAV */
static u32 read_cycle(const char *set, const char *file) {
    u8 h[12];
    set_path(set, 0);
    u32 l = len(path);
    cpy(path + l, "/", PATH_N - l);
    cpy(path + l + 1, file, PATH_N - l - 1);
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) < 0) return 0;
    u32 frames = 0, ch = 0, bits = 0, fmt = 0;
    if (F_READ(fobj, h, 12) != 1 || h[0] != 'R' || h[8] != 'W') goto out;
    for (u32 guard = 0; guard < 32; guard++) {
        if (F_READ(fobj, h, 8) != 1) goto out;
        u32 sz = le32(h + 4);
        if (h[0] == 'f' && h[1] == 'm' && h[2] == 't') {
            if (sz < 16 || sz > 64 || F_READ(fobj, wav_raw, sz + (sz & 1)) != 1) goto out;
            fmt = wav_raw[0] | wav_raw[1] << 8;
            ch = wav_raw[2] | wav_raw[3] << 8;
            bits = wav_raw[14] | wav_raw[15] << 8;
        } else if (h[0] == 'd' && h[1] == 'a' && h[2] == 't' && h[3] == 'a') {
            if (!ch || (bits != 16 && bits != 24) || (fmt != 1 && fmt != 0xfffe)) goto out;
            u32 bpf = ch * (bits / 8);
            frames = sz / bpf;
            if (frames < 8 || frames > SC_MAX || F_READ(fobj, wav_raw, frames * bpf) != 1) { frames = 0; goto out; }
            for (u32 i = 0; i < frames; i++) {
                const u8 *q = wav_raw + i * bpf;
                sc_src[i] = bits == 16 ? (int)(short)(q[0] | q[1] << 8) * 4 : (int)(((u32)q[0] << 8 | (u32)q[1] << 16 | (u32)q[2] << 24)) >> 14;
            }
            goto out;
        } else {
            /* skip the chunk */
            u32 left = sz + (sz & 1);
            while (left) {
                u32 k = left > sizeof wav_raw ? sizeof wav_raw : left;
                if (F_READ(fobj, wav_raw, k) != 1) goto out;
                left -= k;
            }
        }
    }
out:
    F_CLOSE(fobj);
    return frames;
}

/* x (len n, cyclic) through a box w wide, into y */
static void box_pass(const int *x, int *y, u32 n, u32 w) {
    if (w <= 1u) { for (u32 i = 0; i < n; i++) y[i] = x[i]; return; }
    int acc = 0;                                        /* w * 2^18 at most: w <= 4096 */
    u32 h = w / 2u;
    for (u32 k = 0; k < w; k++) acc += x[(k + n * 64u - h) % n];
    for (u32 i = 0; i < n; i++) {
        y[i] = acc / (int)w;
        acc += x[(i + w - h) % n];
        acc -= x[(i + n * 64u - h) % n];
    }
}

static const char *const nn[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

static int write_cycle(const char *set, int note, u32 frames) {
    char nm[24], *p = nm;
    const char *a = "CYC ";
    while (*a) *p++ = *a++;
    for (a = nn[note % 12]; *a; a++) *p++ = *a;
    int oct = note / 12 - 1;
    if (oct < 0) { *p++ = '-'; oct = -oct; }
    *p++ = (char)('0' + oct);
    for (a = ".wav"; *a; a++) *p++ = *a;
    *p = 0;
    set_path(set, 0);
    u32 l = len(path);
    cpy(path + l, "/CYCLES", PATH_N - l);
    cpy(sc_path, path, PATH_N);
    l = len(path);
    cpy(path + l, "/", PATH_N - l);
    cpy(path + l + 1, nm, PATH_N - l - 1);
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) {
        MKDIR(sc_path);
        if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) return 0;
    }
    static const u8 h0[44] = {'R','I','F','F',0,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,1,0,
                              0x44,0xac,0,0,0x88,0x58,1,0,2,0,16,0,'d','a','t','a',0,0,0,0};
    for (u32 i = 0; i < 44; i++) wav_hdr[i] = h0[i];
    put32le(wav_hdr + 4, 36u + frames * 2u);
    put32le(wav_hdr + 40, frames * 2u);
    int ok = F_WRITE(fobj, wav_hdr, 44) == 1;
    /* the samples, little-endian, through wav_raw (not the iob the file is using) */
    u8 *q = wav_raw;
    for (u32 i = 0; i < frames; i++) { q[2 * i] = (u8)sc_out[i]; q[2 * i + 1] = (u8)((u16)sc_out[i] >> 8); }
    if (ok) ok = F_WRITE(fobj, wav_raw, frames * 2u) == 1;
    F_CLOSE(fobj);
    return ok;
}

static int make_cycles(const char *set, const char *file) {
    u32 L = read_cycle(set, file);
    if (!L) return 0;
    /* its own pitch in Q16 semitones: 69 + 12 log2(44100 / 440 / L) = 148.7654 - 12 log2(L) */
    int root = (int)((148u << 16) + 50164u) - (int)(12u * log2q16(L));
    int n0 = (root + 32768) >> 16;
    /* Lb = 44100 / f(n0): f(n0) = 440 * 2^((n0 - 69) / 12) -> Lb = 100.2273 * 2^((69 - n0) / 12) */
    static const u32 st[12] = {65536, 69433, 73562, 77936, 82570, 87480, 92682, 98193, 104032, 110218, 116772, 123716};
    int d = 69 - n0, oct = 0;                           /* 2^(d/12) = 2^oct * 2^(r/12), r 0..11 */
    while (d < 0) { d += 12; oct--; }
    while (d >= 12) { d -= 12; oct++; }
    /* 100.2273 * 2^(d/12), Q8: 25658 * (2^(d/12) in Q16) >> 16 */
    u32 lbq = (25658u * st[d]) >> 16;
    if (oct >= 0) lbq <<= oct; else lbq >>= -oct;
    u32 Lb = (lbq + 128u) >> 8;
    if (Lb < 4u) return 0;
    int made = 0;
    for (int k = -6; k <= 7; k++) {
        int note = n0 + 12 * k;
        if (note < 12 || note > 120) continue;
        u32 cyc = k > 0 ? 1u << k : 1u, frames = k < 0 ? Lb << -k : Lb;
        if (frames > SC_FR_MAX) continue;
        if (k > 0 && Lb / cyc < 4u) break;                  /* fewer than 4 frames a cycle */
        /* the read step through the source, Q16: cyc * L / frames */
        u32 cl = cyc * L, step = (cl / frames) << 16 | ((cl % frames) << 16) / frames;
        u32 w = (step * 3u / 2u + 32768u) >> 16;            /* 1.5 source samples per output sample */
        box_pass(sc_src, sc_a, L, w);
        box_pass(sc_a, sc_b, L, w);
        u32 ip = 0, fr = 0;
        for (u32 i = 0; i < frames; i++) {
            int v0 = sc_b[ip], v1 = sc_b[ip + 1 < L ? ip + 1 : 0];
            int v = (v0 + (((v1 - v0) * (int)(fr >> 8)) >> 8)) >> 2;
            fr += step & 0xffffu;
            ip += (step >> 16) + (fr >> 16);
            fr &= 0xffffu;
            ip %= L;
            if (v > 32767) v = 32767;
            if (v < -32768) v = -32768;
            sc_out[i] = (short)v;
        }
        if (!write_cycle(set, note, frames)) return 0;
        made++;
    }
    return made > 0;
}
