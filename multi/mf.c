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
/* Z10: the Part's index from multi.s's once-a-frame copy (mu_pidx), as mflt.c's PART(): 0x100b14cf is in the
 * settings memory (CS1, uncached), and PART() runs in every note's arm (VEL CURVE, FIXED VEL, VOICES) */
extern unsigned char mu_pidx, mu_pcs1;
#define PIDX() ((mu_pcs1 ? mu_pidx : U8(0x100b14cfu)) & 3u)
#define PART() (U32(0x46c82456u) + 6322u * PIDX())
#define SLOTB(t) (PART() + 0x8f04bu + 5u * (t))
#define MACHINE(t) U8(PART() + 0x8eda2u + (t))
#define TRACK() (U8(0x100b14ccu) & 7u)
#define MIDIMODE() U32(0x80000012u)
#define PAGE() U32(0x460d1684u)
#define DESC 0x400d31aeu
#define PART_AT() (U32(0x46c82456u) + 0x8ed80u + 6322u * PIDX())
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
#define LCD_FLUSH ((void (*)(void))0x40013abcu)   /* the screen's layers composited and sent to the panel (the UI loop's, when SCRDIRTY) */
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

static const char lab_pref[6] = "PERF", lab_set[6] = "SET", lab_rtrg[6] = "RTRG", lab_rtim[6] = "RTIM", lab_none[6] = "";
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
static u8 en_keep[6] DATA, aen_keep[5] DATA, f_en_keep DATA;   /* the enable bytes as stock had them */
static void fl_defaults(void);
static void fl_ui(void);
static void fl_envlab(void);
static void envsw_carry(void);
void mf_ui(void) {
    fl_defaults();
    envsw_carry();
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
        f_en_keep = U8(DESC + 0x18fu);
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
        put_label(blank_k[j], m ? (j ? lab_none : lab_pref) : lab_keep[j]);   /* X1: C is PREF (pushed) */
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
    /* W10: F (RTIM, param 5: 0x18f's high nibble) blank too, knob and link icon: its link icon on E's
     * side read as E and F linked (Zach's screendump, 30 Nov) */
    if (m) U8(DESC + 0x18fu) = (u8)(U8(DESC + 0x18fu) & ~0x30u);
    else U8(DESC + 0x18fu) = (u8)((U8(DESC + 0x18fu) & ~0x30u) | (f_en_keep & 0x30u));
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
static void vg_bump(void);
static void part_edited(void) {
    vg_bump();           /* as stock's LEVEL edit marks its Part */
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
static const char fl_lab[12][6] = {"DEC", "SUS", "REL", "BASE", "WDTH", "ENV", "HP", "LP", "KEYT", "HPQ", "LPQ", "ENV"};
#define FL_N 0x192u
#define ENVSW_FY 9                 /* a widget's y is its cell's BOTTOM row and counts upward (screen row 63 - y):
                                    * the switch's frame is rows y + 9 .. y + 15 (where stock blits its own
                                    * switch), its word's lowest row y + 1 */
#define ENVSW_TY 1
/* 256: only the fields relabelled are saved (at each relabel) and put back: other code changes this
 * descriptor at run time, and a whole-descriptor restore from the first draw's copy crashed the unit
 * on FX2 -> FX1 (EXCEPTION VEC:04). Offset, length. */
static const u16 fl_seg[][2] = {
    {0x09, 13}, {0x16, 72},
    {0x9a + 4 * 6, 24},
    {0xca + 4 * 3, 4}, {0xca + 4 * 5, 28},
    {0xfa + 4 * 6, 24},
    {0x12a + 4 * 3, 4}, {0x12a + 4 * 5, 28},
    {0x18c, 6},
};
#define FL_NSEG (sizeof fl_seg / sizeof fl_seg[0])
static u8 fl_keep[FL_N] DATA, fl_shown DATA;
/* W6: the ENV switch, a slot's widget as stock calls one (x, y, -, value, flags, formatter, plane; flags
 * 2 = the compact cell, 4 = the cell is clear already; x, y the cell's lower left corner in the window's
 * plane, y counting UP): stock FILTER's own ENV switch is two-way, so this one is drawn here in its
 * style, 17 x 7, the block in the left, middle or right third. */

static void envsw_fmt(char *buf, int v) { SPRINTF(buf, v == 1 ? "BASE" : v == 2 ? "WDTH" : "BOTH"); }
static void envsw_widget(int x, int y, u32 a3, int v, u32 flags, void *fmt, void *plane) {
    (void)a3; (void)fmt;
    if (!(flags & 4u)) FILL(plane, x, y, x + 18, y + ((flags & 2u) ? 14 : 20), 0);
    if (v < 0 || v > 2) v = 0;
    int fy = y + ENVSW_FY;
    FILL(plane, x + 1, fy, x + 17, fy, 1); FILL(plane, x + 1, fy + 6, x + 17, fy + 6, 1);
    FILL(plane, x + 1, fy, x + 1, fy + 6, 1); FILL(plane, x + 17, fy, x + 17, fy + 6, 1);
    static const u8 span[3][2] = {{2, 5}, {7, 11}, {13, 16}};
    if (v > 0) FILL(plane, x + (v == 1 ? 6 : 12), fy + 1, x + (v == 1 ? 6 : 12), fy + 5, 1);
    if (v < 2) FILL(plane, x + (v == 0 ? 6 : 12), fy + 1, x + (v == 0 ? 6 : 12), fy + 5, 1);
    /* Zach, of the first mock (the chosen third shaded): "Invert the switch pixels, that's what was
     * confusing me". The chosen third is the clear one, the other two are shaded. */
    for (int yy = fy + 1; yy <= fy + 5; yy++)
        for (int xx = x + 2; xx <= x + 16; xx++) {
            if (xx >= x + span[v][0] - 1 && xx <= x + span[v][1] + 1) continue;     /* the chosen third and its edges */
            if ((xx + yy) & 1) FILL(plane, xx, yy, xx, yy, 1);
        }
    if (!(flags & 2u))
        TEXT(FONT, plane, x + 9, y + ENVSW_TY, 1, 0, (const char *)0x400b451du, v == 1 ? "BASE" : v == 2 ? "WDTH" : "BOTH");
}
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
    /* W9 (Zach, 30 Nov: ENV to F, HPQ / LPQ to D / E, the slopes and KEYT on the top row): SETUP A HP and
     * B LP are stock's own slope switches where they stand (slots 6, 7); C KEYT takes stock DIST's knob
     * (slot 11), formatter plain */
    for (k = 0; k < 4; k++) put32(FILT_P + (0x9au + 0x30u * k) + 4u * 8u, get32(FILT_P + (0x9au + 0x30u * k) + 4u * 11u));
    put32(FILT_P + 0xcau + 4u * 8u, 0);
    const char *nm = "MULTIFILTER";
    for (k = 0; k < 13; k++) U8(FILT_P + 9u + k) = (u8)(k < 11 ? nm[k] : 0);
    for (k = 0; k < 12; k++) for (u32 i = 0; i < 6; i++) U8(FILT_P + 0x16u + 6u * k + i) = (u8)fl_lab[k][i];
    /* D BASE plain (stock D is DPTH, bipolar), F ENV bipolar (stock F is DEC) */
    put32(FILT_P + 0xcau + 4u * 3u, 0); put32(FILT_P + 0x12au + 4u * 3u, 0x40032814u);
    put32(FILT_P + 0xcau + 4u * 5u, 0x4003c7a0u); put32(FILT_P + 0x12au + 4u * 5u, 0x400328e4u);
    for (k = 9; k < 11; k++) {                      /* D HPQ, E LPQ: plain 0..127 knobs */
        put32(FILT_P + 0x9au + 4u * k, 128u); put32(FILT_P + 0xcau + 4u * k, 0);
        put32(FILT_P + 0xfau + 4u * k, 0); put32(FILT_P + 0x12au + 4u * k, 0x40032814u);
    }
    /* W6: the ENV switch (BOTH / BASE / WDTH: what the main page's ENV amount moves), three values
     * stepped by stock's own switch handling (handler 0, as HP and LP), drawn by envsw_widget; W9: on F */
    put32(FILT_P + 0x9au + 4u * 11u, 3u); put32(FILT_P + 0xcau + 4u * 11u, (u32)envsw_fmt);
    put32(FILT_P + 0xfau + 4u * 11u, (u32)envsw_widget);
    put32(FILT_P + 0x12au + 4u * 11u, 0);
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
        static const u8 m1[6] = {0, 127, 0, 0, 127, 64}, s1[6] = {0, 0, 64, 0, 0, 0};
        for (i = 0; i < 6; i++) {
            U8(PG1_FX1(t) + i) = m1[i]; U8(LN(t, 18u + i)) = m1[i];
            U8(SET_FX1(t) + i) = s1[i]; U8(LN(t, 50u + i)) = s1[i];
        }
        atk_set(t, 0);
        part_edited();
    }
    if (is_multi() && f == 4u)                 /* HP / LP slope: 0 or 1 (stock Q's BOTH was 3) */
        for (i = 0; i < 2; i++) if (U8(SET_FX1(t) + i) > 1u) { U8(SET_FX1(t) + i) = 0; U8(LN(t, 50u + i)) = 0; }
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
static u8 q_on[8][2] DATA, q_turned[2] DATA;
/* V2: a click of F steps what ENV moves: both edges (ENV), BASE's alone (ENVB), the top one alone (ENVW).
 * It lives in the Part's FLEX TSTR byte (mflt.c mflt_fill): 0 both, 2 BASE, 3 WDTH. F's label says
 * which, written into FILTER's descriptor at each draw (fl_ui's saved segment covers the labels). */
#define ENVM_AT(t) (PART() + 0x8ed80u + 0x1dau + 30u * (t) + 6u + 4u)
/* W6: the choice is SETUP's slot A (the switch): 0 BOTH, 1 BASE, 2 WDTH. envsw_carry, at each draw of a
 * MULTIFILTER track: V2's choice in the TSTR byte moves to slot A and the byte is cleared; a slot A
 * still holding an old VEL over 2 reads BOTH (the engine's reading too) and is set to it. */
static u32 envm_get(u32 t) { u32 v = U8(LN(t, 55u)) & 127u; return v == 1u ? 1u : v == 2u ? 2u : 0u; }
static void envsw_carry(void) {
    if (!mflt_track()) return;
    u32 t = TRACK(), o = U8(ENVM_AT(t)), a = U8(SET_FX1(t) + 5u) & 127u, n = a;
    if (a > 2u) n = 0;
    if (o == 2u || o == 3u) n = o - 1u;
    if (n == a && o != 2u && o != 3u) return;
    U8(SET_FX1(t) + 5u) = (u8)n; U8(LN(t, 55u)) = (u8)n;
    if (o == 2u || o == 3u) U8(ENVM_AT(t)) = 0;
    part_edited();
}
/* U6: only on MULTIFILTER's page itself. With FX1's SETUP window open over it (0x460d175c, the open
 * window's record, 0 with none) D and E are SETUP's HP and LP slope switches: with E clicked to LPQ a
 * turn of E in SETUP edited LPQ unseen and the switch never got it (Zach, 28 Nov 2026: "the lp24 knob
 * gets stuck there"). */
