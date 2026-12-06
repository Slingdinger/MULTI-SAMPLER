/* MIDI ROUTING (OctaZach 207): MIDI tracks play audio tracks, set in NOTE SETUP.
 *
 * Per MIDI track (BRAIN PROJECT settings, so saved with the project):
 *   TRKS  the audio tracks it plays (bit k = T(k+1))
 *   MODE  0 ALL (every note on every routed track), 1 LINK (one note a track)
 *   OUT   where its notes also go: 0 OFF, 1 DIN, 2 USB, 3 BOTH
 *   IN    1: notes from MIDI IN on its CHAN play its audio tracks, and stock's audio note-in ignores
 *         that channel (no track trigs, mutes or second notes); 0: MIDI IN as stock (OctaZach 221);
 *         D pushed shows it in MODE's box (222), a small arrow under the value says the box has two
 * A routed note plays as a CHROMATIC key's live note: the pitch as the track's PTCH lock (5 a semitone,
 * +-12) and, on a FLEX track whose sample is named with a note ("MELLO C3"), the nearest-note slot of
 * the run of slots around it that share its name as the sample lock (a multisample).
 *
 *   staged locks  0x46c7dfda + 32 t: +0 PTCH (raw 64 = 0), +31 the sample slot (0-based)
 *   START         0x40005030(t, 0x1d, 1, -1);  release  0x46c80354 + 4 t |= 0x40
 *   Part          [0x46c82456] + 6322 * part ([0x80000003]): machine +0x8eda2 + t (1 FLEX),
 *                 FLEX slot +0x8f04b + 5 t; MIDI SETUP bytes +586338 + 36 t + knob
 *   FLEX slot     settings record 0x100b14f0 + 0x448 s, the path at +0 */
#define U8(a) (*(volatile unsigned char *)(a))
#define U32(a) (*(volatile unsigned *)(a))
#define STAGED(t) (0x46c7dfdau + 32u * (t))
#define MAILBOX(t) (0x46c80354u + 4u * (t))
#define SETTINGS(s) (0x100b14f0u + 0x448u * (s))
#define PART() (U32(0x46c82456u) + 6322u * (U8(0x80000003u) & 3u))

extern int *const rt_v[32];             /* rt.s: the BRAIN value longs, TRKS M1-M8, MODE, OUT */
#define TRKS(m) (*rt_v[(m)])
#define MODE(m) (*rt_v[8 + (m)])
#define OUTV(m) (*rt_v[16 + (m)])
#define INV(m) (*rt_v[24 + (m)])
#define LABEL_D 0x400d3e8au                                       /* NOTE SETUP D's label (6 bytes) */
extern void rt_din(unsigned len, const unsigned char *m);
extern void rt_usb(unsigned len, const unsigned char *m);

unsigned char rt_note[8] = {255, 255, 255, 255, 255, 255, 255, 255};  /* the note audio track k plays */
unsigned char rt_chan[8], rt_src[8];
unsigned rt_age[8], rt_clock, rt_notes, rt_offs;
unsigned char rt_cx, rt_cy;                                            /* NOTE SETUP's cursor */

/* The note in a FLEX slot's file name: the last [A-G][#sb]?-?digit before the extension; -1 none.
 * *pre = the name's length before that note (the multisample's shared name), *nm its start. */
static int rt_name(unsigned slot, const volatile char **nm, int *pre) {
    const volatile char *s = (const volatile char *)SETTINGS(slot), *n = s;
    int i, len = 0, found = -1;
    for (i = 0; i < 255 && s[i]; i++) if (s[i] == '/') n = s + i + 1;
    while (len < 64 && n[len] && n[len] != '.') len++;
    static const signed char pc[7] = {9, 11, 0, 2, 4, 5, 7};
    for (i = 0; i < len; i++) {
        char c = n[i];
        if (c < 'A' || c > 'G') continue;
        if (i > 0 && ((n[i - 1] >= 'A' && n[i - 1] <= 'Z') || (n[i - 1] >= 'a' && n[i - 1] <= 'z'))) continue;
        int j = i + 1, p = pc[c - 'A'], neg = 0;
        if (j < len && (n[j] == '#' || n[j] == 's' || n[j] == 'S')) { p++; j++; }
        else if (j < len && n[j] == 'b') { p--; j++; }
        if (j < len && n[j] == '-') { neg = 1; j++; }
        if (j >= len || n[j] < '0' || n[j] > '9') continue;
        int oct = n[j] - '0';
        if (neg) oct = -oct;
        int note = 12 * (oct + 1) + p;                                  /* C3 = 48 */
        if (note >= 0 && note < 128) { found = note; *pre = i; }
    }
    *nm = n;
    return found;
}

