/* MULTI FOLDERS (OctaZach 234) and the MULTI window (237): a MULTI track loads a multisample from a
 * folder in the Set's audio pool, AUDIO/MULTI/<set>/, one file a FLEX slot, in a row, and keeps
 * presets of its pages in the set's folder, AUDIO/MULTI/<set>/PRESETS/<name>.TXT.
 *
 * On a MULTI track's PLAYBACK page knob E is SET: its box shows the loaded set's first 4 characters
 * with NOTE SETUP's click arrow under it, and turning it does nothing (RTRG and RTIM are not used on
 * MULTI; F is blank). Pushing E opens the MULTI window (the whole screen, 237):
 *   MULTI SETS  the sets, full names, 7 rows; '>' the loaded one. YES loads its files (stops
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

/* the folder name in slot s's path ("../AUDIO/MULTI/<folder>/..."), into out; 0: not one */
static int folder_of(u32 s, char *out, u32 n) {
    const volatile char *p = (const volatile char *)SETTINGS(s);
    u32 i;
    for (i = 0; pre[i]; i++) if (p[i] != pre[i]) return 0;
    u32 k = 0;
    while (p[i] && p[i] != '/' && k + 1 < n) out[k++] = p[i++];
    out[k] = 0;
    return p[i] == '/' && k > 0;
}

static int is_multi(void) { return !MIDIMODE() && MACHINE(TRACK()) == 5u; }

/* ---- the PLAYBACK page: labels and handlers while a MULTI track is up ---- */
u32 mf_noturn(u32 a, u32 b, u32 c) { (void)a; (void)b; (void)c; return 0; }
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

void mf_ui(void) {
    u32 m = is_multi();
    if (!h_read) { h_e = get_handler(4); h_f = get_handler(5); h_read = 1; }
    if (m == shown) return;
    shown = (u8)m;
    put_label(4, m ? lab_set : lab_rtrg);
    put_label(5, m ? lab_none : lab_rtim);
    put_handler(4, m ? (u32)mf_noturn : h_e);
    put_handler(5, m ? (u32)mf_noturn : h_f);
}

/* After the main view's page draw (STEP VIEW's sg_page, weak): E's box is the folder, F's empty.
 * The plane takes x, y from the bottom. E's box x 80-98, rows 36-55; the name rows 42-46, centred on
 * x 89; the arrow (NOTE SETUP's, 3 px over 1 px) rows 48-49. With a trig mode's box under the knobs
 * (CHROMATIC, SLOTS ...) the knobs take compact rows: the values at rows 25-29, the box below (238
 * drew over the box: Zach's photo, 21 Nov). */
void mf_page(u32 page) {
    static char nm[NLEN + 1], four[5];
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
        for (i = 0; i < 4 && nm[i]; i++) four[i] = (char)upc(nm[i]);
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
static const char *row_name(u32 r) { return w_screen ? (r ? pre_name[r - 1] : "NO PRESET") : dir_name[r]; }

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
    put(s, 1, 1, w_screen ? fit(dir_name[w_set], 127 - rw - 5) : "MULTI SETS");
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
    static char cur[NLEN + 1];
    if (!folder_of(U8(SLOTB(w_t)), cur, sizeof cur)) return -1;
    for (u32 i = 0; i < dir_n; i++) if (eq(dir_name[i], cur)) return (int)i;
    return -1;
}

static int same(const u8 *a, const u8 *b) { for (u32 i = 0; i < BLOB; i++) if (a[i] != b[i]) return 0; return 1; }

/* the presets screen of set i: its presets, '>' the one the track's values match */
static void show_presets(u32 i, const char *select) {
    w_screen = 1; w_set = i;
    set_path(dir_name[i], 1);
    int n = scan(K_PRESETS);
    pre_n = n > 0 ? (u32)n : 0;
    get_blob(w_t, blob);
    w_mark = 0; w_sel = 0; w_top = 0;
    for (u32 k = 0; k < pre_n; k++) {
        if (w_mark == 0 && read_preset(dir_name[i], pre_name[k], fblob) && same(fblob, blob)) w_mark = (int)k + 1;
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

static int w_create(void);
static void w_open(void) {
    w_t = (u8)TRACK();
    w_note = 0; w_func = 0;
    set_path(0, 0);
    int n = scan(K_DIRS);
    if (n <= 0) { popup2(n == 0 ? "NO FOLDERS IN" : "CAN'T READ", "AUDIO/MULTI"); return; }
    dir_n = (u32)n;
    w_set = 0xffff;
    if (!w_create()) return;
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
    if (!w_screen && w_sel < dir_n) show_presets(w_sel, 0);
}

void mf_k_left(void) {
    if (!w_win) { w_closed(); return; }
    w_note = 0; w_clear = 0;
    if (w_screen) show_sets();
}

static void named(u32 confirmed);

/* the slots holding set's files: their number; clear != 0 clears them (the tracks playing from
 * them cut first) */
static u32 set_slots(const char *set, int clear) {
    static char nm[NLEN + 1];
    u32 n = 0;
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
        if (clearing) {
            u32 n = set_slots(dir_name[w_sel], 1);
            char *p = put_u(w_buf, n);
            const char *m = n == 1 ? " SLOT CLEARED" : " SLOTS CLEARED";
            while (*m) *p++ = *m++;
            *p = 0;
            w_mark = loaded_set();
            note(w_buf);
            return;
        }
        if (w_func) {
            u32 n = set_slots(dir_name[w_sel], 0);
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
        if (read_preset(dir_name[w_sel], "DEFAULT", fblob)) put_blob(w_t, fblob);
        if (load_set(w_t, dir_name[w_sel])) { w_mark = (int)w_sel; w_draw(); }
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
    if (!read_preset(dir_name[w_set], pre_name[w_sel - 1], fblob)) { popup2("CAN'T READ PRESET", pre_name[w_sel - 1]); return; }
    put_blob(w_t, fblob);
    int l = loaded_set() != (int)w_set && load_set(w_t, dir_name[w_set]);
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
            if (!write_preset(dir_name[w_set], nm, blob)) err = "CAN'T WRITE THE PRESET";
        }
    }
    if (!w_win && !w_create()) return;
    show_presets(w_set, nm[0] ? nm : 0);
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
static char ld_dir[NLEN + 1];
static char ld_msg[24];
static struct { u8 type, pad; u32 slot, keep, markers, z, cb; } __attribute__((packed)) req;

static void post(void);

/* the engine's completion (stock's ASSIGN callback, then the next file) */
void mf_loaded(u32 result) {
    LOADED_UI(result);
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
static int load_set(u32 t, const char *set) {
    static char old[NLEN + 1], tmp[NLEN + 1];
    cpy(ld_dir, set, NLEN + 1);
    set_path(ld_dir, 0);
    int n = scan(K_AUDIO);
    if (n <= 0) {
        popup2(n == 0 ? "NO AUDIO FILES IN" : "CAN'T READ", ld_dir);
        return 0;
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