static int q_page(void) { return mflt_page() && !U32(0x460d175cu); }
#define ENC_HELD(e) (U32(0x46c7d8eeu + (0x38u + (e)) * 24u) != 0)
#define KNOB_ANIM_K(k) U32(0x46c7d244u + 20u * (k) + 4u)
/* from stock's key handler's entry (0x40031734, mu_qkey): never takes the key */
void mf_q_key(u32 code, u32 down) {
    if (code < 0x3bu || code > 0x3cu) return;     /* W6: D and E; F's click no longer steps ENV (SETUP A does) */
    u32 e = code - 0x3bu;
    if (down) { q_turned[e] = 0; return; }
    if (!q_page() || q_turned[e]) return;
    q_on[TRACK()][e] ^= 1u;
    MAIN_DRAW(-1);
}
/* from stock's encoder dispatch (0x40031944, mu_qturn): 1 = taken (D / E showing a Q) */
extern u8 mt_on;
#define MF_LOAD 0
static u8 cpu_sel DATA;                 /* S1: the F cell's reading, stepped by a turn of F (mf_q_turn) */
u32 mf_q_turn(u32 enc, int delta) {
    if (enc == 5u && atk_page()) {              /* S1: F on MULTI's AMP page steps the load reading */
        if (!MF_LOAD) return 1;                 /* W10: F inert, the readout off */
        int k = (int)cpu_sel + (delta > 0 ? 1 : -1);
        cpu_sel = (u8)(k < 0 ? 6 : k > 6 ? 0 : k);
        mt_on = cpu_sel != 0u;
        MAIN_DRAW(-1);
        return 1;
    }
    if (enc != 3u && enc != 4u) return 0;
    u32 e = enc - 3u;
    if (ENC_HELD(enc)) q_turned[e] = 1;
    if (!q_page() || !q_on[TRACK()][e]) return 0;
    u32 t = TRACK();
    int v = KNOB_STEP(enc, delta, (int)(U8(LN(t, 53u + e)) & 127u));
    u8 b = (u8)(v < 0 ? 0 : v > 127 ? 127 : v);
    U8(SET_FX1(t) + 3u + e) = b; U8(LN(t, 53u + e)) = b;
    part_edited();
    KNOB_ANIM_K(enc) = 20;
    MAIN_DRAW(-1);
    return 1;
}
/* D and E's cells on MULTIFILTER's page: a Q shown over the stock knob, and the click arrow */
extern unsigned mflt_chunk, mflt_gseen[8], mflt_elshow, mflt_avshow, mt_show[8];
static void q_cells(u32 page) {
    if (page != 3u || !mflt_track()) return;
    u32 t = TRACK(), boxed = U32(0x460d16f0u) == 1u;

    int ky = boxed ? 32 : 8;
    for (u32 e = 0; e < 2; e++) {
        int x = 60 + 20 * (int)e;
        if (q_on[t][e]) {
            FILL(PLANE, x, ky, x + 18, ky + (boxed ? 13 : 26), 0);
            WIDGET(x, ky, 3u + e, (int)(U8(LN(t, 53u + e)) & 127u), boxed ? 6u : 0u, 0u, PLANE);
            TEXT(FONT, PLANE, x + 9, ky + (boxed ? 9 : 20), 1, 0, (const char *)0x400b451du, e ? "LPQ" : "HPQ");
        }
        /* the click arrow under the knob; not while the knob's value shows there (Zach, 30 Nov: "The
         * "click" identifier should go away when adjusting a value": the value is drawn on its rows) */
        if (!boxed && !KNOB_ANIM_K(3u + e)) {
            FILL(PLANE, x + 8, 10, x + 10, 10, 1);
            FILL(PLANE, x + 9, 9, x + 9, 9, 1);
        }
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
        u32 boxed = U32(0x460d16f0u) == 1u;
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
        if (MF_LOAD && !fl) {          /* W10: off (Zach, 30 Nov: "get rid of the cpu test numbers in amp F") */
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
    u32 i, n, boxed = U32(0x460d16f0u) == 1u;   /* a trig mode's box (CHROMATIC ...): the knobs' compact rows */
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
    (void)n;
    /* X3: stock leaves a slot's label out when its knob is off: C's PREF drawn here, as ATK's */
    TEXT(FONT, PLANE, 109, boxed ? 57 : 56, 1, 0, (const char *)0x400b451du, "PERF");
    if (boxed) return;             /* no room for the arrows */
    FILL(PLANE, 108, 63 - 20, 110, 63 - 20, 1);       /* X1: C's (PREF), as E's */
    FILL(PLANE, 109, 63 - 21, 109, 63 - 21, 1);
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
        if (kind == K_DIRS && (eq(nm, "PRESETS") || eq(nm, "CYCLES") || eq(nm, "PERF"))) continue;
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
        if (*(u32 *)(rec + 4)) { if (!eq(nm, "PRESETS") && !eq(nm, "CYCLES") && !eq(nm, "PERF")) r |= 2; }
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
static char ftext[1000];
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
    vg_bump();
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

/* Z2: a preset carries the set's layer settings: a MULTIWAV section after the sound, MULTIWAV.TXT's text */
static u32 mw_preset_text(u32 t, const char *set, char *o);
static void mw_preset_got(const char *x, u32 n);
static u8 w_t;
/* preset k of set's, into b; 0 failed */
static int read_preset(const char *set, const char *name, u8 *b) {
    static u8 dummy[BLOB];
    u32 n = to_text(dummy, ftext), l;
    set_path(set, 1);
    l = len(path); cpy(path + l, "/", PATH_N - l);
    l = len(path); cpy(path + l, name, PATH_N - l);
    l = len(path); cpy(path + l, ".TXT", PATH_N - l);
    mw_preset_got(0, 0);
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) < 0) return 0;
    int ok = F_READ(fobj, ftext, n) == 1;
    u32 m = n;
    if (ok) while (m + 1 < sizeof ftext && F_READ(fobj, ftext + m, 1) == 1) m++;
    F_CLOSE(fobj);
    if (ok) mw_preset_got(ftext + n, m - n);
    return ok && from_text(ftext, n, b);
}

static int write_preset(const char *set, const char *name, const u8 *b) {
    u32 n = to_text(b, ftext), l;
    n += mw_preset_text(w_t, set, ftext + n);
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
static u8 w_screen;          /* the track; 0 the sets, 1 a set's presets, 2 MULTI (PERF and the preferences),
                                   * 3 PERF's files (X4), 5 the LAYERS table */
static u8 w_bar;                  /* X4: the MULTI window's top bar: 0 the rows, 1 FILE, 2 VOICES, 3 LAYERS (Z1) */
static u8 mw_from_sets DATA;      /* Z1: the MULTI window opened from the sets' MULTI PREFERENCES row: NO goes back there */
static u8 mw_ok DATA;             /* Z1: the track plays a set (its preferences can be edited) */
static u8 mw_mwrow DATA;          /* Y1: the sets' first row is MULTI PREFERENCES */
static void perf_show(u32 sel);
static void perf_files(const char *select);
static void perf_yes(void);
static int perf_write(const char *name);
static void perf_draw(u32 s);
static void mw_tdraw(u32 s);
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
    mw_from_sets = 0;
    if (w_pushed) { w_pushed = 0; LPOP(mf_layer_rec); }
}

static void mw_flush(void);
static void w_close(void) {
    mw_flush();                       /* Z1: the preferences edited, MULTIWAV.TXT written as the window closes */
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

/* X4: MULTI PERF (knob C pushed on PLAYBACK; X1-X3's PREF): how the keyboard plays the track. Its values
 * live in the Part in the track's STATIC PLAYBACK bytes (+0x2a + 30 t), which a MULTI track never plays,
 * each counted from stock's default there so an untouched track reads 0 / 0 / LIN / 8:
 *   STRT (+1, default 0)   VEL CURVE 0 LIN, 1 SOFT, 2 HARD, 3 FIXED
 *   LEN  (+2, default 0)   AMP VEL 0..127: how far velocity sets a note's level
 *   RATE (+3, default 127) VOICES 1..8: 127 - (8 - voices)
 *   RTRG (+4, default 0)   FILT VEL 0..127: how far velocity sets MULTIFILTER's ENV amount
 * (X1-X3 kept AMP VEL in LFO page 1's C, SPD3: wrong.) Saved with the Part; FILE keeps setups in
 * AUDIO/MULTI/PERF. */
#define ST_AT(t, k) (PART() + 0x8ed80u + 0x2au + 30u * (t) + (k))
enum { PF_AMP, PF_FILT, PF_CURVE, PF_VOICES, PF_KEYT, PF_N };   /* X8: KEYT, MULTIFILTER's SETUP C */
static u32 pf_get(u32 t, u32 i) {
    u32 b;
    switch (i) {
    case PF_AMP: return U8(ST_AT(t, 2u)) & 127u;
    case PF_FILT: return U8(ST_AT(t, 4u)) & 127u;
    case PF_CURVE: return U8(ST_AT(t, 1u)) & 3u;
    case PF_KEYT: return U8(SET_FX1(t) + 2u) & 127u;
    default: b = U8(ST_AT(t, 3u)); return 8u - ((127u - b) & 7u);
    }
}
static void pf_put(u32 t, u32 i, u32 v) {
    switch (i) {
    case PF_AMP: U8(ST_AT(t, 2u)) = (u8)v; break;
    case PF_FILT: U8(ST_AT(t, 4u)) = (u8)v; break;
    case PF_CURVE: U8(ST_AT(t, 1u)) = (u8)(v & 3u); break;
    case PF_KEYT: U8(SET_FX1(t) + 2u) = (u8)v; U8(LN(t, 52u)) = (u8)v; break;
    default: U8(ST_AT(t, 3u)) = (u8)(127u - (8u - v)); break;
    }
}
static void pf_set(u32 t, u32 i, int v) {
    static const u8 lo[PF_N] = {0, 0, 0, 1, 0}, hi[PF_N] = {127, 127, 3, 8, 127};
    if (v < lo[i]) v = lo[i];
    if (v > hi[i]) v = hi[i];
    pf_put(t, i, (u32)v);
    part_edited();
}
/* Z1: FIXED VEL, the velocity every note of the track plays (a layer soloed), OFF its own: in the track's STATIC
 * RTIM byte (+5, stock's default 79, so an untouched track reads OFF). 0 OFF, 1..127. Not in PERF's FILE setups. */
static u32 fv_get(u32 t) { return MACHINE(t) != 5u ? 0u : (U8(ST_AT(t, 5u)) + 128u - 79u) & 127u; }
static void fv_set(u32 t, int v) {
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    U8(ST_AT(t, 5u)) = (u8)((u32)(v + 79) & 127u);
    part_edited();
}
/* ZR: DEC TRACK, how far a note's pitch sets its DEC fade (mf_dec_step): 0 none, 127 twice as fast an octave up
 * from middle C and half as fast an octave down. In the track's STATIC PTCH byte (+0, stock's default 64, so an
 * untouched track reads 0). Not in PERF's FILE setups. The window's last row (after INPUT: no row moves). */
static u32 dk_get(u32 t) { return t > 7u || MACHINE(t) != 5u ? 0u : (U8(ST_AT(t, 0u)) + 128u - 64u) & 127u; }
static void dk_set(u32 t, int v) {
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    U8(ST_AT(t, 0u)) = (u8)((u32)(v + 64) & 127u);
    part_edited();
}
u32 mf_voices(u32 t) { return t < 8u && MACHINE(t) == 5u ? pf_get(t, PF_VOICES) : 8u; }
/* Z1: the MULTI window's rows: PERF's, FIXED VEL, then the set's preferences (MULTIWAV.TXT), INPUT last */
enum { R_AMP, R_FILT, R_CURVE, R_FIXED, R_KEYT, R_LAYERS, R_BOUNDS, R_MODE, R_SPLITS, R_TRIG, R_INPUT, R_DKEY, R_KLVL, R_N };
#define R_MW R_LAYERS
static u32 rows_n(void) { return w_screen == 2 ? R_N : w_screen ? pre_n + 1 : dir_n; }
static const char *row_name(u32 r) {
    if (w_screen) return r ? pre_name[r - 1] : w_screen == 3 ? "NEW SETUP" : "NO PRESET";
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
    if (w_screen == 2) { perf_draw(s); return; }
    if (w_screen == 5) { mw_tdraw(s); return; }
    /* the title band, white on black: MULTI SETS or the set's name; the track (and n/N on the sets) */
    p = right; *p++ = 'T'; p = put_u(p, w_t + 1u);
    if (!w_screen) { *p++ = ' '; *p++ = ' '; p = put_u(p, w_sel + 1u); *p++ = '/'; p = put_u(p, dir_n); }
    *p = 0;
    int rw = wid(right);
    put(s, 127 - rw, 1, right);

    put(s, 1, 1, fit(w_screen == 3 ? "PERF FILES" : w_screen ? leaf(w_setp) : w_rel[0] ? leaf(w_rel) : "MULTI SETS", 127 - rw - 5));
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
        const char *r = w_screen == 3 ? "NO:BACK" : w_screen ? "LEFT:SETS" : "RIGHT:PRESETS";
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
    w_sel = w_mark >= 0 ? (u32)w_mark : mw_mwrow && dir_n > 1u ? 1u : 0u;   /* Y1: the first set, not MULTIWAV/ */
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
    /* Y1: MULTIWAV PREFERENCES/, the loaded set's layers, the first row. Y6: in a folder of sets named MULTIWAVS
     * (or MULTIWAV) and every folder under it, pinned at the top, not at the top of MULTI SETS (Zach) */
    mw_mwrow = 0;
    /* any folder named MULTIWAVS or MULTIWAV in the path (Y6: and every folder of sets under it) */
    int mwf = 0;
    for (const char *q = w_rel; *q; ) {
        const char *e = q;
        while (*e && *e != '/') e++;
        u32 n = (u32)(e - q);
        if ((n == 8u || (n == 9u && upc(q[8]) == 'S')) && upc(q[0]) == 'M' && upc(q[1]) == 'U' && upc(q[2]) == 'L'
            && upc(q[3]) == 'T' && upc(q[4]) == 'I' && upc(q[5]) == 'W' && upc(q[6]) == 'A' && upc(q[7]) == 'V') mwf = 1;
        q = *e ? e + 1 : e;
    }
    if (mwf && dir_n < NMAX) {
        for (u32 i = dir_n; i > 0; i--) { cpy(dir_name[i], dir_name[i - 1], NLEN + 1); w_grp[i] = w_grp[i - 1]; }
        cpy(dir_name[0], "MULTI PREFERENCES", NLEN + 1);   /* Y5: was MULTIWAV (Zach) */ w_grp[0] = 1;
        dir_n++; n++; mw_mwrow = 1;
    }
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

/* ---- the MULTIWAV screen (Y1): the loaded set's velocity layers ----
 * MULTI SETS' first row at the top level, MULTIWAV/, opens it for the track's loaded set. Rows: LAYERS 1..4,
 * BOUNDS (SLICES: the files' own .ot slices; EQUAL: each file cut in LAYERS equal parts here), VELOCITY
 * SPLITS (LEFT / RIGHT pick one, a knob turns it), TRIG LAYER (what the panel's keys and the trigs play).
 * Kept in <set>/MULTIWAV.TXT ("LAYERS 4" / "BOUNDS SLICES" / "VELOCITY SPLITS 32 64 96" / "TRIG LAYER 4",
 * as pack_multiwav.py writes it), read when the set loads or a MULTI track's set changes (mf_ui), written
 * when the screen is left after a change. 0 in a field = auto: the slices' count, even splits, the top. */
#define MW_MAX 8u          /* layers a note, at most (Y7: 6; Y8: 8) */
enum { MW_SLICES, MW_EQUAL, MW_NB };
struct mw_cfg { u8 layers, bounds, trig, split[7], mode; signed char lvl[8]; u8 ord[8]; u8 mute; u8 klvl; };   /* AA: klvl, KEY LEVEL, half dB an octave above C3 */   /* ZX: mute, a bit a layer (bit 0 layer 1) */   /* Z6: ord, each layer's slice + 1 (0: its own) */   /* Y8: 8 layers, 7 splits; Y10: each layer's level, dB */   /* Y5: mode 0 VELOCITY, 1 CYCLE (round robins) */
static struct mw_cfg mw_c[8] DATA;
static char mw_seen[8][RLEN + 1] DATA;    /* the set whose MULTIWAV.TXT track t holds; "" none */
static u8 mw_dirty DATA, mw_pick DATA;
static u32 mw_shown_notes DATA;    /* Y9: the note count INPUT last drew */
static u8 mw_col DATA, mw_edit DATA = 0xff, mw_tw DATA, mw_trow DATA;   /* Z5: mw_trow the table's row (the cursor's cell: mw_col, mw_trow) */   /* Z2: mw_tw the table's columns (the build's layers) */   /* Y10: LAYERS' column (a layer) and the row a knob turned last */
static u32 mw_rr[8] DATA;          /* Y5: CYCLE's next round robin, per track */
static u32 mw_slices(u32 slot);
static u32 mw_track_slot(u32 t);
static u32 mw_L(u32 t) {                   /* the track's layers */
    u32 n = mw_c[t].bounds == MW_EQUAL ? 4u : mw_slices(mw_track_slot(t));
    if (n > MW_MAX) n = MW_MAX;
    if (mw_c[t].layers && mw_c[t].layers < n) n = mw_c[t].layers;
    return n;
}
static u32 mw_split(u32 t, u32 i, u32 L) { /* the velocity layer i + 1 starts at */
    return mw_c[t].split[i] ? mw_c[t].split[i] : (128u * (i + 1u) + L / 2u) / L;
}
static u32 mw_trig(u32 t, u32 L) { return mw_c[t].trig && mw_c[t].trig <= L ? mw_c[t].trig : L; }
/* ZX: a muted layer's notes play the nearest layer that is not muted, the softer one first (the table's layer
 * numbers: LEVEL turned left on one mutes it, an X). With every layer muted the layer plays itself. */
static u32 mw_unmuted(u32 t, u32 layer, u32 L) {
    u32 m = mw_c[t].mute;
    if (!(m >> layer & 1u)) return layer;
    for (u32 d = 1; d < 8u; d++) {
        if (layer >= d && !(m >> (layer - d) & 1u)) return layer - d;
        if (layer + d < L && !(m >> (layer + d) & 1u)) return layer + d;
    }
    return layer;
}

static void mw_file(const char *set) {
    set_path(set, 0);
    u32 l = len(path); cpy(path + l, "/MULTIWAV.TXT", PATH_N - l);
}
#define KL_MAX 24u                               /* AA: KEY LEVEL's most, 12 dB an octave */
static u32 mw_num(const char *t, u32 *i) {     /* the next decimal number on the line, 0 none */
    u32 v = 0;
    while (t[*i] == ' ') (*i)++;
    while (t[*i] >= '0' && t[*i] <= '9') { v = v * 10u + (u32)(t[*i] - '0'); (*i)++; }
    return v;
}
static int mw_starts(const char *t, u32 i, const char *k) { while (*k) if (upc(t[i++]) != *k++) return 0; return 1; }
/* the settings in MULTIWAV.TXT's text (a preset's MULTIWAV section too) */
static void mw_parse(const char *x, u32 n, struct mw_cfg *c) {
    for (u32 i = 0; i < n; ) {
        u32 j = i;
        if (mw_starts(x, i, "LAYERS")) { j = i + 6; u32 v = mw_num(x, &j); if (v >= 1u && v <= MW_MAX) c->layers = (u8)v; }
        else if (mw_starts(x, i, "BOUNDS")) { if (mw_starts(x, i + 7, "EQUAL")) c->bounds = MW_EQUAL; }
        else if (mw_starts(x, i, "MODE")) { if (mw_starts(x, i + 5, "CYCLE")) c->mode = 1; }
        else if (mw_starts(x, i, "LEVELS")) {          /* Y10: each layer's level, dB, -12..12 */
            j = i + 6;
            for (u32 k = 0; k < 8u; k++) {
                while (x[j] == ' ') j++;
                int neg = 0;
                if (x[j] == '-') { neg = 1; j++; } else if (x[j] == '+') j++;
                if (x[j] < '0' || x[j] > '9') break;
                int v = (int)mw_num(x, &j);
                if (neg) v = -v;
                if (v < -12) v = -12;
                if (v > 12) v = 12;
                c->lvl[k] = (signed char)v;
            }
        }
        else if (mw_starts(x, i, "ORDER")) {           /* Z6: the slice each layer plays, 1-based */
            j = i + 5;
            for (u32 k = 0; k < 8u; k++) { u32 v = mw_num(x, &j); if (!v) break; if (v <= 64u) c->ord[k] = (u8)v; }
        }
        else if (mw_starts(x, i, "MUTED")) {           /* ZX: the muted layers' numbers */
            j = i + 5;
            for (u32 k = 0; k < 8u; k++) { u32 v = mw_num(x, &j); if (!v) break; if (v <= MW_MAX) c->mute |= (u8)(1u << (v - 1u)); }
        }
        else if (mw_starts(x, i, "KEY LEVEL")) {       /* AA: dB an octave above C3, in halves: "KEY LEVEL 1.5" */
            j = i + 9;
            u32 v = mw_num(x, &j) * 2u;
            if (x[j] == '.' && x[j + 1] >= '5') v++;
            if (v <= KL_MAX) c->klvl = (u8)v;
        }
        else if (mw_starts(x, i, "TRIG LAYER")) { j = i + 10; u32 v = mw_num(x, &j); if (v >= 1u && v <= MW_MAX) c->trig = (u8)v; }
        else if (mw_starts(x, i, "VELOCITY SPLITS")) {
            j = i + 15;
            u32 prev = 1;
            for (u32 k = 0; k < 7u; k++) {
                u32 v = mw_num(x, &j);
                if (!v) break;
                if (v <= prev || v > 127u) { for (u32 z = 0; z < 7u; z++) c->split[z] = 0; break; }
                c->split[k] = (u8)v; prev = v;
            }
        }
        while (i < n && x[i] != '\n') i++;
        i++;
    }
}
static void mw_read(u32 t, const char *set) {
    struct mw_cfg c = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
    mw_file(set);
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) >= 0) {
        u32 n = 0;
        while (n + 1 < sizeof ftext && F_READ(fobj, ftext + n, 1) == 1) n++;
        F_CLOSE(fobj);
        ftext[n] = 0;
        mw_parse(ftext, n, &c);
    }
    mw_c[t] = c;
    cpy(mw_seen[t], set, RLEN + 1);
    vg_bump();
}
/* track t's settings as MULTIWAV.TXT's text, into o: its length */
static u32 mw_text_L(u32 t, char *o, u32 L) {
    u32 n = 0;
    const char *m;
    for (m = "LAYERS "; *m; m++) o[n++] = *m;
    n = (u32)(put_u(o + n, L) - o); o[n++] = '\n';
    for (m = mw_c[t].bounds == MW_EQUAL ? "BOUNDS EQUAL\n" : "BOUNDS SLICES\n"; *m; m++) o[n++] = *m;
    for (m = mw_c[t].mode ? "MODE CYCLE\n" : "MODE VELOCITY\n"; *m; m++) o[n++] = *m;
    for (m = "VELOCITY SPLITS"; *m; m++) o[n++] = *m;
    for (u32 i = 0; i + 1u < L; i++) { o[n++] = ' '; n = (u32)(put_u(o + n, mw_split(t, i, L)) - o); }
    o[n++] = '\n';
    for (m = "TRIG LAYER "; *m; m++) o[n++] = *m;
    n = (u32)(put_u(o + n, mw_trig(t, L)) - o); o[n++] = '\n';
    for (m = "LEVELS"; *m; m++) o[n++] = *m;
    for (u32 i = 0; i < L; i++) {
        int v = mw_c[t].lvl[i];
        o[n++] = ' ';
        if (v < 0) { o[n++] = '-'; v = -v; }
        n = (u32)(put_u(o + n, (u32)v) - o);
    }
    o[n++] = '\n';
    u32 moved = 0;
    for (u32 i = 0; i < L; i++) if (mw_c[t].ord[i] && mw_c[t].ord[i] != i + 1u) moved = 1;
    if (moved) {                                  /* Z6: layers played from other slices of the same files */
        for (m = "ORDER"; *m; m++) o[n++] = *m;
        for (u32 i = 0; i < L; i++) { o[n++] = ' '; n = (u32)(put_u(o + n, mw_c[t].ord[i] ? mw_c[t].ord[i] : i + 1u) - o); }
        o[n++] = '\n';
    }
    if (mw_c[t].klvl) {                            /* AA: a line only when KEY LEVEL is on */
        for (m = "KEY LEVEL "; *m; m++) o[n++] = *m;
        n = (u32)(put_u(o + n, mw_c[t].klvl / 2u) - o);
        if (mw_c[t].klvl & 1u) { o[n++] = '.'; o[n++] = '5'; }
        o[n++] = '\n';
    }
    if (mw_c[t].mute & ((1u << L) - 1u)) {         /* ZX: a line only when a layer is muted */
        for (m = "MUTED"; *m; m++) o[n++] = *m;
        for (u32 i = 0; i < L; i++) if (mw_c[t].mute >> i & 1u) { o[n++] = ' '; n = (u32)(put_u(o + n, i + 1u) - o); }
        o[n++] = '\n';
    }
    return n;
}
static u32 mw_text(u32 t, char *o) { return mw_text_L(t, o, mw_L(t)); }
static int mw_write(u32 t) {
    if (!mw_seen[t][0]) return 0;
    u32 n = mw_text(t, ftext);
    mw_file(mw_seen[t]);
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) return 0;
    int ok = F_WRITE(fobj, ftext, n) == 1;
    F_CLOSE(fobj);
    return ok;
}
/* Z2: presets. Saved on a layered set (the track holds its MULTIWAV.TXT, two or more layers), a preset ends
 * with a MULTIWAV line and the settings as MULTIWAV.TXT has them; loading it writes them to MULTIWAV.TXT. */