static int rt_same(unsigned a, unsigned b) {                             /* one multisample's names */
    const volatile char *na, *nb;
    int pa, pb;
    if (rt_name(a, &na, &pa) < 0 || rt_name(b, &nb, &pb) < 0 || pa != pb) return 0;
    for (int i = 0; i < pa; i++) if (na[i] != nb[i]) return 0;
    return 1;
}

static void rt_off(unsigned k) {
    U32(MAILBOX(k)) = U32(MAILBOX(k)) | 64u;
    rt_note[k] = 255;
    ++rt_offs;
}

/* MULTI (machine type 5, modules/multi): its own voices and multisample; weak, so this unit builds
 * without it. */
extern int mu_note(unsigned t, unsigned n, int on) __attribute__((weak));
extern int mu_is_ms(unsigned t) __attribute__((weak));
static int rt_multi(unsigned k) { return mu_note && U8(PART() + 0x8eda2u + k) == 5; }
static unsigned rt_mnote(unsigned k, unsigned p) { return mu_is_ms(k) ? p : p + 24u; }

/* The audio track's locks as the MIDI notes take them (OctaZach 214): every audio step that fires (a
 * trig, a trigless lock, a linked track's lock step) leaves its 32 lock bytes here (rt_seqtrig copies
 * the step's pending slot), and every MIDI note started on that track takes them -- until the next
 * audio step replaces them (Zach's choice b). PTCH (0) and the sample (31) stay the note's own. */
/* (215) Computed from the pattern when a note starts, not kept from the step that fired: 214 kept an
 * erased trigless lock's values until another lock replaced them. The track's step now (its step
 * counter 0x800064d0[t]; the MIDI source's 0x800064d8[m] when that is one ahead, the same tick) and
 * back, wrapping at the track's length, to the nearest step with a trig or a lock (masks at +0x00,
 * +0x08, +0x10, +0x18 of the track record): its locks as they are now. None: the PART's values. */
unsigned char rt_src_now = 255;
#define TRK(p, t) (U32(0x46c82456u) + 0x8ed8u * (p) + 0x91au * (t))
#define REC(p, t, s) (TRK(p, t) + 0x59u + 32u * ((s) - 1u))   /* as STEP VIEW; stock reads +0x859 + s just past them (0x4009d9ce) */
unsigned rt_lockstep;                                           /* (the last step found, for a look) */

static int rt_stepon(unsigned trk, unsigned s) {
    const volatile unsigned char *m = (const volatile unsigned char *)trk;
    unsigned b = 7u - (s - 1u) / 8u, bit = (s - 1u) % 8u;
    for (unsigned o = 0; o < 0x20u; o += 8u) if (m[o + b] >> bit & 1u) return 1;
    return 0;
}

/* ZF: ZC's one-read mask walk is out: the unit clicked at chunk edges with it (chords over held notes),
 * and not without it (recorded, ZB 0 / ZC 36 in 20 s); the reason is open. */
void rt_locks(unsigned t) {
    if (t > 7) return;
    unsigned p = U8(0x80000004u) & 15u, trk = TRK(p, t);
    unsigned len = U8(trk + 0x50u);
    if (len < 1 || len > 64) len = U8(U32(0x46c82456u) + 0x8ed8u * p + 0x8e53u);
    if (len < 1 || len > 64) len = 64;
    unsigned s = U8(0x800064d0u + t);
    if (rt_src_now < 8) {
        unsigned m = U8(0x800064d8u + rt_src_now);
        if (m == s + 1u || (s == len && m == 1u)) s = m;
    }
    if (s < 1 || s > len) s = 1;
    rt_lockstep = 0;
    for (unsigned i = 0; i < len; i++) {
        if (rt_stepon(trk, s)) { rt_lockstep = s; break; }
        s = s > 1 ? s - 1 : len;
    }
    if (!rt_lockstep) return;
    const volatile unsigned char *r = (const volatile unsigned char *)REC(p, t, rt_lockstep);
    volatile unsigned char *st = (volatile unsigned char *)STAGED(t);
    for (unsigned k = 1; k < 31; k++)
        if (r[k] != 0xff && st[k] == 0xff) st[k] = r[k];
}