static void mw_cut_all(u32 t);
static struct mw_cfg pre_mw DATA;
static u8 pre_mw_ok DATA;
static u32 mw_preset_text(u32 t, const char *set, char *o) {
    if (t > 7u || !mw_seen[t][0] || !eq(mw_seen[t], set) || mw_L(t) < 2u) return 0;
    const char *m = "MULTIWAV\n";
    u32 n = 0;
    while (*m) o[n++] = *m++;
    return n + mw_text(t, o + n);
}
static void mw_preset_got(const char *x, u32 n) {
    struct mw_cfg c = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
    pre_mw_ok = 0;
    if (!x || n < 9u || !mw_starts(x, 0, "MULTIWAV\n")) return;
    mw_parse(x + 9, n - 9u, &c);
    pre_mw = c;
    pre_mw_ok = 1;
}
/* after a preset's read and its set's: its layer settings, when it has them, become the set's MULTIWAV.TXT */
static void mw_preset_apply(u32 t, const char *set) {
    if (!pre_mw_ok || t > 7u) return;
    pre_mw_ok = 0;
    if (!eq(mw_seen[t], set)) mw_read(t, set);
    mw_c[t] = pre_mw;
    mw_cut_all(t);
    mw_write(t);
}
/* slot s's slices for track t's BOUNDS: EQUAL cuts it in L parts; SLICES puts its .ot's back */
static u8 sl_ok[128];
static void mw_cut_slot(u32 t, u32 s) {
    if (s > 127u) return;
    sl_ok[s] = 0;                                  /* Z10: its slice count is rewritten here */
    u32 rec = SETTINGS(s);
    if (mw_c[t].bounds == MW_EQUAL) {
        u32 f = U32(FSTATE(s) + 16u), L = mw_c[t].layers ? mw_c[t].layers : 4u;
        if (f < L * 64u) return;
        for (u32 i = 0; i < L; i++) {
            U32(rec + 312u + 12u * i) = f / L * i;
            U32(rec + 316u + 12u * i) = i + 1u == L ? f : f / L * (i + 1u);
            U32(rec + 320u + 12u * i) = 0xffffffffu;
        }
        U32(rec + 1092u) = L;
        return;
    }
    /* SLICES: the .ot beside the file: <set>/<name>.ot */
    const volatile char *p = (const volatile char *)rec;
    u32 i = 0, b = 0;
    while (p[i] && i < 250u) { if (p[i] == '/') b = i + 1u; i++; }
    set_path(mw_seen[t], 0);
    u32 l = len(path);
    if (l + 2u + (i - b) >= PATH_N) return;
    path[l++] = '/';
    u32 dot = l;
    for (u32 k = b; k < i; k++) { if (p[k] == '.') dot = l; path[l++] = p[k]; }
    if (dot == len(SET_PATH)) dot = l;
    cpy(path + dot, ".ot", PATH_N - dot);
    static u8 ot[832];
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) < 0) { U32(rec + 1092u) = 0; return; }
    int ok = F_READ(fobj, ot, 832) == 1;
    F_CLOSE(fobj);
    if (!ok || ot[0] != 'F' || ot[8] != 'D') { U32(rec + 1092u) = 0; return; }
    for (u32 k = 0; k < 768u; k++) U8(rec + 312u + k) = ot[58u + k];
    U32(rec + 1092u) = (u32)ot[826] << 24 | (u32)ot[827] << 16 | (u32)ot[828] << 8 | ot[829];
}
/* every slot of track t's loaded set (the run around its sample) */
static void mw_cut_all(u32 t) {
    static char a[RLEN + 1], b[RLEN + 1];
    u32 cur = U8(SLOTB(t));
    if (cur > 127u || !folder_of(cur, a, sizeof a)) return;
    u32 lo = cur, hi = cur;
    while (lo > 0 && folder_of(lo - 1u, b, sizeof b) && eq(a, b)) lo--;
    while (hi < 127u && folder_of(hi + 1u, b, sizeof b) && eq(a, b)) hi++;
    for (u32 s = lo; s <= hi; s++) mw_cut_slot(t, s);
}
/* track t's set changed: its MULTIWAV.TXT (mf_ui, the screen, a set's load) */
static void mw_sync(u32 t) {
    static char cur[RLEN + 1];
    if (MACHINE(t) != 5u || U8(SLOTB(t)) > 127u || !folder_of(U8(SLOTB(t)), cur, sizeof cur)) { mw_seen[t][0] = 0; return; }
    if (eq(cur, mw_seen[t])) return;
    mw_read(t, cur);
    if (mw_c[t].bounds == MW_EQUAL) mw_cut_all(t);
}
/* Y3: STORE's hooks after a project's load (a whole load, a bank's): the card is readable, every track's
 * MULTIWAV.TXT read again. Y1 read it from the main view's draw (mf_ui): at power-up that came before the card
 * was mounted, and the open jumped through the file layer's unset pointer -- EXCEPTION VEC:04 ADDR 0 at every
 * start with a MULTI set in the Part (Zach's unit, 1 Dec 2026). */
static void mw_reload(void) { for (u32 t = 0; t < 8u; t++) { mw_seen[t][0] = 0; mw_sync(t); } vg_bump(); }
static void ic_clear(void);
void mw_st_loadall_post(void) { ic_clear(); mw_reload(); }
void mw_st_loadmask_post(void) { ic_clear(); mw_reload(); }

/* X4, Z1: the MULTI window. The top bar as CHORDS' page's: T<n> MULTI, then FILE, VOICES and LAYERS, each
 * centred between dotted dividers; UP from the first row puts the cursor on it (inverted). Below, PERF's rows,
 * FIXED VEL, and the set's preferences (Y1-Y9's MULTI PREFERENCES), seven at a time; INPUT last. */
static void perf_draw(u32 s) {
    static const char *const rn[R_N] = {"AMP VEL", "FILT VEL", "VEL CURVE", "FIXED VEL", "KEYTRACK", "LAYERS", "BOUNDS",
                                        "MODE", "VELOCITY SPLITS", "TRIG LAYER", "INPUT", "DEC TRACK", "KEY LEVEL"};
    static const char *const cv[4] = {"LIN", "SOFT", "HARD", "FIXED"};
    extern u8 mw_in_t, mw_in_vel, mw_in_layer;
    extern u32 mw_notes;
    char nm[12], vo[12], *p;
    p = nm; *p++ = 'T'; p = put_u(p, w_t + 1u); { const char *m = " MULTI"; while (*m) *p++ = *m++; } *p = 0;
    p = vo; { const char *m = "VOICES: "; while (*m) *p++ = *m++; } p = put_u(p, pf_get(w_t, PF_VOICES)); *p = 0;
    const char *it[4] = {nm, "FILE", vo, "LAYERS"};     /* Z1: VOICES, then LAYERS (the table) */
    int w[4], x0 = wid(nm) + 4, mx = x0, sum = 0;
    for (u32 m = 0; m < 4; m++) w[m] = wid(it[m]);
    for (u32 m = 1; m < 4; m++) sum += w[m];
    int pad = (127 - x0 - sum) / 3;                    /* each column its text and an equal share of the rest */
    put(s, 1, 1, nm);
    for (u32 m = 1; m < 4; m++) {
        for (int y = 0; y < 7; y += 2) box(s, mx, y, mx, y, 1);
        int cw = m == 3 ? 127 - mx : w[m] + pad, tx = mx + 1 + (cw - 1 - w[m]) / 2;
        put(s, tx, 1, it[m]);
        if (w_bar == m) box(s, tx - 2, 0, tx + w[m] + 1, 6, -1);
        mx += cw;
    }
    box(s, 0, 7, 127, 7, 1);
    u32 t = w_t, L = mw_L(t), nsp = mw_ok && L > 1u && !mw_c[t].mode ? L - 1u : 0u;
    for (u32 r = 0; r < ROWS && w_top + r < R_N; r++) {
        u32 k = w_top + r;
        int y = TOP + PITCH * (int)r;
        char v[20], *q = v;
        const char *lb = rn[k];
        v[0] = 0;
        if (k == R_CURVE) cpy(v, cv[pf_get(t, PF_CURVE)], sizeof v);
        else if (k == R_FIXED) { u32 f = fv_get(t); if (f) *put_u(v, f) = 0; else cpy(v, "OFF", sizeof v); }
        else if (k == R_DKEY) *put_u(v, dk_get(t)) = 0;
        else if (k == R_KLVL) {                  /* AA: OFF, or the dB an octave the keys above C3 lose */
            u32 kl = mw_c[t].klvl;
            if (!mw_ok) cpy(v, "-", sizeof v);
            else if (!kl) cpy(v, "OFF", sizeof v);
            else {
                q = put_u(v, kl / 2u);
                if (kl & 1u) { *q++ = '.'; *q++ = '5'; }
                for (const char *m = " DB/OCT"; *m; m++) *q++ = *m;
                *q = 0;
            }
        }
        else if (k < R_MW) *put_u(v, pf_get(t, k == R_KEYT ? PF_KEYT : k)) = 0;
        else if (k == R_INPUT) {                 /* Y9: the last note's velocity (after VEL CURVE) and its layer */
            if (mw_in_t != t || !mw_notes) *q++ = '-';
            else {
                const char *m = mw_in_vel ? "VEL " : "TRIG";
                while (*m) *q++ = *m++;
                if (mw_in_vel) q = put_u(q, mw_in_vel);
                *q++ = ' '; *q++ = ' '; *q++ = 'L'; q = put_u(q, mw_in_layer + 1u);
            }
            *q = 0;
            mw_shown_notes = mw_notes;
        }
        else if (!mw_ok) cpy(v, "-", sizeof v);
        else if (k == R_LAYERS) *put_u(v, L) = 0;
        else if (k == R_BOUNDS) cpy(v, mw_c[t].bounds == MW_EQUAL ? "EQUAL" : "SLICES", sizeof v);
        else if (k == R_MODE) cpy(v, mw_c[t].mode ? "CYCLE" : "VELOCITY", sizeof v);
        else if (k == R_TRIG) { if (mw_c[t].mode) cpy(v, "-", sizeof v); else *put_u(v, mw_trig(t, L)) = 0; }
        else if (nsp > 5u) {                     /* Y8: six or seven splits, one at a time: SPLIT 3/7  64 */
            static char sb[16];
            const char *m = "SPLIT ";
            q = sb;
            while (*m) *q++ = *m++;
            q = put_u(q, mw_pick + 1u); *q++ = '/'; q = put_u(q, nsp); *q = 0;
            lb = sb;
            *put_u(v, mw_split(t, mw_pick, L)) = 0;
        } else {                                 /* the splits side by side; LEFT / RIGHT pick one */
            if (nsp > 3u) lb = "SPLITS";         /* Y7: five splits leave no room for the long name */
            if (!nsp) cpy(v, "-", sizeof v);
            for (u32 i = 0; i < nsp; i++) {
                char d[6];
                *put_u(d, mw_split(t, i, L)) = 0;
                int x = 120 - 16 * (int)nsp + 16 * (int)i + 15 - wid(d);
                put(s, x, y, d);
                if (!w_bar && w_sel == k && nsp > 1u && i == mw_pick) box(s, x - 2, y - 1, x + wid(d) + 1, y + 5, -1);
            }
        }
        put(s, 6, y, lb);
        if (v[0]) put(s, 119 - wid(v), y, v);
        if (!w_bar && w_sel == k) { put(s, 1, y, ">"); box(s, 0, y - 1, 121, y + 5, -1); }
    }
    {   /* the scroll bar */
        int h = PITCH * ROWS, a = TOP - 1 + h * (int)w_top / R_N, b = a + h * ROWS / R_N - 1;
        box(s, 124, TOP - 1, 124, TOP - 2 + h, 1);
        box(s, 123, a, 125, b, 1);
    }
    const char *f = w_note ? w_note : w_bar == 1 ? "YES:FILES" : w_bar == 3 || (!w_bar && w_sel == R_SPLITS && mw_ok) ? "YES:LAYERS"
                  : mw_from_sets ? "NO:BACK" : "NO:CLOSE";
    put(s, 1, 58, f);
    if (!w_note) put(s, 127 - wid("LEVEL:VALUE"), 58, "LEVEL:VALUE");
    box(s, 0, 57, 127, 63, -1);
    SCRDIRTY = 1;
}
/* the sets' MULTI PREFERENCES row: the MULTI window at its LAYERS row; NO comes back to the sets */
static void mw_show(void) {
    perf_show(R_LAYERS);
    if (!w_win || w_screen != 2) return;
    mw_from_sets = 1;
    if (!mw_ok) note("LOAD A SET FIRST");
    else if (mw_L(w_t) < 2u && mw_c[w_t].bounds != MW_EQUAL) note("NO SLICES: BOUNDS EQUAL");
    else w_draw();
}
static void mw_turn(u32 k, int delta) {
    u32 t = w_t, L = mw_L(t);
    if (!mw_ok) { note("LOAD A SET FIRST"); return; }
    int st = delta > 0 ? 1 : -1;
    struct mw_cfg *c = &mw_c[t];
    if (k == 0u) {
        u32 mx = c->bounds == MW_EQUAL ? 4u : mw_slices(mw_track_slot(t));
        if (mx > MW_MAX) mx = MW_MAX;
        int v = (int)L + st;
        if (v < 1 || v > (int)mx) return;
        c->layers = (u8)v; for (u32 z = 0; z < 7u; z++) c->split[z] = 0;
        if (c->trig > (u32)v) c->trig = 0;
        if (c->bounds == MW_EQUAL) mw_cut_all(t);
    } else if (k == 1u) {
        c->bounds = c->bounds == MW_EQUAL ? MW_SLICES : MW_EQUAL;
        for (u32 z = 0; z < 7u; z++) c->split[z] = 0;
        mw_cut_all(t);
        if (c->bounds == MW_SLICES && c->layers > mw_slices(mw_track_slot(t))) c->layers = 0;
    } else if (k == 2u) {
        c->mode = c->mode ? 0u : 1u;
    } else if (k == 3u) {
        if (L < 2u || c->mode) return;
        u32 n = L - 1u, sp[7];
        for (u32 i = 0; i < n; i++) sp[i] = mw_split(t, i, L);
        int v = (int)sp[mw_pick] + delta;
        int lo = mw_pick ? (int)sp[mw_pick - 1u] + 1 : 2, hi = mw_pick + 1u < n ? (int)sp[mw_pick + 1u] - 1 : 127;
        if (v < lo) v = lo;
        if (v > hi) v = hi;
        sp[mw_pick] = (u32)v;
        for (u32 i = 0; i < n; i++) c->split[i] = (u8)sp[i];
    } else if (k == 4u) {
        if (c->mode) return;
        int v = (int)mw_trig(t, L) + st;
        if (v < 1 || v > (int)L) return;
        c->trig = (u8)v;
    } else return;
    mw_dirty = 1; vg_bump();
    w_draw();
}
/* Y10: LAYERS, the table: a column per layer (VEL, the velocity it starts at; LVL, its level in dB), knob A turns
 * VEL, B LVL -- a row a knob, so more rows can come. LEFT / RIGHT pick the layer, NO goes back.
 * ZX: eight columns always. A layer the set does not use is an X with empty cells; on the layer numbers LEVEL
 * turned left mutes the cursor's layer (an X, its cells kept) and right brings it back. */
#define MW_TROWS 3
#define MW_AUD 3u          /* Z7: the cursor on the layer numbers: notes audition the cursor's layer */
static void ms_code(u32 c, char *o);
static void ms_turn(u32 c, int delta);
extern u8 mw_src[8], ms_lay[8];
extern u32 ms_n, ms_own;
extern u8 ms_got;
/* ZY: the table's layers are not the loaded set's own (a layer from another set, a layer added, fewer layers
 * than its files hold): what YES builds. Before the sets are read (ms_got 0) the set's layers are its slot's slices. */
static int ms_changed(void) {
    u32 t = w_t;
    u32 own = ms_got ? (ms_n ? ms_lay[ms_own] : mw_tw) : mw_c[t].bounds == MW_EQUAL ? mw_tw : mw_slices(mw_track_slot(t));
    if (!own) own = mw_tw;
    if (mw_tw != own) return 1;
    for (u32 c = 0; c < mw_tw; c++) if ((mw_src[c] >> 4) != ms_own) return 1;
    return 0;
}
static void mw_tdraw(u32 s) {
    static const char *const rn[MW_TROWS] = {"VEL", "LVL", "SET"};
    u32 t = w_t, L = mw_tw ? mw_tw : mw_L(t);
    if (!L) L = 1;
    if (mw_col >= L) mw_col = (u8)(L - 1u);
    extern u8 mw_in_t, mw_in_vel, mw_in_layer;
    extern u32 mw_notes;
    int lit = mw_in_t == t && mw_notes ? (int)mw_in_layer : -1;   /* Z5: the layer the last note played */
    put(s, 1, 1, "LAYERS");
    if (lit >= 0) {                              /* Z5: the incoming note: IN 97 (TRIG: none) */
        char iv[12], *q = iv;
        *q++ = 'I'; *q++ = 'N'; *q++ = ' ';
        if (mw_in_vel) q = put_u(q, mw_in_vel); else { const char *m = "TRIG"; while (*m) *q++ = *m++; }
        *q = 0;
        put(s, 127 - wid(iv), 1, iv);
        int w = wid("LAYERS") + 6, e = 127 - wid(iv) - 6;   /* a velocity bar between them */
        if (mw_in_vel && e > w) box(s, w, 2, w + (e - w) * (int)mw_in_vel / 127, 4, 1);
    } else {
        const char *r = fit(leaf(mw_seen[t]), 127 - wid("LAYERS") - 8);
        put(s, 127 - wid(r), 1, r);
    }
    mw_shown_notes = mw_notes;
    box(s, 0, 0, 127, 6, -1);
    int cw = (128 - 14) / 8, x0 = 128 - cw * 8;
    put(s, 1, 9, "L");
    for (u32 k = 0; k < MW_TROWS; k++) put(s, 1, 20 + 10 * (int)k, rn[k]);
    box(s, 0, 16, 127, 16, 1);
    for (u32 c = 0; c < 8u; c++) {
        int a = x0 + cw * (int)c + 1, b = a + cw - 2, on = c == mw_col;
        for (int y = 9; y < 52; y += 2) box(s, a - 1, y, a - 1, y, 1);
        char v[8];
        if (c >= L) {                            /* ZX: a layer the set does not use */
            put(s, a + (b - a + 1 - wid("X")) / 2, 9, "X");
            for (u32 k = 0; k < MW_TROWS; k++) put(s, a + (b - a + 1 - wid("-")) / 2, 20 + 10 * (int)k, "-");
            continue;
        }
        if (mw_c[t].mute >> c & 1u) cpy(v, "X", sizeof v);
        else *put_u(v, c + 1u) = 0;
        put(s, a + (b - a + 1 - wid(v)) / 2, 9, v);
        if ((int)c == lit || (on && mw_trow == MW_AUD)) {   /* the layer heard; Z7: the audition cursor */
            int x = a + (b - a + 1 - wid(v)) / 2;
            box(s, x - 2, 8, x + wid(v) + 1, 14, -1);
            if (on && mw_trow == MW_AUD && (int)c == lit) box(s, x - 3, 7, x + wid(v) + 2, 15, -1);
        }
        for (u32 k = 0; k < MW_TROWS; k++) {
            int y = 20 + 10 * (int)k;
            if (k == 0) {
                if (mw_c[t].mode) cpy(v, "-", sizeof v);
                else *put_u(v, c ? mw_split(t, c - 1u, L) : 1u) = 0;
            } else if (k == 2) ms_code(c, v);
            else {
                int d = mw_c[t].lvl[c];
                char *q = v;
                if (d > 0) *q++ = '+';
                if (d < 0) { *q++ = '-'; d = -d; }
                *put_u(q, (u32)d) = 0;
            }
            int w = wid(v), x = a + (b - a + 1 - w) / 2;
            put(s, x, y, v);
            if (on && mw_trow == k) box(s, x - 2, y - 1, x + w + 1, y + 5, -1);
        }
        if (on) box(s, a, 8, b, 50, -1);
    }
    int changed = ms_changed();                   /* Z6: the loaded set's own layers play at once */
    if (w_note) put(s, 1, 58, w_note);
    else if (mw_trow == MW_AUD) {                 /* Z7 */
        char f[24], *q = f;
        const char *m = "LAYER ";
        while (*m) *q++ = *m++;
        q = put_u(q, mw_col + 1u);
        if (mw_c[t].mute >> mw_col & 1u) for (m = " MUTED"; *m; m++) *q++ = *m;
        *q = 0;
        put(s, 1, 58, f);
        put(s, 127 - wid("LEVEL:MUTE"), 58, "LEVEL:MUTE");
    }
    else if (changed) put(s, 1, 58, "SETS CHANGED: YES BUILDS");   /* Z5: SET takes effect in the mix */
    else { put(s, 1, 58, "NO:BACK"); put(s, 127 - wid("LEVEL:EDIT"), 58, "LEVEL:EDIT"); }   /* ZY: YES builds a changed table only */
    box(s, 0, 57, 127, 63, -1);
    SCRDIRTY = 1;
}
static void mw_tturn(u32 knob, int delta) {
    u32 t = w_t, L = mw_tw ? mw_tw : mw_L(t), c = mw_col;
    struct mw_cfg *cf = &mw_c[t];
    if (knob == MW_AUD) {                        /* ZX: on the layer numbers: left mutes the layer, right brings it back */
        u32 m = delta < 0 ? cf->mute | 1u << c : cf->mute & ~(1u << c);
        if (c >= L || m == cf->mute) return;
        if ((m & ((1u << L) - 1u)) == (1u << L) - 1u) { w_note = "ONE LAYER MUST PLAY"; w_draw(); return; }
        cf->mute = (u8)m;
        mw_dirty = 1; vg_bump();
        w_draw();
        return;
    }
    if (knob == 0u) {
        if (!c || cf->mode || L < 2u) return;
        u32 n = L - 1u, sp[7];
        for (u32 i = 0; i < n; i++) sp[i] = mw_split(t, i, L);
        u32 i = c - 1u;
        int v = (int)sp[i] + delta, lo = i ? (int)sp[i - 1u] + 1 : 2, hi = i + 1u < n ? (int)sp[i + 1u] - 1 : 127;
        if (v < lo) v = lo;
        if (v > hi) v = hi;
        sp[i] = (u32)v;
        for (u32 z = 0; z < n; z++) cf->split[z] = (u8)sp[z];
    } else if (knob == 1u) {
        int v = cf->lvl[c] + (delta > 0 ? 1 : -1);
        if (v < -12 || v > 12) return;
        cf->lvl[c] = (signed char)v;
    } else if (knob == 2u) { mw_edit = 2; ms_turn(c, delta); return; }
    else return;
    mw_edit = (u8)knob;
    mw_dirty = 1; vg_bump();
    w_draw();
}


/* ---- Z2: the LAYERS table's SET row and BUILD. The sets beside the loaded one (the same folder) whose files
 * cover the same notes, lettered A, B, C ... by name (the loaded one among them); each layer of the table takes
 * its slice from one of them: A3, the first set's third layer. YES builds <set> MIX beside them: a file a note,
 * the chosen slices end to end, its .ot, the table's MULTIWAV.TXT, and loads it. */
#define MS_MAX 8
static char ms_name[MS_MAX][NLEN + 1];   /* the sets, by name */
static char ms_pre[MS_MAX][NLEN + 1];    /* their files' name before the note ("MATTRH ") */
static char ms_ext[MS_MAX][6];           /* their files' extension (".wav") */
u8 ms_lay[MS_MAX];                       /* their layers (the first file's .ot slices) */
u32 ms_n DATA, ms_own DATA;
u8 ms_got DATA;                          /* ZY: the sets beside the loaded one are read (ms_gather), for ms_for's set on track ms_for_t */
static u8 ms_for_t DATA;
static char ms_for[RLEN + 1];
u8 mw_src[8] DATA;                /* the table's layer c: set << 4 | its layer */
static char ms_par[RLEN + 1];            /* the sets' folder under AUDIO/MULTI */
static char ms_note[NMAX][6];            /* the loaded set's notes, as its files name them */
static u32 ms_nn DATA;
static u8 fobj2[24] __attribute__((aligned(4)));
static u8 iob2[0x1000] __attribute__((aligned(4)));
static u8 cpbuf[0x1000] __attribute__((aligned(4)));
#define F_SEEK ((int (*)(void *, u32))0x4001660cu)