unsigned char rt_on[16 * 128], rt_osrc[16 * 128];   /* the tracks a (channel, note) plays, its source */
unsigned char rt_held[8];

static void rt_stop(unsigned k, unsigned idx) {      /* (channel, note) idx ends on track k */
    if (rt_multi(k)) {
        mu_note(k, rt_mnote(k, idx & 127u), 0);
        if (rt_held[k]) rt_held[k]--;
    } else if (rt_note[k] == (idx & 127u) && rt_chan[k] == idx >> 7) {
        rt_off(k);
        rt_held[k] = 0;
    }
    rt_on[idx] &= (unsigned char)~(1u << k);
}

static void rt_play(unsigned k, unsigned p, unsigned ch, unsigned src) {
    unsigned idx = ch * 128u + p;
    rt_src_now = (unsigned char)src;
    if (rt_multi(k)) {
        if (!mu_note(k, rt_mnote(k, p), 1)) return;
        if (rt_held[k] < 8) rt_held[k]++;
    } else {
        if (rt_note[k] != 255) rt_stop(k, rt_chan[k] * 128u + rt_note[k]);
        unsigned part = PART();
        int root = 60, slot = -1;
        if (U8(part + 0x8eda2u + k) == 1) {                                 /* FLEX: a multisample? */
            unsigned s = U8(part + 0x8f04bu + 5u * k);
            const volatile char *nm;
            int pre, r = s < 128 ? rt_name(s, &nm, &pre) : -1;
            if (r >= 0) {
                unsigned lo = s, hi = s;
                while (lo > 0 && rt_same(lo - 1, s)) lo--;
                while (hi < 127 && rt_same(hi + 1, s)) hi++;
                int bd = 1000;
                for (unsigned q = lo; q <= hi; q++) {
                    int rq = rt_name(q, &nm, &pre), d = (int)p - rq;
                    if (d < 0) d = -d;
                    if (d < bd) { bd = d; slot = (int)q; root = rq; }
                }
            }
        }
        int off = (int)p - root;
        if (off > 12) off = 12;
        if (off < -12) off = -12;
        U8(STAGED(k)) = (unsigned char)(64 + 5 * off);
        if (slot >= 0) U8(STAGED(k) + 31u) = (unsigned char)slot;
        rt_locks(k);
        ((int (*)(unsigned, unsigned, unsigned, int))0x40005030u)(k, 0x1du, 1u, -1);
        rt_note[k] = (unsigned char)p;
        rt_chan[k] = (unsigned char)ch;
        rt_held[k] = 1;
    }
    rt_src[k] = (unsigned char)src;
    rt_on[idx] |= (unsigned char)(1u << k);
    rt_osrc[idx] = (unsigned char)src;
    rt_age[k] = ++rt_clock;
    ++rt_notes;
}

/* the message's other outputs; 1 = kept from the stock sender */
static int rt_out(unsigned src, unsigned len, const unsigned char *m) {
    switch ((unsigned)OUTV(src) & 3u) {
    case 0: return 1;
    case 1: rt_din(len, m); return 1;
    case 2: rt_usb(len, m); return 1;
    default: return 0;
    }
}

/* A note-on for MIDI track t (routed: TRKS(t) not 0): plays its audio tracks. */
static void rt_on_note(unsigned t, unsigned ch, unsigned p) {
    unsigned mask = (unsigned)TRKS(t) & 255u, idx = ch * 128u + p;
    if (rt_on[idx])                                                     /* the same note again */
        for (unsigned k = 0; k < 8; k++) if (rt_on[idx] >> k & 1) rt_stop(k, idx);
    if (MODE(t) == 0) {
        for (unsigned k = 0; k < 8; k++) if (mask >> k & 1) rt_play(k, p, ch, t);
    } else {                             /* LINK: the first routed track with a free voice, else the oldest */
        unsigned best = 8, age = 0xffffffffu;
        for (unsigned k = 0; k < 8 && best == 8; k++)
            if ((mask >> k & 1) && rt_held[k] < (rt_multi(k) ? 8u : 1u)) best = k;
        if (best == 8)
            for (unsigned k = 0; k < 8; k++)
                if ((mask >> k & 1) && rt_age[k] < age) { age = rt_age[k]; best = k; }
        if (best < 8) rt_play(best, p, ch, t);
    }
}