static int ncmp(const char *a, const char *b) {   /* by name, case aside */
    while (*a && upc(*a) == upc(*b)) { a++; b++; }
    return upc(*a) - upc(*b);
}
static int note_midi(const char *n) {    /* "D#3" -> 51 (C3 = 48 as MULTI names them), -1 not a note */
    static const u8 pc[7] = {9, 11, 0, 2, 4, 5, 7};
    int c = upc(n[0]);
    if (c < 'A' || c > 'G') return -1;
    int m = pc[c - 'A'], i = 1, neg = 0, o = 0;
    if (n[i] == '#') { m++; i++; }
    if (n[i] == '-') { neg = 1; i++; }
    if (n[i] < '0' || n[i] > '9') return -1;
    while (n[i] >= '0' && n[i] <= '9') o = o * 10 + (n[i++] - '0');
    if (n[i]) return -1;
    if (neg) o = -o;
    return 12 * (o + 1) + m;
}
/* the folder rel under AUDIO/MULTI into path */
static void rel_path(const char *rel) { if (rel[0]) set_path(rel, 0); else set_path(0, 0); }
/* set rel's audio files: one name prefix, a note each. mask the notes; notes (the loaded set's) their names. 0 not so */
static int ms_scan(const char *rel, u32 *mask, char *pre, char *ext, int notes) {
    rel_path(rel);
    borrow();
    int n = DIRSCAN(path, scan_tab, scan_ext, 0, 0), files = 0;
    for (u32 z = 0; z < 4u; z++) mask[z] = 0;
    for (int i = 0; i < n && i < SCAN_MAX; i++) {
        u8 *rec = scan_tab + i * 12;
        const char *nm = *(const char **)rec;
        if (!nm || !nm[0] || nm[0] == '.' || *(u32 *)(rec + 4) || !is_audio(nm)) continue;
        u32 l = len(nm), dot = l, sp = 0;
        while (dot && nm[dot - 1] != '.') dot--;
        if (!dot) { restore(); return 0; }
        dot--;
        for (u32 k = 0; k < dot; k++) if (nm[k] == ' ') sp = k + 1;
        if (!sp || dot - sp > 4u || l - dot > 5u || sp > NLEN) { restore(); return 0; }
        char nt[6], px[NLEN + 1];
        for (u32 k = 0; k < dot - sp; k++) nt[k] = nm[sp + k];
        nt[dot - sp] = 0;
        for (u32 k = 0; k < sp; k++) px[k] = nm[k];
        px[sp] = 0;
        int m = note_midi(nt);
        if (m < 0 || m > 127) { restore(); return 0; }
        if (!files) { cpy(pre, px, NLEN + 1); cpy(ext, nm + dot, 6); }
        else if (!eq(pre, px)) { restore(); return 0; }
        mask[m >> 5] |= 1u << (m & 31);
        if (notes && ms_nn < NMAX) cpy(ms_note[ms_nn++], nt, 6);
        files++;
    }
    restore();
    return files > 0;
}
/* path = <set>/<prefix><note><.ext or .ot> */
static void ms_file(u32 si, const char *note, const char *ext) {
    char r[RLEN + NLEN + 2];
    cpy(r, ms_par, sizeof r);
    u32 l = len(r);
    if (l) r[l++] = '/';
    cpy(r + l, ms_name[si], sizeof r - l);
    set_path(r, 0);
    l = len(path);
    cpy(path + l, "/", PATH_N - l); l++;
    cpy(path + l, ms_pre[si], PATH_N - l); l = len(path);
    cpy(path + l, note, PATH_N - l); l = len(path);
    cpy(path + l, ext, PATH_N - l);
}
static u32 be32(const u8 *b) { return (u32)b[0] << 24 | (u32)b[1] << 16 | (u32)b[2] << 8 | b[3]; }
/* set si's .ot for note: its 832 bytes into ot; 0 none */
static u8 ms_ot[832];
static int ms_read_ot(u32 si, const char *note) {
    ms_file(si, note, ".ot");
    if (F_OPEN(fobj2, path, "r", iob2, sizeof iob2) < 0) return 0;
    int ok = F_READ(fobj2, ms_ot, 832) == 1;
    F_CLOSE(fobj2);
    return ok && ms_ot[0] == 'F' && ms_ot[8] == 'D';
}
/* the table opens: the sets beside track t's, and each layer's source its own */
static void ms_gather(u32 t) {
    static u32 own[4], m[4];
    static char pre[NLEN + 1], ext[6];
    const char *set = mw_seen[t];
    u32 l = len(set), b = l;
    while (b && set[b - 1] != '/') b--;
    cpy(ms_par, set, RLEN + 1);
    ms_par[b ? b - 1 : 0] = 0;
    ms_n = 0; ms_own = 0; ms_nn = 0;
    ms_got = 1; ms_for_t = (u8)t; cpy(ms_for, set, RLEN + 1);
    if (!ms_scan(set, own, pre, ext, 1)) return;
    static char cand[16][NLEN + 1];          /* the folder's sets, by name (not the window's list: it stays) */
    u32 n = 0;
    rel_path(ms_par);
    borrow();
    int dn = DIRSCAN(path, scan_tab, scan_ext, 0, 0);
    for (int i = 0; i < dn && i < SCAN_MAX && n < 16u; i++) {
        u8 *rec = scan_tab + i * 12;
        const char *nm = *(const char **)rec;
        if (!nm || !nm[0] || nm[0] == '.' || !*(u32 *)(rec + 4) || len(nm) > NLEN) continue;
        if (eq(nm, "PRESETS") || eq(nm, "CYCLES") || eq(nm, "PERF")) continue;
        u32 j = n;
        while (j && ncmp(cand[j - 1], nm) > 0) { cpy(cand[j], cand[j - 1], NLEN + 1); j--; }
        cpy(cand[j], nm, NLEN + 1);
        n++;
    }
    restore();
    for (u32 i = 0; i < n && ms_n < MS_MAX; i++) {
        char r[RLEN + NLEN + 2];
        cpy(r, ms_par, sizeof r);
        u32 k = len(r);
        if (k) r[k++] = '/';
        cpy(r + k, cand[i], sizeof r - k);
        if (!ms_scan(r, m, pre, ext, 0)) continue;
        if (m[0] != own[0] || m[1] != own[1] || m[2] != own[2] || m[3] != own[3]) continue;
        cpy(ms_name[ms_n], cand[i], NLEN + 1);
        cpy(ms_pre[ms_n], pre, NLEN + 1);
        cpy(ms_ext[ms_n], ext, 6);
        ms_lay[ms_n] = ms_read_ot(ms_n, ms_note[0]) ? (u8)be32(ms_ot + 826) : 1u;
        if (!ms_lay[ms_n]) ms_lay[ms_n] = 1;
        if (ms_lay[ms_n] > 64u) ms_lay[ms_n] = 64;
        if (eq(cand[i], set + b)) ms_own = ms_n;
        ms_n++;
    }
    for (u32 c = 0; c < 8u; c++) {
        u32 k = mw_c[t].ord[c] ? mw_c[t].ord[c] - 1u : c;           /* Z6: the layer's ORDER */
        if (k >= ms_lay[ms_own]) k = ms_lay[ms_own] - 1u;
        mw_src[c] = (u8)(ms_own << 4 | k);
    }
    u32 tw = ms_n ? ms_lay[ms_own] : mw_L(t);     /* the set's own layers (its slots may still be loading) */
    if (mw_c[t].layers && mw_c[t].layers < tw) tw = mw_c[t].layers;
    if (tw > MW_MAX) tw = MW_MAX;
    mw_tw = (u8)(tw ? tw : 1u);
}
/* ZY: the table opens without reading the other sets (a folder of sixteen is a second of the card): each layer
 * the loaded set's own, by its ORDER. The sets are read (ms_gather) when the cursor comes to the SET row, RIGHT
 * adds a layer or YES asks for a build, and kept while the track holds that set. */
static void ms_open(u32 t) {
    if (ms_got && ms_for_t == t && eq(ms_for, mw_seen[t]) && ms_n) {
        for (u32 c = 0; c < 8u; c++) {
            u32 k = mw_c[t].ord[c] ? mw_c[t].ord[c] - 1u : c;
            if (k >= ms_lay[ms_own]) k = ms_lay[ms_own] - 1u;
            mw_src[c] = (u8)(ms_own << 4 | k);
        }
        u32 tw = ms_lay[ms_own];
        if (mw_c[t].layers && mw_c[t].layers < tw) tw = mw_c[t].layers;
        if (tw > MW_MAX) tw = MW_MAX;
        mw_tw = (u8)(tw ? tw : 1u);
        return;
    }
    ms_got = 0; ms_n = 0; ms_own = 0; ms_nn = 0;
    u32 tw = mw_L(t), n = mw_c[t].bounds == MW_EQUAL ? 4u : mw_slices(mw_track_slot(t));
    if (!tw) tw = 1;
    for (u32 c = 0; c < 8u; c++) {
        u32 k = mw_c[t].ord[c] ? mw_c[t].ord[c] - 1u : c;
        if (n && k >= n) k = n - 1u;
        mw_src[c] = (u8)(k & 15u);
    }
    mw_tw = (u8)tw;
}
static void ms_need(u32 t) { if (!ms_got) ms_gather(t); }
static void ms_code(u32 c, char *o) {          /* "A3"; the layer alone before the sets are read */
    u32 v = mw_src[c];
    if (ms_n) *o++ = (char)('A' + (v >> 4));
    *put_u(o, (v & 15u) + 1u) = 0;
}
/* knob C on layer c: the next or previous source, A1 .. A4, B1 .. */
static void ms_turn(u32 c, int delta) {
    ms_need(w_t);
    if (!ms_n) { note("NO SETS WITH THESE NOTES"); return; }
    u32 si = mw_src[c] >> 4, k = mw_src[c] & 15u;
    if (delta > 0) { if (++k >= ms_lay[si] || k > 15u) { k = 0; si = (si + 1u) % ms_n; } }
    else if (k) k--;
    else { si = (si + ms_n - 1u) % ms_n; k = ms_lay[si] - 1u; if (k > 15u) k = 15u; }
    mw_src[c] = (u8)(si << 4 | k);
    if (si == ms_own && c < MW_MAX) {              /* Z6: a layer of the loaded set plays at once (ORDER) */
        mw_c[w_t].ord[c] = (u8)(k + 1u);
        mw_dirty = 1; vg_bump();
    }
    /* the footer: A3: MATT RHODES LAYER 3 */
    char *q = w_buf;
    ms_code(c, q); q += len(q);
    const char *m = ": ";
    while (*m) *q++ = *m++;
    const char *nm = ms_name[si];
    while (*nm && q < w_buf + 24) *q++ = (char)upc(*nm++);
    m = " LAYER ";
    while (*m) *q++ = *m++;
    q = put_u(q, k + 1u); *q = 0;
    cpy(w_buf, fit(w_buf, 126), sizeof w_buf);   /* fit's buffer is the title's too */
    w_note = w_buf;
    w_draw();
}
/* a wav's format and its data: the first 512 bytes read; fmt (channels, rate, bits), the data's offset */
static int wav_head(const u8 *h, u32 n, u8 *fmt16, u32 *data) {
    u32 i = 12;
    int got = 0;
    if (h[0] != 'R' || h[8] != 'W') return 0;
    while (i + 8u <= n) {
        u32 sz = h[i + 4] | h[i + 5] << 8 | h[i + 6] << 16 | (u32)h[i + 7] << 24;
        if (h[i] == 'f' && h[i + 1] == 'm' && h[i + 2] == 't') { for (u32 k = 0; k < 16u; k++) fmt16[k] = h[i + 8 + k]; got |= 1; }
        if (h[i] == 'd' && h[i + 1] == 'a' && h[i + 2] == 't' && h[i + 3] == 'a') { *data = i + 8u; got |= 2; break; }
        i += 8u + sz + (sz & 1u);
    }
    return got == 3;
}
static void ms_le32(u8 *b, u32 v) { b[0] = (u8)v; b[1] = (u8)(v >> 8); b[2] = (u8)(v >> 16); b[3] = (u8)(v >> 24); }
static void ms_put32(u8 *b, u32 v) { b[0] = (u8)(v >> 24); b[1] = (u8)(v >> 16); b[2] = (u8)(v >> 8); b[3] = (u8)v; }
/* one note of the build: L layers into out/<prefix><note>.wav and .ot; 0 failed (msg) */
static const char *ms_err;
static char ms_out[RLEN + 1];
static void ms_outfile(const char *note, const char *ext) {   /* path = <mix>/<prefix><note><ext> */
    set_path(ms_out, 0);
    u32 l = len(path);
    cpy(path + l, "/", PATH_N - l); l++;
    cpy(path + l, ms_pre[ms_own], PATH_N - l); l = len(path);
    cpy(path + l, note, PATH_N - l); l = len(path);
    cpy(path + l, ext, PATH_N - l);
}
static int ms_note_build(u32 L, const char *note) {
    static u32 st[8], fr[8], dat[8], lp[8], tot, lpon;   /* ZV: lp a slice's loop point from its start (none: all ones), lpon a source's LOOP attribute */
    static u8 fmt[16], f0[16];
    tot = 0; lpon = 0;
    for (u32 c = 0; c < L; c++) {               /* each layer's slice: its frames and its source's format */
        u32 si = mw_src[c] >> 4, k = mw_src[c] & 15u;
        if (!ms_read_ot(si, note)) { ms_err = "A SOURCE HAS NO .OT"; return 0; }
        if (k >= be32(ms_ot + 826)) { ms_err = "A SOURCE LAYER IS MISSING"; return 0; }
        st[c] = be32(ms_ot + 58 + 12 * k);
        u32 en = be32(ms_ot + 62 + 12 * k);
        if (en <= st[c]) { ms_err = "AN EMPTY SLICE"; return 0; }
        fr[c] = en - st[c];
        u32 sl = be32(ms_ot + 66 + 12 * k);
        lp[c] = sl >= st[c] && sl < en ? sl - st[c] : 0xffffffffu;
        if (be32(ms_ot + 39) && lp[c] != 0xffffffffu) lpon = 1;
        ms_file(si, note, ms_ext[si]);
        if (F_OPEN(fobj2, path, "r", iob2, sizeof iob2) < 0) { ms_err = "CAN'T OPEN A SOURCE"; return 0; }
        int ok = F_READ(fobj2, cpbuf, 512) == 1 && wav_head(cpbuf, 512, fmt, &dat[c]);
        F_CLOSE(fobj2);
        if (!ok || fmt[0] != 1 || fmt[1] != 0) { ms_err = "NOT A PLAIN WAV"; return 0; }
        if (!c) for (u32 z = 0; z < 16u; z++) f0[z] = fmt[z];
        else for (u32 z = 0; z < 16u; z++) if (fmt[z] != f0[z]) { ms_err = "THE SETS' FORMATS DIFFER"; return 0; }
        tot += fr[c];
    }
    u32 ba = f0[12] | f0[13] << 8, bytes = tot * ba;
    /* the wav */
    ms_outfile(note, ".wav");
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) { ms_err = "CAN'T WRITE THE MIX"; return 0; }
    static u8 h[44];
    h[0] = 'R'; h[1] = 'I'; h[2] = 'F'; h[3] = 'F'; ms_le32(h + 4, 36u + bytes + (bytes & 1u));
    h[8] = 'W'; h[9] = 'A'; h[10] = 'V'; h[11] = 'E';
    h[12] = 'f'; h[13] = 'm'; h[14] = 't'; h[15] = ' '; ms_le32(h + 16, 16);
    for (u32 z = 0; z < 16u; z++) h[20 + z] = f0[z];
    h[36] = 'd'; h[37] = 'a'; h[38] = 't'; h[39] = 'a'; ms_le32(h + 40, bytes);
    int ok = F_WRITE(fobj, h, 44) == 1;
    for (u32 c = 0; ok && c < L; c++) {
        u32 si = mw_src[c] >> 4, off = dat[c] + st[c] * ba, al = off & ~511u, skip = off - al, left = fr[c] * ba;
        ms_file(si, note, ms_ext[si]);
        if (F_OPEN(fobj2, path, "r", iob2, sizeof iob2) < 0) { ok = 0; break; }
        ((volatile u32 *)fobj2)[3] = 0;          /* the read buffer's count: a seek in read mode goes by it */
        F_SEEK(fobj2, al);
        while (ok && left) {
            u32 want = skip + left > sizeof cpbuf ? sizeof cpbuf : skip + left;
            if (F_READ(fobj2, cpbuf, want) != 1) { ok = 0; break; }
            u32 put = want - skip;
            if (F_WRITE(fobj, cpbuf + skip, put) != 1) { ok = 0; break; }
            left -= put; skip = 0;
        }
        F_CLOSE(fobj2);
    }
    if (ok && (bytes & 1u)) { cpbuf[0] = 0; ok = F_WRITE(fobj, cpbuf, 1) == 1; }
    F_CLOSE(fobj);
    if (!ok) { ms_err = "THE COPY FAILED"; return 0; }
    /* the .ot (pack_multiwav.py's ot_bytes): 832 bytes, big endian, the slices end to end */
    static u8 ot[832];
    for (u32 z = 0; z < 832u; z++) ot[z] = 0;
    const char *hd = "FORM\0\0\0\0DPS1SMPA";
    for (u32 z = 0; z < 16u; z++) ot[z] = (u8)hd[z];
    u32 rate = f0[4] | f0[5] << 8 | f0[6] << 16 | (u32)f0[7] << 24;
    u32 bars = rate ? tot / rate * 50u + ((tot % rate) * 50u + rate / 2u) / rate : 0u;   /* 120 BPM: frames x 50 / rate */
    u32 i = 20;
    ot[i++] = 0; ot[i++] = 2; ot[i++] = 1;
    ms_put32(ot + i, 2880); i += 4; ms_put32(ot + i, bars); i += 4; ms_put32(ot + i, bars); i += 4;
    i += 4; ms_put32(ot + i, lpon); i += 4; ot[i++] = 0; ot[i++] = 48; ot[i++] = 0xff; i += 4; ms_put32(ot + i, tot); i += 4; i += 4;
    for (u32 c = 0, at = 0; c < L; c++) {
        ms_put32(ot + 66 + 12 * c, lp[c] == 0xffffffffu ? lp[c] : at + lp[c]);   /* ZV: a looped source's layer loops in the mix too */
        ms_put32(ot + 58 + 12 * c, at); at += fr[c];
        ms_put32(ot + 62 + 12 * c, at);
    }
    ms_put32(ot + 826, L);
    u32 sum = 0;
    for (u32 z = 20; z < 830u; z++) sum += ot[z];
    ot[830] = (u8)(sum >> 8); ot[831] = (u8)sum;
    ms_outfile(note, ".ot");                 /* path held the sources' since */
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) { ms_err = "CAN'T WRITE THE MIX"; return 0; }
    ok = F_WRITE(fobj, ot, 832) == 1;
    F_CLOSE(fobj);
    if (!ok) ms_err = "CAN'T WRITE THE MIX";
    return ok;
}
/* YES on the table: the mix built and loaded */
static void ms_build(void) {
    u32 t = w_t;
    static char pm[24];
    ms_need(t);
    u32 L = mw_tw;
    if (!ms_changed()) { note("NOTHING TO BUILD"); return; }   /* ZY: the loaded set as it is: no copy of it */
    if (!ms_n || !ms_nn) { note("NO SETS WITH THESE NOTES"); return; }
    if (L < 1u) L = 1;
    /* the name: <set> MIX beside it; a mix's own build alternates <set> MIX / <set> MIX B */
    const char *own = ms_name[ms_own];
    static char nm[NLEN + 1];
    cpy(nm, own, NLEN + 1);
    u32 n = len(nm);
    if (n >= 4u && eq(nm + n - 4, " MIX")) { if (n + 2u > NLEN) { note("NAME TOO LONG"); return; } cpy(nm + n, " B", 3); }
    else if (n >= 6u && eq(nm + n - 6, " MIX B")) nm[n - 2] = 0;
    else { if (n > NLEN - 4u) n = NLEN - 4u; cpy(nm + n, " MIX", 5); }
    for (u32 c = 0; c < L; c++) if (eq(ms_name[mw_src[c] >> 4], nm)) { note("A SOURCE IS THE MIX ITSELF"); return; }
    cpy(ms_out, ms_par, RLEN + 1);
    u32 l = len(ms_out);
    if (l + 1u + len(nm) > RLEN) { note("PATH TOO LONG"); return; }
    if (l) ms_out[l++] = '/';
    cpy(ms_out + l, nm, RLEN + 1 - l);
    mw_flush();
    set_path(ms_out, 0);
    MKDIR(path);
    ms_err = 0;
    for (u32 i = 0; i < ms_nn; i++) {
        SPRINTF(pm, "BUILDING %d/%d", (int)(i + 1u), (int)ms_nn);   /* ZY: the build's progress, a file a note */
        w_note = pm; w_draw();
        if (U32(0x460d1a54u) != 2u) { LCD_FLUSH(); SCRDIRTY = 0; }   /* the UI loop sends a frame between keys only: sent here */
        if (!ms_note_build(L, ms_note[i])) break;
    }
    w_note = 0;
    if (ms_err) { popup2("BUILD FAILED", ms_err); return; }
    /* its MULTIWAV.TXT: the table's settings, slices */
    struct mw_cfg keep = mw_c[t];
    mw_c[t].bounds = MW_SLICES; mw_c[t].layers = (u8)L;
    for (u32 z = 0; z < 8u; z++) mw_c[t].ord[z] = 0;   /* the mix's files hold the order */
    u32 tn = mw_text_L(t, ftext, L);
    mw_c[t] = keep;
    mw_file(ms_out);
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) >= 0) { F_WRITE(fobj, ftext, tn); F_CLOSE(fobj); }
    if (!load_set(t, ms_out)) { popup2("BUILT, NOT LOADED", nm); return; }
    mw_read(t, ms_out);
    ms_gather(t);
    mw_col = 0; mw_edit = 0xff;
    w_note = "MIX BUILT AND LOADED";
    w_draw();
}
extern u32 mw_notes;
static u32 mw_live(void) {
    if (w_win && ((w_screen == 2 && w_top + ROWS > R_INPUT) || w_screen == 5) && mw_notes != mw_shown_notes) { w_draw(); return 1; }
    return 0;
}
/* PAGES' display-loop tick (modules/pages TICKS): INPUT redrawn when a note came */
void mw_page_tick(void) { mw_live(); }
/* Z1: the preferences edited: MULTIWAV.TXT written (NO, a page key, the window closing) */
static int mw_flushed;
static void mw_flush(void) {
    mw_flushed = 0;
    if (!mw_dirty) return;
    mw_dirty = 0;
    mw_flushed = mw_write(w_t) ? 1 : -1;
}
static void mw_leave(void) {
    mw_flush();
    if (mw_from_sets) { mw_from_sets = 0; show_sets(); }
    else { w_close(); return; }
    if (mw_flushed < 0) note("CAN'T WRITE MULTIWAV.TXT");
    else if (mw_flushed) note("MULTIWAV SAVED");
}