/* A note-off (or note-on velocity 0) on (ch, p): every audio track it plays stops. -> its source MIDI
 * track, or -1 when it plays none. */
static int rt_off_note(unsigned ch, unsigned p) {
    unsigned idx = ch * 128u + p, on = rt_on[idx];
    if (!on) return -1;
    for (unsigned k = 0; k < 8; k++) if (on >> k & 1) rt_stop(k, idx);
    return rt_osrc[idx];
}

/* m = (status, note, velocity); ret = the producer's return address (the sequencer's two note-on
 * sites and the live note-on); t = its MIDI track. 1: the stock sender doesn't send it. */
int rt_route(unsigned ret, unsigned t, unsigned len, const unsigned char *m) {
    if (len != 3) return 0;
    unsigned st = m[0] & 0xf0u, ch = m[0] & 15u, p = m[1] & 127u;
    if (st == 0x90u && m[2]) {
        if ((ret != 0x4009fbb2u && ret != 0x4009fcfau && ret != 0x4009ea9au) || t > 7) return 0;
        if (!((unsigned)TRKS(t) & 255u)) return 0;
        rt_on_note(t, ch, p);
        return rt_out(t, len, m);
    }
    if (st == 0x80u || st == 0x90u) {
        int src = rt_off_note(ch, p);
        if (src < 0) return 0;
        return rt_out((unsigned)src, len, m);
    }
    return 0;
}

/* MIDI IN (OctaZach 220): a note from outside on a MIDI track's CHAN -- or on the auto channel in MIDI
 * mode, for the active MIDI track -- plays that track's routed audio tracks, as its own notes do. Called
 * at the entry of stock's note-on (0x4000e018) and note-off (0x4000db98) with the message; stock then
 * goes on as before (the thru to MIDI OUT, live recording). Runs in the MIDI task, as stock's own
 * chromatic note-in does. MIDI SETUP's CHAN: Part +0x8f262 + 36 t, 0 off, else channel + 1. */
/* SUSTAIN (OctaZach ZE): CC 64 from MIDI IN, per channel. Held down, a routed note's note-off from that
 * channel waits (rt_sush, a bit a note); let up, the waiting ones end. A key played again while it waits
 * plays as a new note and is no longer waiting (its own note-off will end it). The sequencer's own notes
 * (rt_route) don't wait. */
unsigned char rt_sus[16];
unsigned rt_sush[16][4];
void rt_cc_in(const unsigned char *m) {
    unsigned ch = m[0] & 15u;
    if ((m[0] & 0xf0u) != 0xb0u || m[1] != 64u) return;
    if (m[2] >= 64u) { rt_sus[ch] = 1; return; }
    if (!rt_sus[ch]) return;
    rt_sus[ch] = 0;
    for (unsigned w = 0; w < 4; w++) {
        unsigned b = rt_sush[ch][w];
        rt_sush[ch][w] = 0;
        for (unsigned i = 0; b; i++, b >>= 1) if (b & 1u) rt_off_note(ch, w * 32u + i);
    }
}

void rt_midi_in(const unsigned char *m) {
    unsigned st = m[0] & 0xf0u, ch = m[0] & 15u, p = m[1] & 127u;
    if (st != 0x90u && st != 0x80u) return;
    if (st == 0x80u || !m[2]) {
        if (rt_sus[ch]) { if (rt_on[ch * 128u + p]) rt_sush[ch][p >> 5] |= 1u << (p & 31u); return; }   /* ZE */
        rt_off_note(ch, p);
        return;
    }
    rt_sush[ch][p >> 5] &= ~(1u << (p & 31u));                         /* ZE: played again: no longer waiting */
    unsigned part = PART(), act = 8;
    if (U32(0x80000012u) && U8(0x80000047u) == ch) act = U8(0x80000000u) & 7u;
    for (unsigned t = 0; t < 8; t++) {
        if (t != act && U8(part + 0x8f262u + 36u * t) != ch + 1u) continue;
        if (INV(t) && ((unsigned)TRKS(t) & 255u)) rt_on_note(t, ch, p);
    }
}