/* ---- the window's keys (mf_layer) ---- */
void mf_k_ud(u32 key) {
    if (!w_win) { w_closed(); return; }
    if (w_screen == 5) {                        /* Z5: the table's cursor, a row up or down */
        w_note = 0;
        if (key == 0x33) { if (mw_trow == MW_AUD) return; mw_trow = mw_trow ? (u8)(mw_trow - 1u) : (u8)MW_AUD; }
        else if (mw_trow == MW_AUD) mw_trow = 0;
        else if (mw_trow + 1u < MW_TROWS) mw_trow++;
        if (mw_trow == 2u) ms_need(w_t);          /* ZY: the SET row: the sets beside this one, read now */
        w_draw();
        return;
    }
    w_note = 0; w_clear = 0;
    if (w_screen == 2) {                        /* X4: UP from the first row onto the top bar */
        if (key == 0x33) { if (w_bar) return; if (!w_sel) { w_bar = 1; w_draw(); return; } }
        else if (w_bar) { w_bar = 0; w_sel = 0; w_draw(); return; }
    }
    u32 n = rows_n();
    if (key == 0x33) { if (!w_sel) return; w_sel--; }
    else { if (w_sel + 1u >= n) return; w_sel++; }
    w_scroll();
    w_draw();
}

void mf_k_enc(u32 index, int delta) {
    (void)index;
    if (!w_win) { w_closed(); return; }
    if (w_screen == 5) { if (index == 6u) { w_note = 0; mw_tturn(mw_trow, delta); } return; }   /* Z5: LEVEL edits the cursor's cell */
    if (w_screen == 2) {                        /* X4: a value; on the bar, VOICES. Z5: LEVEL only */
        if (index != 6u) return;
        w_note = 0;
        if (w_bar == 1 || w_bar == 3) return;
        if (!w_bar && w_sel == R_FIXED) { fv_set(w_t, (int)fv_get(w_t) + delta); w_draw(); return; }
        if (!w_bar && w_sel == R_DKEY) { dk_set(w_t, (int)dk_get(w_t) + delta); w_draw(); return; }
        if (!w_bar && w_sel == R_KLVL) {         /* AA: KEY LEVEL, a half dB an octave a click */
            if (!mw_ok) { note("LOAD A SET FIRST"); return; }
            int v = (int)mw_c[w_t].klvl + (delta > 0 ? 1 : -1);
            if (v < 0 || v > (int)KL_MAX) return;
            mw_c[w_t].klvl = (u8)v;
            mw_dirty = 1; vg_bump();
            w_draw();
            return;
        }
        if (!w_bar && w_sel >= R_MW) { mw_turn(w_sel - R_MW, delta); return; }
        u32 i = w_bar == 2 ? PF_VOICES : w_sel == R_KEYT ? PF_KEYT : w_sel;
        int st = i == PF_CURVE || i == PF_VOICES ? (delta > 0 ? 1 : -1) : delta;
        pf_set(w_t, i, (int)pf_get(w_t, i) + st);
        w_draw();
        return;
    }
    mf_k_ud(delta < 0 ? 0x33 : 0x20);
}

void mf_k_no(void) {
    if (w_win && w_clear) { w_clear = 0; note("KEPT"); return; }
    /* X1 (Zach, 30 Nov: "exit/no should go back to the last screen"): presets -> sets, a folder of
     * sets -> the level above; closes from the top */
    if (w_win && w_screen == 1) { w_note = 0; show_sets(); return; }
    if (w_win && w_screen == 3) { w_note = 0; perf_show(0); w_bar = 1; w_draw(); return; }
    if (w_win && w_screen == 5) { w_note = 0; w_screen = 2; if (!w_bar) w_sel = R_SPLITS; w_scroll(); w_draw(); return; }   /* LAYERS -> the window */
    if (w_win && w_screen == 2) { w_note = 0; mw_leave(); return; }
    if (w_win && w_screen == 0 && w_rel[0]) { w_note = 0; up(); return; }
    w_close();
}
/* X1: SRC AMP LFO FX1 FX2 close the window and open their page (stock's page key, 0x4005578c) */
#define PAGE_KEY ((void (*)(u32, u32))0x4005578cu)
void mf_k_page(u32 key) { w_close(); PAGE_KEY(key, 1); }
void mf_k_yes(void);
void mf_k_fyes(void) { w_func = 1; mf_k_yes(); w_func = 0; }
void mf_k_none(void) { if (!w_win) w_closed(); }

void mf_k_right(void) {
    if (!w_win) { w_closed(); return; }
    if (w_screen == 2) {
        if (w_bar) { w_bar = (u8)(w_bar % 3u + 1u); w_note = 0; w_draw(); }
        else if (w_sel == R_SPLITS && mw_pick + 2u < mw_L(w_t)) { mw_pick++; w_draw(); }
        return;
    }
    if (w_screen == 3) return;
    if (w_screen == 5) {                       /* Z2: RIGHT past the last layer adds one (up to 8) */
        if (mw_col + 1u >= mw_tw && mw_tw < MW_MAX) ms_need(w_t);   /* ZY: a layer to add: the sets read now */
        if (mw_col + 1u < mw_tw) { mw_col++; mw_edit = 0xff; w_note = 0; w_draw(); }
        else if (mw_tw < MW_MAX && ms_n) {
            u32 p = mw_src[mw_tw - 1u], si = p >> 4, k = (p & 15u) + 1u;
            if (k >= ms_lay[si]) { k = 0; si = (si + 1u) % ms_n; }
            mw_src[mw_tw] = (u8)(si << 4 | k);
            mw_c[w_t].lvl[mw_tw] = 0;
            for (u32 z = 0; z < 7u; z++) mw_c[w_t].split[z] = 0;   /* the splits even again */
            mw_tw++; mw_col = (u8)(mw_tw - 1u); mw_edit = 0xff; w_note = "LAYER ADDED: YES BUILDS"; w_draw();
        }
        return;
    }
    w_note = 0; w_clear = 0;
    if (!w_screen && mw_mwrow && w_sel == 0) { mw_show(); return; }
    if (!w_screen && w_sel < dir_n) { if (w_grp[w_sel]) enter(w_sel); else show_presets(w_sel, 0); }
}