/* After stock rebuilt its channel -> listener map (0x40001854: 0x46c7febe, a long a channel, bits 0-7
 * the audio tracks on it, 8 the auto channel) in its MIDI IN note-on and note-off: a channel an IN
 * MIDI track takes is no audio track's and not the auto one for that note, so stock passes it on as a
 * MIDI track's note only (no track trigs 36-43, no mutes 48-55, no chromatic 72-96 doubling ours). */
void rt_map_fix(void) {
    unsigned part = PART();
    for (unsigned t = 0; t < 8; t++) {
        unsigned c = U8(part + 0x8f262u + 36u * t);
        if (!c || c > 16 || !INV(t) || !((unsigned)TRKS(t) & 255u)) continue;
        volatile unsigned *e = (volatile unsigned *)(0x46c7febeu + 4u * (c - 1u));
        *e &= ~0x1ffu;
    }
}

/* ---- NOTE SETUP: the routing map in the left box (window x = screen x - 7, y = 63 - screen row) */
#define FILL ((void (*)(void *, int, int, int, int, int))0x40012254u)
#define TEXT ((void (*)(const void *, void *, int, int, int, int, const char *, const char *, const char *))0x40013904u)
static void *rt_fb;
static void box(int x0, int top, int x1, int bot, int c) { FILL(rt_fb, x0 - 7, 63 - bot, x1 - 7, 63 - top, c); }
static void digit(int d, int x, int top, int inv) {
    static char s[2];
    s[0] = (char)('0' + d); s[1] = 0;
    TEXT((const void *)0x400ba876u, rt_fb, x - 7, 63 - (top + 4), 0, inv, s, "%s", s);
}

void rt_map(void *fb) {
    rt_fb = fb;
    box(68, 57, 70, 57, 1);                                             /* D's box holds two: MODE, IN */
    box(69, 58, 69, 58, 1);
    unsigned cx = rt_cx & 7u, cy = rt_cy & 7u;
    box(17 + 5 * (int)cx, 12, 21 + 5 * (int)cx, 58, 1);                /* the cursor's MIDI track */
    for (unsigned j = 0; j < 8; j++) {
        int top = 12 + 6 * (int)j;
        if (j == cy) { box(11, top - 1, 15, top + 5, 1); digit((int)j + 1, 12, top, 1); }
        else digit((int)j + 1, 12, top, 0);
        for (unsigned i = 0; i < 8; i++) {
            int x = 18 + 5 * (int)i, y = top + 1, c = i == cx ? 0 : 1;
            if ((unsigned)TRKS(i) >> j & 1) box(x, y, x + 2, y + 2, c);
            else box(x + 1, y + 1, x + 1, y + 1, c);
        }
    }
}

/* key handlers' work: 1 = redraw */
int rt_key(unsigned key) {
    switch (key) {
    case 0x33: if (rt_cy > 0) rt_cy--; return 1;                       /* UP */
    case 0x20: if (rt_cy < 7) rt_cy++; return 1;                       /* DOWN */
    case 0x34: if (rt_cx > 0) rt_cx--; return 1;                       /* LEFT */
    case 0x21: if (rt_cx < 7) rt_cx++; return 1;                       /* RIGHT */
    }
    return 0;
}

/* YES: 1 = handled (a cell toggled); 0 = a CHAN/BANK/PROG/SBNK edit is waiting: the stock YES */
int rt_yes(void) {
    unsigned t = U8(0x80000000u) & 7u;
    unsigned a = PART() + 586338u + 36u * t;
    static const unsigned char ks[4] = {0, 1, 2, 4};
    for (unsigned i = 0; i < 4; i++)
        if ((U32(0x460d5cb4u + 4u * ks[i]) & 255u) != U8(a + ks[i])) return 0;
    unsigned cx = rt_cx & 7u, bit = 1u << (rt_cy & 7u);
    unsigned v = (unsigned)TRKS(cx) & 255u;
    if (v & bit) {                                                      /* unrouted: its notes end */
        unsigned k = rt_cy & 7u;
        for (unsigned idx = 0; idx < 16 * 128; idx++)
            if ((rt_on[idx] >> k & 1) && rt_osrc[idx] == cx) rt_stop(k, idx);
    }
    TRKS(cx) = (int)(v ^ bit);
    return 1;
}

/* D (MODE) and F (OUT) turned by n choices, for the cursor's MIDI track */
unsigned char rt_inview;                                       /* 1: knob D shows IN (D pushed) */

static void rt_label(void) {
    static const char mode[6] = "MODE", in[6] = "IN";
    const char *l = rt_inview ? in : mode;
    for (unsigned i = 0; i < 6; i++) U8(LABEL_D + i) = (unsigned char)l[i];
}

void rt_view_reset(void) { rt_inview = 0; rt_label(); }

void rt_knob(unsigned knob, int n) {
    unsigned cx = rt_cx & 7u;
    if (knob == 3) {
        if (rt_inview) { int v = INV(cx) + n; INV(cx) = v < 0 ? 0 : v > 1 ? 1 : v; }
        else { int v = MODE(cx) + n; MODE(cx) = v < 0 ? 0 : v > 1 ? 1 : v; }
    }
    else { int v = OUTV(cx) + n; OUTV(cx) = v < 0 ? 0 : v > 3 ? 3 : v; }
}

/* D pushed (222): its box shows the other of MODE / IN. */
void rt_dpush(void) { rt_inview ^= 1u; rt_label(); }

int rt_value(unsigned knob) { return knob == 3 ? (rt_inview ? INV(rt_cx & 7u) : MODE(rt_cx & 7u)) : OUTV(rt_cx & 7u); }

/* ---- CONTROLLER LINK (OctaZach 225): the audio page in view, told over USB for a controller bridge
 * (Novation-SL-MKIII-Hacks' ot-mirror). Called at the main view's draw (MULTI's mu_amp_draw, weak):
 * when the UI track, its page, the page's descriptor or its labels change, one SysEx on USB only:
 *   F0 7D 4F 5A 01 <track 0-7> <page 0-4> <machine 0-5> 6 x <label, 5 chars> 6 x <value> F7
 * 0x7D is the non-commercial manufacturer ID. Page 0 PLAYBACK, 1 LFO, 2 AMP, 3 FX1, 4 FX2 (the main
 * view's page, 0x460d1684); the page's descriptor from 0x40031f28 (the knob handler's), labels at +0x16,
 * 6 bytes each; values from the live lane 0x80000810 + 72 t + 6 page + k (locks as they sound). */
unsigned rt_cl_key, rt_cl_sum;                 /* boot zeroed (boot_mutable); key 0 = nothing sent */
unsigned char rt_cl_msg[45];
void rt_ctl_poll(void) {
    if (U32(0x80000012u)) return;                                       /* MIDI mode: audio pages only */
    unsigned t = U8(0x100b14ccu) & 7u, pg = U32(0x460d1684u);
    if (pg > 4u) return;
    const unsigned char *d = (const unsigned char *)((unsigned (*)(void))0x40031f28u)();   /* in d0 (stock) */
    if (!d) return;
    unsigned mach = U8(PART() + 0x8eda2u + t) & 7u, sum = (unsigned)d;
    for (unsigned i = 0; i < 36; i++) sum = sum * 31u + d[0x16 + i];
    unsigned key = 1u + (t | pg << 3 | mach << 6);
    if (key == rt_cl_key && sum == rt_cl_sum) return;
    rt_cl_key = key; rt_cl_sum = sum;
    unsigned char *m = rt_cl_msg;
    unsigned n = 0;
    m[n++] = 0xf0; m[n++] = 0x7d; m[n++] = 0x4f; m[n++] = 0x5a; m[n++] = 0x01;
    m[n++] = (unsigned char)t; m[n++] = (unsigned char)pg; m[n++] = (unsigned char)mach;
    for (unsigned k = 0; k < 6; k++)
        for (unsigned i = 0; i < 5; i++) {
            unsigned c = d[0x16 + 6 * k + i];
            m[n++] = (unsigned char)(c >= 32 && c < 127 ? c : 32);
        }
    for (unsigned k = 0; k < 6; k++) m[n++] = (unsigned char)(U8(0x80000810u + 72u * t + 6u * pg + k) & 127u);
    m[n++] = 0xf7;
    rt_usb(n, m);
}