void mf_k_left(void) {
    if (!w_win) { w_closed(); return; }
    if (w_screen == 2) {
        if (w_bar) { w_bar = (u8)((w_bar + 1u) % 3u + 1u); w_note = 0; w_draw(); }
        else if (w_sel == R_SPLITS && mw_pick) { mw_pick--; w_draw(); }
        return;
    }
    if (w_screen == 3) return;
    if (w_screen == 5) { if (mw_col) { mw_col--; mw_edit = 0xff; w_draw(); } return; }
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

/* X4: PERF's FILE: AUDIO/MULTI/PERF/<name>.TXT, the four values as text. As a set's presets: YES loads,
 * FUNC + YES saves (the name editor on the row's name, or the next free SETUP n), '>' the one the track
 * matches; NO back to PERF. */
static const char pmagic[] = "OZ MULTI PERF 1\n";
static void perf_path(const char *name) {
    set_path(0, 0);
    u32 l = len(path); cpy(path + l, "/PERF", PATH_N - l);
    if (!name) return;
    l = len(path); cpy(path + l, "/", PATH_N - l);
    l = len(path); cpy(path + l, name, PATH_N - l);
    l = len(path); cpy(path + l, ".TXT", PATH_N - l);
}
static u32 perf_text(u32 t, char *o) {
    static const char *const k[PF_N] = {"AMPVEL ", "FILTVEL ", "CURVE ", "VOICES ", "KEYT "};
    u32 n = 0;
    for (const char *m = pmagic; *m; m++) o[n++] = *m;
    for (u32 i = 0; i < PF_N; i++) {
        for (const char *m = k[i]; *m; m++) o[n++] = *m;
        u32 v = pf_get(t, i);
        o[n++] = hexd[v >> 4]; o[n++] = hexd[v & 15]; o[n++] = '\n';
    }
    return n;
}
static int perf_read(const char *name, u8 *v) {
    static const u8 lo[PF_N] = {0, 0, 0, 1, 0}, hi[PF_N] = {127, 127, 3, 8, 127};
    perf_path(name);
    if (F_OPEN(fobj, path, "r", iob, sizeof iob) < 0) return 0;
    u32 n = perf_text(0, ftext);                 /* the length: every field two digits */
    int ok = F_READ(fobj, ftext, n) == 1;
    F_CLOSE(fobj);
    if (!ok) return 0;
    u32 i = 0;
    for (const char *m = pmagic; *m; m++, i++) if (ftext[i] != *m) return 0;
    for (u32 k = 0; k < PF_N; k++) {
        while (i < n && ftext[i] != ' ') i++;
        if (i + 2 >= n) return 0;
        int a = hexv(ftext[i + 1]), b = hexv(ftext[i + 2]);
        if (a < 0 || b < 0) return 0;
        u32 x = (u32)(a << 4 | b);
        if (x < lo[k] || x > hi[k]) return 0;
        v[k] = (u8)x;
        i += 4;
    }
    return 1;
}
static int perf_write(const char *name) {
    u32 n = perf_text(w_t, ftext);
    perf_path(name);
    if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) {
        perf_path(0); MKDIR(path);
        perf_path(name);
        if (F_OPEN(fobj, path, "w", iob, sizeof iob) < 0) return 0;
    }
    int ok = F_WRITE(fobj, ftext, n) == 1;
    F_CLOSE(fobj);
    return ok;
}
/* the MULTI window, its cursor on row sel; the track's set's MULTIWAV.TXT read */
static void perf_show(u32 sel) {
    static char cur[RLEN + 1];
    mw_ok = U8(SLOTB(w_t)) <= 127u && folder_of(U8(SLOTB(w_t)), cur, sizeof cur);
    if (mw_ok) mw_sync(w_t);
    w_screen = 2; w_bar = 0; w_sel = sel; w_top = 0; w_note = 0; mw_pick = 0;
    w_scroll();
    w_draw();
}
static void perf_files(const char *select) {
    w_screen = 3; w_note = 0;
    perf_path(0);
    int n = scan(K_PRESETS);
    pre_n = n > 0 ? (u32)n : 0;
    w_mark = 0; w_sel = 0; w_top = 0;
    for (u32 k = 0; k < pre_n; k++) {
        u8 v[PF_N];
        if (w_mark == 0 && perf_read(pre_name[k], v)) {
            u32 i = 0;
            while (i < PF_N && v[i] == pf_get(w_t, i)) i++;
            if (i == PF_N) w_mark = (int)k + 1;
        }
        if (select && eq(pre_name[k], select)) w_sel = k + 1;
    }
    if (!select) w_sel = (u32)w_mark;
    w_scroll();
    w_draw();
}
static void perf_yes(void) {
    if (w_func) {
        if (w_sel) cpy(ed_name, pre_name[w_sel - 1], 17);
        else for (u32 k = 1; k < 100; k++) {
            char *p = ed_name; const char *b = "SETUP ";
            while (*b) *p++ = *b++;
            p = put_u(p, k); *p = 0;
            u32 j = 0;
            while (j < pre_n && !eq(pre_name[j], ed_name)) j++;
            if (j == pre_n) break;
        }
        NAMEED(16, "SETUP NAME", ed_name, 1, named);
        return;
    }
    if (!w_sel) { note("FUNC+YES SAVES A NEW ONE"); return; }
    u8 v[PF_N];
    if (!perf_read(pre_name[w_sel - 1], v)) { note("CAN'T READ THE SETUP"); return; }
    for (u32 i = 0; i < PF_N; i++) pf_put(w_t, i, v[i]);
    part_edited();
    w_mark = (int)w_sel;
    note("SETUP LOADED");
}
void mf_k_yes(void) {
    if (!w_win) { w_closed(); return; }
    if (w_screen == 2) {
        if (w_bar == 1) perf_files(0);
        else if (w_bar == 3 || (!w_bar && w_sel == R_SPLITS)) {    /* Y10: the LAYERS table */
            if (!mw_ok) { note("LOAD A SET FIRST"); return; }
            w_screen = 5; mw_col = 0; mw_trow = MW_AUD; mw_edit = 0xff; w_note = 0; ms_open(w_t); w_draw();
        }
        return;
    }
    if (w_screen == 3) { perf_yes(); return; }
    if (w_screen == 5) { ms_build(); return; }
    u32 clearing = w_clear;
    w_note = 0; w_clear = 0;
    if (!w_screen) {
        if (w_sel >= dir_n) return;
        if (mw_mwrow && w_sel == 0) { if (!clearing && !w_func) mw_show(); return; }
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
        u32 dflt = read_preset(full(w_sel), "DEFAULT", fblob);
        if (dflt) put_blob(w_t, fblob);
        if (load_set(w_t, full(w_sel))) {
            mw_read(w_t, full(w_sel));
            if (dflt) mw_preset_apply(w_t, full(w_sel));   /* Z2: DEFAULT's layer settings */
            w_mark = (int)w_sel; w_draw();
        }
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
    mw_preset_apply(w_t, w_setp);                   /* Z2: its layer settings, MULTIWAV.TXT's now */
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
        if (n && w_screen == 3) { if (!perf_write(nm)) err = "CAN'T WRITE THE SETUP"; }
        else if (n) {
            get_blob(w_t, blob);
            if (!write_preset(w_setp, nm, blob)) err = "CAN'T WRITE THE PRESET";
        }
    }
    if (!w_win && !w_create()) return;
    if (w_screen == 3) { perf_files(nm[0] ? nm : 0); if (err) note(err); else if (nm[0]) note("SETUP SAVED"); return; }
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
    if (key == 0x3au && is_multi() && PAGE() == 0) {      /* X1: C pushed, PERF */
        if (state == 1u && !w_win) {
            w_t = (u8)TRACK(); w_note = 0; w_func = 0;
            if (w_create()) perf_show(0);
        }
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
    KEY(0x31, mf_k_yes, 0), KEY(0x32, mf_k_no, 0),
    KEY(0x22, mf_k_page, 0), KEY(0x23, mf_k_page, 0), KEY(0x24, mf_k_page, 0), KEY(0x25, mf_k_page, 0), KEY(0x26, mf_k_page, 0), KEY(0x34, mf_k_left, 0), KEY(0x21, mf_k_right, 0),
    KEY(0x38, mf_k_none, 0), KEY(0x39, mf_k_none, 0), KEY(0x3a, mf_k_none, 0),
    KEY(0x3b, mf_k_none, 0), KEY(0x3c, mf_k_none, 0), KEY(0x3d, mf_k_none, 0),
    {0xff, 0, 0, 0, 0, 0, 0, 0, 0},
};
DATA struct mf_enc mf_encs[] = {
    {0, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {1, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {2, 0, (u32)mf_k_enc, 0, 0, 0, 0},
    {3, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {4, 0, (u32)mf_k_enc, 0, 0, 0, 0}, {5, 0, (u32)mf_k_enc, 0, 0, 0, 0},
    {6, 0, (u32)mf_k_enc, 0, 0, 0, 0},       /* X5: LEVEL too */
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
    ic_clear();                                    /* Z9: a file loaded: the single-cycle answers again */
    if (mw_c[ld_t].bounds == MW_EQUAL) mw_cut_slot(ld_t, run0 + ld_i);   /* Y1: BOUNDS EQUAL, each file as it loads */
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
    ms_got = 0;                        /* ZY: the table's sets are read again for the set loaded */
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
/* Z9: the answer kept per track, for the slot and its file's frame count (both in SDRAM). The path is in
 * the settings memory (CS1, uncached): the scan's ~100 reads ran in every note's frame, from the arm
 * (mf_sc, mf_is_sc), the config walk (mu_config_tstr) and the key's press, 15 % of a frame at the arm alone
 * on Zach's unit (Z8's stamps). A set's load clears it (ic_clear). */
static u8 ic_slot[8] DATA = {255, 255, 255, 255, 255, 255, 255, 255}, ic_val[8] DATA;
static u32 ic_frames[8] DATA;
static u8 sl_ok[128];
static void ic_clear(void) { for (u32 t = 0; t < 8u; t++) ic_slot[t] = 255; for (u32 s = 0; s < 128u; s++) sl_ok[s] = 0; }
static int in_cycles(u32 t) {
    u32 sl = U8(SLOTB(t));
    if (sl > 127u || t > 7u) return 0;
    u32 fr = U32(FSTATE(sl) + 16u);
    if (ic_slot[t] == sl && ic_frames[t] == fr) return ic_val[t];
    const volatile char *p = (const volatile char *)SETTINGS(sl);
    int r = 0;
    for (u32 i = 0; i < 200u && p[i]; i++)
        if (p[i] == '/' && p[i + 1] == 'C' && p[i + 2] == 'Y' && p[i + 3] == 'C' && p[i + 4] == 'L' && p[i + 5] == 'E'
            && p[i + 6] == 'S' && p[i + 7] == '/') { r = 1; break; }
    ic_slot[t] = (u8)sl; ic_frames[t] = fr; ic_val[t] = (u8)r;
    return r;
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

/* W10 (Zach, 30 Nov: "show the [set] to the right of MULTI, above the playing pattern name"): the
 * machine's name (the track box and the page footer, multi.s .pmn_poly) is MULTI and the loaded set's
 * first four letters. */
const char *mf_mname(void) {
    static char nm[RLEN + 1], out[12];
    u32 sl = U8(SLOTB(TRACK())), i;
    cpy(out, "MULTI", sizeof out);
    if (sl < 128u && folder_of(sl, nm, sizeof nm)) {
        const char *lf = leaf(nm);
        out[5] = ' ';
        for (i = 0; i < 4 && lf[i]; i++) out[6 + i] = (char)upc(lf[i]);
        out[6 + i] = 0;
    }
    return out;
}

/* X1: VEL > LEVEL. MIDI ROUTING's note-on leaves its velocity in rt_vel (rt.s); multi.s's mu_press keeps
 * it here for the key's owner (0x80 + note), and each chunk's gain of a voice owned by that key is
 * scaled: 1 - depth * (1 - vel / 127). Keys with no velocity (the panel's, a trig) play full. */
extern volatile unsigned char rt_vel __attribute__((weak));
static u8 kvel[8][128] DATA;                /* 0: none seen (full) */
extern unsigned char mu_env_note[];
extern unsigned mu_g0;
/* Z3: the factors velocity and a layer's level give a voice, worked out once a note (or after an edit), not at
 * every render: Z2's per-render reads of FIXED VEL and the level table made the frame interrupt late on the unit,
 * a glitch loop while playing RHODES8. vg_gen moves on every edit and every note. */
static u32 vg_gen DATA = 1;
static u32 vg_seen[64] DATA, vg_f[64] DATA, vf_seen[64] DATA, vf_f[64] DATA;
static void vg_bump(void) { if (!++vg_gen) vg_gen = 1; }
static void mw_prepick(u32 t, u32 owner);
/* ZP: the arm's pitch answer for a MIDI key (multi.s .arm_key): a single cycle's (mf_sc, 0x20000 | ...) or else
 * the multisample's (mu.c mu_ms, 0x10000 | ...), worked out when the key is pressed (mf_note_vel, in the task
 * that plays it, after mu_note's mu_prep_n) and taken once by the key's arm in the frame interrupt. The arm of
 * any other key (a panel key, a trig, a key pressed by another path) works it out there, as before. */
extern unsigned mu_ms(unsigned t, unsigned owner);
static volatile u32 ak_pre[8][128] DATA;
static volatile u8 ak_ok[8][128] DATA;        /* volatile: the answer is stored before the flag that publishes it */
u32 mf_ak_hits DATA;                          /* the arms that took the press's answer (the unit's look) */
static u32 ak_work(u32 t, u32 owner) {
    u32 r = mf_sc(t, owner);
    return r & 0x20000u ? r : mu_ms(t, owner);
}
u32 mf_ak(u32 t, u32 owner) {
    u32 o = owner & 0xffu;
    if (t < 8u && o >= 0x80u && ak_ok[t][o - 0x80u]) {
        ak_ok[t][o - 0x80u] = 0;
        mf_ak_hits++;
        return ak_pre[t][o - 0x80u];
    }
    return ak_work(t, owner);
}
/* ZS: MIDI ROUTING's audio-step locks for a note (rt.c rt_locks: from the track's step back to the nearest step
 * with a trig or a lock, up to 64 steps of four mask bytes each; with no trig on the audio track, every one of
 * them: about 3 % of a note's frame on the unit). For a MIDI key the step is found at its press (mf_note_vel)
 * and the arm (multi.s .arm_key, mf_rl) takes it when the pattern and the track's step are the press's and the
 * press was under 20 ms ago; else, and for any other key, rt_locks walks in the frame as before. */
extern void rt_locks(unsigned t) __attribute__((weak));
extern volatile unsigned char rt_src_now __attribute__((weak));
#define RL_TRK(p, t) (U32(0x46c82456u) + 0x8ed8u * (p) + 0x91au * (t))
#define RL_NOW (*(volatile u32 *)0xfc07c00cu)        /* timer 3, 132 counts a microsecond */
static volatile u8 rl_n[8] DATA, rl_step[8] DATA, rl_from[8] DATA, rl_pat[8] DATA;
static volatile u32 rl_at[8] DATA;
u32 mf_rl_hits DATA;                         /* the arms that took the press's step (the unit's look) */
static u32 rl_len(u32 p, u32 trk) {
    u32 len = U8(trk + 0x50u);
    if (len < 1u || len > 64u) len = U8(U32(0x46c82456u) + 0x8ed8u * p + 0x8e53u);
    if (len < 1u || len > 64u) len = 64u;
    return len;
}
static u32 rl_from_now(u32 t, u32 len) {     /* the step the walk starts at, as rt_locks */
    u32 s = U8(0x800064d0u + t);
    if (rt_src_now < 8u) {
        u32 m = U8(0x800064d8u + rt_src_now);
        if (m == s + 1u || (s == len && m == 1u)) s = m;
    }
    if (s < 1u || s > len) s = 1u;
    return s;
}
static void rl_pre(u32 t) {
    if (t > 7u || !&rt_locks) return;
    u32 p = U8(0x80000004u) & 15u, trk = RL_TRK(p, t), len = rl_len(p, trk), s = rl_from_now(t, len), f = 0;
    u32 from = s;
    const volatile u8 *m = (const volatile u8 *)trk;
    for (u32 i = 0; i < len; i++) {
        u32 b = 7u - (s - 1u) / 8u, bit = (s - 1u) % 8u;
        if ((m[b] | m[8u + b] | m[16u + b] | m[24u + b]) >> bit & 1u) { f = s; break; }
        s = s > 1u ? s - 1u : len;
    }
    rl_step[t] = (u8)f; rl_from[t] = (u8)from; rl_pat[t] = (u8)p; rl_at[t] = RL_NOW;
    if (rl_n[t] < 8u) rl_n[t]++;             /* last: it publishes the rest */
}
void mf_rl(u32 t) {
    if (!&rt_locks) return;
    if (t < 8u && rl_n[t]) {
        rl_n[t]--;
        u32 p = U8(0x80000004u) & 15u, trk = RL_TRK(p, t);
        if (p == rl_pat[t] && RL_NOW - rl_at[t] < 2640000u && rl_from_now(t, rl_len(p, trk)) == rl_from[t]) {
            mf_rl_hits++;
            u32 f = rl_step[t];
            if (!f) return;
            const volatile u8 *r = (const volatile u8 *)(trk + 0x59u + 32u * (f - 1u));
            volatile u8 *st = (volatile u8 *)(0x46c7dfdau + 32u * t);
            for (u32 k = 1; k < 31u; k++)
                if (r[k] != 0xffu && st[k] == 0xffu) st[k] = r[k];
            return;
        }
    }
    rt_locks(t);
}
void mf_note_vel(u32 t, u32 owner) {
    vg_bump();
    if (t < 8u && owner >= 0x80u && owner < 0x100u) kvel[t][owner - 0x80u] = &rt_vel ? (u8)(rt_vel & 127u) : 0;
    mw_prepick(t, owner);
    if (t < 8u && owner >= 0x80u && owner < 0x100u) {
        ak_ok[t][owner - 0x80u] = 0;
        ak_pre[t][owner - 0x80u] = ak_work(t, owner);
        ak_ok[t][owner - 0x80u] = 1;
        rl_pre(t);
    }
}
/* ZQ: DEC, a Rhodes-shaped fade (mu.c mu_env_step, E_DEC): the level above SUS falls by a share of itself a
 * chunk, a steady rate in dB as a struck tine's, where it fell by a fixed step (a straight line, 4.8 s at most).
 * DEC v: 60 dB down in 0.6 v^2 (1 + 3.13 (v / 127)^4) ms: 0.6 s at 32, 3 s at 64, 13 s at 100, 40 s at 127.
 * dec_tab: the share as m / 2^(8 + e), m << 8 | e. The level is Q16; dec_fr keeps 14 more bits under it for each
 * voice, so a slow fade moves every chunk (a voice that moves slot leaves them: under one step of the level).
 * Answers the step mu_env_step takes off the level: 0 while only the fraction moves, all of what is left over SUS
 * (the fade ends there) 66 dB under full. */
static const u16 dec_tab[128] = {
    0x8000, 0x8000, 0x8000, 0xbe01, 0xeb02, 0x9e02, 0xe003, 0xa703, 0x8103, 0xce04, 0xa804, 0x8b04,
    0xea05, 0xc805, 0xad05, 0x9705, 0x8405, 0xeb06, 0xd206, 0xbc06, 0xaa06, 0x9a06, 0x8c06, 0x8006,
    0xec07, 0xd907, 0xc907, 0xba07, 0xad07, 0xa107, 0x9607, 0x8d07, 0x8407, 0xf708, 0xe908, 0xdb08,
    0xcf08, 0xc308, 0xb908, 0xaf08, 0xa608, 0x9d08, 0x9508, 0x8e08, 0x8708, 0x8108, 0xf509, 0xea09,
    0xdf09, 0xd509, 0xcc09, 0xc309, 0xba09, 0xb209, 0xaa09, 0xa309, 0x9c09, 0x9509, 0x8f09, 0x8909,
    0x8309, 0xfc0a, 0xf20a, 0xe80a, 0xde0a, 0xd50a, 0xcd0a, 0xc40a, 0xbc0a, 0xb50a, 0xad0a, 0xa60a,
    0xa00a, 0x990a, 0x930a, 0x8d0a, 0x870a, 0x820a, 0xf90b, 0xef0b, 0xe50b, 0xdc0b, 0xd30b, 0xca0b,
    0xc20b, 0xba0b, 0xb30b, 0xab0b, 0xa40b, 0x9e0b, 0x970b, 0x910b, 0x8b0b, 0x850b, 0xff0c, 0xf50c,
    0xeb0c, 0xe10c, 0xd80c, 0xcf0c, 0xc70c, 0xbf0c, 0xb70c, 0xaf0c, 0xa80c, 0xa10c, 0x9b0c, 0x940c,
    0x8e0c, 0x890c, 0x830c, 0xfc0d, 0xf10d, 0xe80d, 0xde0d, 0xd50d, 0xcd0d, 0xc50d, 0xbd0d, 0xb50d,
    0xae0d, 0xa70d, 0xa10d, 0x9a0d, 0x940d, 0x8e0d, 0x890d, 0x840d};
static u16 dec_fr[64] DATA;
/* ZR: DEC TRACK: the share for a voice's note, 2^(K (n - 60) / (127 * 12)) times DEC's, worked out when the
 * voice's fade starts (the level full) or its DEC or key changes, and kept (dec_sh, for dec_sig = DEC | key << 8).
 * A key with no note (a trig, 0xff) fades at DEC's own rate. */
static u16 dec_sh[64] DATA, dec_sig[64] DATA;
static u32 dec_share(u32 x, u32 v) {
    static const u16 p16[16] = {256, 267, 279, 292, 304, 318, 332, 347, 362, 378, 395, 412, 431, 450, 470, 490};
    u32 k = dec_tab[v], o = mu_env_note[x], K = dk_get(x >> 3);
    if (!K || o == 0xffu) return k;
    int n = o < 136u ? 36 + (int)o : (int)o - 0x80;
    int q = (int)K * (n - 60) * 16 / 1524;                 /* sixteenths of an octave of rate */
    int oct = q >= 0 ? q >> 4 : -((15 - q) >> 4);
    u32 m = (k >> 8) * p16[q - 16 * oct] >> 8;
    int e = (int)(k & 255u) - oct;
    if (m > 255u) { m >>= 1; e--; }
    if (e < 0 || (!e && m > 128u)) { m = 128; e = 0; }  /* half the level a chunk at most, as the table */
    if (e > 18) e = 18;
    return m << 8 | (u32)e;
}
u32 mf_dec_step(u32 x, u32 l, u32 sus, u32 v) {
    v &= 127u;
    if (!v || x > 63u) return 65536u;
    if (l <= sus) return 0;
    u32 d0 = l - sus;
    if (d0 < 33u) return d0;
    u32 sig = v | (u32)mu_env_note[x] << 8;
    if (l >= 65536u || dec_sig[x] != sig) { dec_sh[x] = (u16)dec_share(x, v); dec_sig[x] = (u16)sig; }
    u32 k = dec_sh[x], D = d0 << 14 | (dec_fr[x] & 0x3fffu);
    u32 d = ((D >> 8) * (k >> 8)) >> (k & 255u);
    if (!d) d = 1;
    D -= d;
    dec_fr[x] = (u16)(D & 0x3fffu);
    return d0 - (D >> 14);
}
/* X4: a key's velocity through VEL CURVE (0 none seen) */
static u32 isq(u32 x) { u32 r = 0; while ((r + 1u) * (r + 1u) <= x) r++; return r; }
/* ZW: a voice's velocity and layer are its own: taken when it starts (mf_vg_press, from mflt_press; its key's
 * layer is picked at the arm, before) and moved with it to its extension slot. They were its key's (kvel and
 * mw_klay through mu_env_note): a key struck again while its old voice faded gave that voice the new note's
 * velocity and layer level in one step, a click with layers at different levels. vg_cur: the factor the voice's
 * last chunk ended at (0: none yet), for mf_velg's glide. */
static u8 vg_vel[64] DATA, vg_lay[64] DATA;
static u32 vg_cur[64] DATA;
static u32 kv_raw(u32 t, u32 k) {
    u32 f = fv_get(t);
    if (f) return f;                             /* Z1: FIXED VEL, every note, a trig's too */
    if (!k) return 0;
    switch (pf_get(t, PF_CURVE)) {
    case 1: return isq(k * 127u);                /* SOFT */
    case 2: { u32 h = k * k / 127u; return h ? h : 1u; }   /* HARD */
    case 3: return 127u;                         /* FIXED */
    default: return k;
    }
}
static u32 kv(u32 t, u32 o) { return kv_raw(t, o < 0x80u || o == 0xffu ? 0u : kvel[t][o - 0x80u]); }
static u32 velf(u32 t, u32 v) {
    u32 d = pf_get(t, PF_AMP), k;
    if (!d || !(k = kv_raw(t, vg_vel[t * 8u + v]))) return 65536u;
    return 65536u - d * (127u - k) * 65536u / (127u * 127u);
}
/* X4: FILT VEL, for mflt.c: the factor (Q16) on voice x's filter envelope amount */
static u32 fvelf_calc(u32 t, u32 x) {
    u32 d, k;
    if (MACHINE(t) != 5u || !(d = pf_get(t, PF_FILT)) || !(k = kv_raw(t, vg_vel[x]))) return 65536u;
    return 65536u - d * (127u - k) * 65536u / (127u * 127u);
}
u32 mf_fvelf(u32 t, u32 x) {
    if (t > 7u || x > 63u) return 65536u;
    if (vf_seen[x] != vg_gen) { vf_f[x] = fvelf_calc(t, x); vf_seen[x] = vg_gen; }
    return vf_f[x];
}
/* Y10: a layer's level, 10^(dB / 20) in Q16, -12..+12 dB */
static const u32 mw_db[25] = {16462, 18471, 20724, 23253, 26090, 29274, 32846, 36854, 41350, 46396, 52057, 58409, 65536,
    73533, 82505, 92572, 103868, 116541, 130762, 146717, 164619, 184706, 207243, 232530, 260904};
static u32 mw_lvlf(u32 t, u32 v);
/* AA: KEY LEVEL: a voice whose note is above C3 (48) is quieter by the set's dB an octave (mw_cfg.klvl, in half dB):
 * 10^(-klvl (n - 48) / 480) in Q16, a whole-dB table times a 24th-of-a-dB one; 60 dB at most. vg_key is the voice's
 * note (0xff: a trig, no note), taken at its press and moved with it (mf_vg_press). */
static u8 vg_key[64] DATA;
static u32 mw_keyf(u32 t, u32 v) {
    static const u16 kw[61] = {65535, 58409, 52057, 46396, 41350, 36854, 32846, 29274, 26090, 23253, 20724, 18471, 16462, 14672,
        13076, 11654, 10387, 9257, 8250, 7353, 6554, 5841, 5206, 4640, 4135, 3685, 3285, 2927, 2609, 2325, 2072, 1847, 1646,
        1467, 1308, 1165, 1039, 926, 825, 735, 655, 584, 521, 464, 414, 369, 328, 293, 261, 233, 207, 185, 165, 147, 131, 117,
        104, 93, 83, 74, 66};
    static const u16 kr[24] = {65535, 65222, 64910, 64599, 64290, 63983, 63676, 63372, 63068, 62767, 62466, 62167, 61870, 61574,
        61279, 60986, 60694, 60404, 60115, 59827, 59541, 59256, 58972, 58690};
    u32 kl = mw_c[t].klvl, n = vg_key[t * 8u + v];
    if (!kl || n == 0xffu || n <= 48u) return 65536u;
    u32 d = kl * (n - 48u), w = d / 24u;
    if (w >= 60u) return kw[60];
    return (u32)kw[w] * kr[d - 24u * w] >> 16;
}
u32 mf_velg(u32 t, u32 v, u32 g) {
    if (t > 7u || v > 7u) return g;
    u32 x = t * 8u + v, f, c;
    if (vg_seen[x] == vg_gen) f = vg_f[x];
    else {
        u32 lf = mw_lvlf(t, v);
        f = velf(t, v);
        if (lf != 65536u) f = (f >> 4) * (lf >> 4) >> 8;   /* Y10: times the layer's level (f at most 4 x) */
        lf = mw_keyf(t, v);
        if (lf != 65536u) f = (f >> 4) * (lf >> 4) >> 8;   /* AA: times KEY LEVEL's */
        vg_f[x] = f; vg_seen[x] = vg_gen;
    }
    /* ZW: a factor that changed under a sounding voice (LVL or VEL > LEVEL turned while it plays) is reached an
     * eighth of the way a chunk, from the factor the voice's own last chunk ended at (vg_cur, which moves with the
     * voice: ZD's glide from the slot's last factor took another voice's, and clicked). It was one step. The chunk
     * runs from the last gain at the last factor to this gain at this one. */
    c = vg_cur[x];
    if (!c) c = f;                               /* the voice's first chunk: its factor at once */
    if (c != f) {
        int d = (int)f - (int)c;
        f = d > 64 || d < -64 ? (u32)((int)c + d / 8) : f;
    }
    vg_cur[x] = f;
    if (f == 65536u && c == 65536u) return g;
    mu_g0 = (mu_g0 >> 2) * (c >> 2) >> 12;
    g = (g >> 2) * (f >> 2) >> 12;
    /* ZW: full is the most a voice plays (every gain loop, and the DSP's, plays 65536 and over as full), so a
     * layer over 0 dB is held there: the gain a fade starts from was the unheld one, a step up at the chunk the
     * held gain came under full (a click as a note of a raised layer let go, the louder the shorter REL). */
    if (mu_g0 > 65536u) mu_g0 = 65536u;
    return g > 65536u ? 65536u : g;
}

/* ---- MULTIWAV (Y0): velocity layers, one file a note, its layers as the file's slices (the .ot beside it).
 * A MULTI track whose sample has two or more slices is layered: the config walk turns SLIC on
 * (mu_config_tstr), and each note's layer goes to its voice as a STRT lock, 2 x the slice (.arm_key), as
 * DRUMMER's slices do. The note's velocity (VEL CURVE applied) against the splits picks the layer; a key
 * with none (the panel's, a trig) plays TRIG LAYER. Older voices keep their layer through the shared lane
 * (multi.s .fetch / .render_own: an extension renders with the STRT its own last stock render saw).
 * Settings until the MULTIWAV screen: LAYERS = the slice count (at most 4), splits even, TRIG LAYER the top. */
u8 mw_on[8] DATA;                            /* 1: track t is layered (read by multi.s) */
u32 mw_notes DATA, mw_last DATA;
u8 mw_in_t DATA = 0xff, mw_in_vel DATA, mw_in_layer DATA;
static u8 mw_klay[8][256] DATA;          /* Y10: the layer + 1 each key's note plays (its owner), for its level */   /* Y9: the last layered note: track, velocity (0 none), its layer */             /* the port's look: notes given a layer, the last STRT lock */
/* Z10: a slot's slice count kept, for its file's frame count (SDRAM): the count is in the settings memory (CS1),
 * read by every note's arm (mw_strt) and config walk (mw_config). ic_clear and mw_cut_slot forget it. */
static u8 sl_ok[128] DATA, sl_n[128] DATA;
static u32 sl_fr[128] DATA;
static u32 mw_slices(u32 slot) {
    if (slot > 127u) return 0;
    u32 fr = U32(FSTATE(slot) + 16u);
    if (sl_ok[slot] && sl_fr[slot] == fr) return sl_n[slot];
    u32 n = U32(0x100b14f0u + 0x448u * slot + 1092u);
    n = n > 64u ? 0 : n;
    sl_ok[slot] = 1; sl_fr[slot] = fr; sl_n[slot] = (u8)n;
    return n;
}
static u32 mw_track_slot(u32 t) {
    u32 part = U32(0x46c82456u) + 6322u * PIDX();
    return U8(part + 0x8f04bu + 5u * t);
}
/* the config walk (mu_config_tstr): 1 when track t's sample is layered, SLIC to be on */
u32 mw_config(u32 t) {
    if (t > 7u) return 0;
    mw_on[t] = mw_slices(mw_track_slot(t)) >= 2u;
    return mw_on[t];
}
/* ZO: a MIDI key's velocity layer, picked when the key is pressed (mf_note_vel, in the task that plays it) and
 * not in the frame that arms it: the arm runs in the frame interrupt (mu_pace queues every key), and the pick's
 * reads (LAYERS, the slices, VEL CURVE, FIXED VEL) were cold code and cold data in a note's frame. Kept as
 * L << 4 | layer + 1 (0 none), with the velocity; mw_strt takes it when the note's file has at least L slices
 * (then its L is the same), and works the layer out itself otherwise, in CYCLE, and for a key with no velocity. */
static volatile u8 mw_pre[8][128] DATA, mw_pre_v[8][128] DATA;   /* volatile: v is stored before the pick that publishes it */
u32 mw_picks DATA;                           /* the notes that took the press's pick (the unit's look) */
static void mw_prepick(u32 t, u32 owner) {
    if (t > 7u || owner < 0x80u || owner > 0xffu) return;
    u32 k = owner - 0x80u, L, v, layer = 0;
    mw_pre[t][k] = 0;
    if (mw_c[t].mode || (L = mw_L(t)) < 2u || !(v = kv(t, owner))) return;
    for (u32 i = 1; i < L; i++) if (v >= mw_split(t, i - 1u, L)) layer = i;
    mw_pre_v[t][k] = (u8)v;
    mw_pre[t][k] = (u8)(L << 4 | (layer + 1u));
}
/* .arm_key: the STRT lock for owner's note on track t, its file in slot (-1: the track's own), 0xff none */
u32 mw_strt(u32 t, u32 owner, u32 slot) {
    if (t > 7u) return 0xffu;
    if (slot > 127u) slot = mw_track_slot(t);
    u32 n = mw_slices(slot);
    if (n < 2u) { mw_on[t] = 0; return 0xffu; }
    if (!mw_on[t]) {                          /* the first note before the config walk saw the set */
        mw_on[t] = 1;
        U8(0x80000831u + 72u * t) = 1;       /* the live SLIC */
    }
    u32 o = owner & 0xffu, p = o >= 0x80u ? mw_pre[t][o - 0x80u] : 0u, L, v, layer;
    if (p) mw_pre[t][o - 0x80u] = 0;
    if (p && n >= p >> 4) {                  /* ZO: picked at the press */
        L = p >> 4;
        v = mw_pre_v[t][o - 0x80u];
        layer = (p & 15u) - 1u;
        mw_picks++;
    } else {
    L = mw_L(t);                             /* Y1: the MULTIWAV screen's LAYERS, splits, TRIG LAYER */
    if (L > n) L = n;
    if (!L) L = 1;
    v = kv(t, o);
    if (mw_c[t].mode) {                       /* Y5: CYCLE, each note the next round robin; ZX: of those not muted */
        layer = mw_rr[t]++ % L;
        for (u32 i = 1; i < L && (mw_c[t].mute >> layer & 1u); i++) layer = mw_rr[t]++ % L;
    }
    else if (!v) layer = mw_trig(t, L) - 1u;
    else {
        layer = 0;
        for (u32 i = 1; i < L; i++) if (v >= mw_split(t, i - 1u, L)) layer = i;
    }
    }
    {   /* Z7: the LAYERS table's audition row: every note plays the cursor's layer */
        if (w_win && w_screen == 5u && w_t == t && mw_trow == MW_AUD && mw_col < L) layer = mw_col;
    }
    if (mw_c[t].mute) layer = mw_unmuted(t, layer, L);   /* ZX: a muted layer's note plays the nearest one that is not */
    mw_notes++;
    mw_last = 2u * layer;
    mw_in_t = (u8)t; mw_in_vel = (u8)v; mw_in_layer = (u8)layer;
    mw_klay[t][owner & 0xffu] = (u8)(layer + 1u);
    vg_bump();
    u32 sl = mw_c[t].ord[layer] ? mw_c[t].ord[layer] - 1u : layer;   /* Z6: ORDER, the slice this layer plays */
    if (sl >= n) sl = layer;
    mw_last = 2u * sl;
    return 2u * sl;
}
/* the packer's hook (multi.s mw_frame_stub), every frame before its voice starts: SLIC on in a layered
 * track's page record (0x800062a8 + 48 t, SLIC +25) */
void mw_frame(void) {
    u32 base = U32(0x800062a8u);
    if (!base) return;
    for (u32 t = 0; t < 8u; t++) if (mw_on[t]) U8(base + 48u * t + 25u) = 1;
}

/* ZW: a new primary on track t (owner: its key); the old one moved to extension slot e (0..6), 255 none.
 * mflt_press calls it, with its arguments. */
void mf_vg_press(u32 t, u32 owner, u32 e) {
    if (t > 7u) return;
    u32 b = t * 8u, o = owner & 0xffu;
    if (e < 7u) {
        u32 x = b + 1u + e;
        vg_vel[x] = vg_vel[b]; vg_lay[x] = vg_lay[b]; vg_cur[x] = vg_cur[b]; vg_key[x] = vg_key[b];
        vg_f[x] = vg_f[b]; vg_seen[x] = vg_seen[b]; vf_f[x] = vf_f[b]; vf_seen[x] = vf_seen[b];
    }
    vg_vel[b] = o < 0x80u || o == 0xffu ? 0u : kvel[t][o - 0x80u];
    vg_lay[b] = mw_klay[t][o];
    vg_key[b] = o == 0xffu ? 0xffu : o < 136u ? (u8)(36u + o) : (u8)(o - 0x80u);   /* as DEC TRACK reads a key (dec_share) */
    vg_cur[b] = 0; vg_seen[b] = 0; vf_seen[b] = 0;
}
/* Y10: voice v of track t: its layer's level (Q16), from the layer its note played */
static u32 mw_lvlf(u32 t, u32 v) {
    if (!mw_on[t]) return 65536u;
    u32 k = vg_lay[t * 8u + v];                  /* ZW: the voice's own (mf_vg_press) */
    if (!k || k > 8u) return 65536u;
    int d = mw_c[t].lvl[k - 1u];
    return mw_db[d + 12];
}
