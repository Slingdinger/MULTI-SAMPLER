| MULTI (OctaZach 208): a one-track eight-voice multisampler, forked from repeat98's POLY MACHINE
| (octamad poly-machine 887a237, image 94; MIT): seven extension voices where POLY had three, the
| extensions mixed one at a time through one scratch buffer, a fast path for a voice at the primary's
| rate (no interpolation: a multisample's own note), and the multisample itself (mu.c: a track whose
| sample is named with a note plays the nearest-note slot of the run sharing its name). POLY's own
| description follows.
|
| POLY MACHINE -- four independent untimestretched playback positions per
| audio track.  The stock voice is always the newest voice.  Immediately
| before stock retriggers it, the active old state is copied into one of
| three rotating extension records.  The stock renderer then renders the
| primary and extension records into one track buffer, before the normal
| per-track FX chain.
|
| Each voice keeps the pitch it was triggered with: the stock renderer only
| fetches raw source frames and the DSP resamples the track by the primary's
| increment, so extensions are resampled here to the primary's source rate
| (.render_ext).  Chromatic presses -- panel keys and MIDI notes alike -- are
| queued so a chord is not collapsed into stock's one-command mailbox, and
| releases address the voice that owns the key.  RATE, sample selection and
| p-locks remain track-wide.
        .text
        .global mu_call
        .global mu_config_type
        .global mu_live_type
        .global mu_stop_voice
        .global mu_voice_trigger
        .global mu_machine_name
        .global mu_src_names
        .global mu_octave_button
        .global mu_sample_ui_init
        .global mu_sample_ui_left
        .global mu_sample_ui_right
        .global mu_src_cursor_scroll
        .global mu_src_cursor_draw
        .global mu_src_cursor_record
        .global mu_src_cursor_updown_old
        .global mu_src_cursor_updown_new
        .global mu_src_cursor_right
        .global mu_src_cursor_commit_list
        .global mu_src_cursor_slot_yes
        .global mu_src_cursor_slot_lookup
        .global mu_config_tstr
        .global mu_increment_shift
        .global mu_chromatic_key
        .global mu_chord_dequeue
        .global mu_midi_note_on
        .global mu_midi_note_off
        .global mu_release_held
        .global mu_kbd_fill
        .global mu_kbd_next
        .global mu_release_note,mu_relpend
        .global voice_pointer
        .global mu_voice_selector
        .global mu_extra_voices
        .global mu_scratch
        .global mu_next
        .global mu_press, mu_release
        .weak   rt_locks

| C ABI wrappers for MIDI ROUTING (mu.c's mu_note): (track, owner).
mu_press:
        move.l  8(%sp),-(%sp)            | X1: the note's velocity kept for its owner (mf.c)
        move.l  8(%sp),-(%sp)
        jsr     mf_note_vel
        addq.l  #8,%sp
        move.l  4(%sp),%d0
        move.l  8(%sp),%d1
        bra.w   mu_press_key
mu_release:
        move.l  4(%sp),%d0
        move.l  8(%sp),%d1
        bra.w   mu_release_key

        .equ    VOICES, 0x800049d8
        .equ    STATES, 0x80004898
        .equ    LANES,  0x80000510
        .equ    BANK_PTR, 0x46c82456
        .equ    PART_INDEX, 0x100b14cf
        .equ    PART_STRIDE, 6322
        .equ    PART_MACHINE_OFF, 0x8eda2
        .equ    POLY_TYPE, 5
        .equ    RENDER, 0x40007960
        .equ    CONTINUE_CALLER, 0x400041cc
        .equ    CONTINUE_CONFIG_TYPE, 0x4000c0de
        .equ    CONTINUE_STOP, 0x40006828
        .equ    STOCK_STOP, 0x40006820
        .equ    CONTINUE_POINTER, 0x4000798a
        .equ    CONTINUE_TRIGGER, 0x4000f458
        .equ    CONTINUE_LIVE_TYPE, 0x4000bff0
        .equ    CONTINUE_NAME, 0x400334de
        .equ    CONTINUE_SRC_MACHINE_NAME, 0x4003c95a
        .equ    CONTINUE_OCTAVE_BUTTON, 0x40045920
        .equ    CONTINUE_SAMPLE_UI_INIT, 0x400788d6
        .equ    CONTINUE_SAMPLE_UI_LEFT, 0x40078956
        .equ    CONTINUE_SAMPLE_UI_RIGHT, 0x4007910a
        .equ    SAMPLE_UI_MACHINE, 0x460e738e
        .equ    SAMPLE_UI_PANE, 0x460e739a
        .equ    SRC_CURSOR, 0x460d5c30
        .equ    CONTINUE_CHROMATIC_KEY, 0x4004fb9c
        .equ    CONTINUE_CHORD_DEQUEUE, 0x4000b7c6
        .equ    PENDING_COMMANDS, 0x46c80354
        .equ    LIVE_LOCKS, 0x46c7dfda
        .equ    MIDI_GATES, 0x46c7fb08
        .equ    CONTINUE_MIDI_ON, 0x4000e74e
        .equ    MIDI_ON_HELD, 0x4000e75a
        .equ    MIDI_OFF_MATCH, 0x4000dfdc
        .equ    MIDI_OFF_NEXT, 0x4000dff8
| A voice's owning key: a panel chromatic key 0..135, or MIDI_KEY + note for
| a MIDI note (72..96 reach the chromatic path, so 0xc8..0xe0); 0xff = none.
        .equ    MIDI_KEY, 0x80
        .equ    PANEL_KEYS, 136
        .equ    VOICE_SIZE, 168
        .equ    EXTRA_PER_TRACK, 7
        .equ    EXTRA_TRACK_SIZE, 1176
        .equ    STATE_SIZE, 40
        .equ    MAX_SOURCE_FRAMES, 64
        .equ    FETCH_FRAMES, 96            | >= 16 * 4.0 + a ratio's slack

| Q9 timing build: DTCN0 (11.2896 MHz) around each phase of mu_call, summed in mt_acc (mflt.c) and
| shown a second at a time on the AMP page's F cell. Each keeps every register; TEND changes the CCR.
        .equ    DTCN0, 0xfc07000c
| S1: timed only while the AMP page's F cell shows a phase (mt_on, mflt.c / mf.c).
| ZL: the probes' bodies are out of line (subsection 2, past the render code and its debug blocks; the
| rest of the file is subsection 3): with the timers off a probe is a test and a branch not taken. Inline,
| each was a forward branch taken around its body (the core predicts a forward branch not taken) and its
| bytes sat in the render's instruction-cache lines, 63 of them on a voice's path. ZN: the port's debug
| blocks (mu_touch, mu_dbg) are out of line too, in subsection 1. A probe inside one must push to another
| subsection: pushed to its own, its body lands between its branch and its return label (a loop).
        .macro  TBEG slot
        tst.b   mt_on
        bne.w   .Lpb\@
.Lpr\@:
        .pushsection .text,2
.Lpb\@: move.l  %d0,-(%sp)
        move.l  (DTCN0).l,%d0
        move.l  %d0,mt_ts+4*\slot
        move.l  (%sp)+,%d0
        bra.w   .Lpr\@
        .popsection
        .endm
        .macro  TEND slot
        tst.b   mt_on
        bne.w   .Lpb\@
.Lpr\@:
        .pushsection .text,2
.Lpb\@: move.l  %d0,-(%sp)
        move.l  (DTCN0).l,%d0
        sub.l   mt_ts+4*\slot,%d0
        add.l   %d0,mt_acc+4*\slot
        move.l  (%sp)+,%d0
        bra.w   .Lpr\@
        .popsection
        .endm

| S6: a second bank of sixteen, over the parts of an extension's chunk (mp_acc / mp_show, mflt.c; the
| same switch). 0 the envelope step and its glue, 1 .render_ext's entry to the ratio, 2 the ratio's
| multiply, 3 to the fetch, 4 .fetch's settings and checks, 5 the address (kept, or stock's map), 6 the
| copy, 7 the fetch's end, 8 the fused and mono decisions, 9 the interpolate / mix loop, 10 the carry,
| 11 / 12 a read of every line of the voice's record, twice (mu_touch 1), 13 the extension's mflt_run,
| 14 mu_call's start to the primary's render, 15 the declick and mflt_end.
        .macro  PBEG slot
        tst.b   mt_on
        bne.w   .Lpb\@
.Lpr\@:
        .pushsection .text,2
.Lpb\@: move.l  %d0,-(%sp)
        move.l  (DTCN0).l,%d0
        move.l  %d0,mp_ts+4*\slot
        move.l  (%sp)+,%d0
        bra.w   .Lpr\@
        .popsection
        .endm
        .macro  PEND slot
        tst.b   mt_on
        bne.w   .Lpb\@
.Lpr\@:
        .pushsection .text,2
.Lpb\@: move.l  %d0,-(%sp)
        move.l  (DTCN0).l,%d0
        sub.l   mp_ts+4*\slot,%d0
        add.l   %d0,mp_acc+4*\slot
        move.l  (%sp)+,%d0
        bra.w   .Lpr\@
        .popsection
        .endm

| MULTI ADSR (222). Detour 0x4004d948 (8 bytes: `link.w %fp,#-152` ; `movem.l %d2-%d7/%a2-%a5,(%sp)`), the
| main view's draw (its page knobs at 0x4004e5..): the AMP page's labels as the active track's machine
| wants them (mu_amp_ui, mu.c).
        .global mu_amp_draw,mu_dsp_hook
        .weak   rt_ctl_poll
mu_amp_draw:
        jsr     mu_amp_ui
        jsr     mf_ui                     | MULTI FOLDERS (234): the PLAYBACK page's E = SET, F blank
        lea     rt_ctl_poll,%a0           | MIDI ROUTING's controller link (225), weak
        cmpa.l  #0,%a0
        beq.s   1f
        jsr     (%a0)
1:
        link.w  %fp,#-152
        movem.l %d2-%d7/%a2-%a5,(%sp)
        jmp     (0x4004d950).l

| MULTI (236): Detour 0x40004c70 (6 bytes: `mvs.b (%a5),%d1` `moveq #3,%d0` `and.l %d1,%d0`), the
| per-frame DSP record writer (track d4; (a5) its trigger flags, cleared further on). A trigger sets
| the record's retrigger bits (+0x3c bit 7, and 0x10 with a DSP position preset), and the DSP
| restarts the track's stream: on a MULTI track that stream still carries the notes ringing on
| in the extension voices, which jumped (2 samples) or got a decaying step at every new note -- the
| clicks with overlapping notes (port, 20 Nov 2026). MULTI's stream is continuous, so its tracks
| never signal a retrigger; the voices start in the ColdFire's own mix.
        .global mu_dsp_retrig
mu_dsp_retrig:
        move.l  %d4,%d0
        bsr.w   mu_is_track               | d0/d1/a0 scratch
        tst.l   %d0
        bne.s   1f
        mvs.b   (%a5),%d1                 | displaced
        moveq   #3,%d0
        and.l   %d1,%d0
        jmp     (0x40004c76).l
| 250: a MULTI track retriggers the DSP when its note starts with no voice ringing (mu_env_st all 0):
| the FX envelopes (FILTER's ENV ...) start at a note played from silence, and a note over ringing
| ones (legato, chords) keeps the stream going -- no click (236). Before, never: the FX envelopes
| never fired on MULTI (Zach, 22 Nov 2026).
1:      mvs.b   (%a5),%d1                 | this frame's trigger flags
        moveq   #3,%d0
        and.l   %d1,%d0
        beq.s   3f
        move.l  %d4,%d0                   | a trigger: every envelope of the track idle before it?
        lsl.l   #3,%d0                    | (the writer runs before the voice trigger: mu_env_st is
        lea     mu_env_st,%a0             | the state before this note)
        adda.l  %d0,%a0
        moveq   #7,%d0
2:      tst.b   (%a0)+
        bne.s   3f                        | a voice rings: no retrigger
        subq.l  #1,%d0
        bpl.s   2b
        moveq   #3,%d0                    | from silence: stock's retrigger
        and.l   %d1,%d0
        jmp     (0x40004c76).l
3:      moveq   #0,%d1                    | MULTI: no DSP retrigger (Z set: the no-trigger path)
        moveq   #0,%d0
        jmp     (0x40004c76).l

| Detour 0x4000cb9a (6 bytes: `move.l #0x80001658,%d3`), the frame builder just after its copy of the
| tracks' parameter records (ping offset at 106(sp)): a MULTI track's record has no DSP envelope
| (mu_dsp_amp, mu.c).
mu_dsp_hook:
        lea     -16(%sp),%sp
        movem.l %d0-%d1/%a0-%a1,(%sp)
| S9: the current Part's index is read here, once a frame, and kept (mu_pidx). It lives in the settings
| memory at 0x100b14cf (CS1, not cached), and MULTI read it four times a frame: mu_is_track at every
| mu_call, mflt_fill, mu_dsp_amp and mflt_dsp. On Zach's unit (27 Nov 2026) each code path with one such
| read in it ran 5-10 us longer than its instructions account for. mu_pcs1 0 reads it every time.
        move.b  (PART_INDEX).l,%d0
        move.b  %d0,mu_pidx
        move.l  122(%sp),-(%sp)
        jsr     mu_dsp_amp
        addq.l  #4,%sp
        move.l  122(%sp),-(%sp)           | MULTIFILTER (253): the DSP's FILTER held open
        jsr     mflt_dsp
        addq.l  #4,%sp
        movem.l (%sp),%d0-%d1/%a0-%a1
        lea     16(%sp),%sp
        move.l  #0x80001658,%d3
        jmp     (0x4000cba0).l

| d0 = track -> d0 = 1 when the current Part stores raw machine type 5.
| d1/a0 are scratch; all other registers are preserved.
mu_is_track:
        cmpi.l  #7,%d0
        bhi.s   .pit_no
        move.l  %d0,%d1
        movea.l (BANK_PTR).l,%a0
        moveq   #0,%d0
        tst.b   mu_pcs1                   | S9: the index mu_dsp_hook read this frame
        beq.s   1f
        move.b  mu_pidx,%d0
        bra.s   2f
1:      move.b  (PART_INDEX).l,%d0
2:
        move.l  %d2,-(%sp)
        move.l  #PART_STRIDE,%d2
        mulu.l  %d2,%d0
        move.l  (%sp)+,%d2
        adda.l  %d0,%a0
        adda.l  %d1,%a0
        adda.l  #PART_MACHINE_OFF,%a0
        moveq   #POLY_TYPE,%d0
        cmp.b   (%a0),%d0
        seq     %d0
        andi.l  #1,%d0
        rts
.pit_no:
        moveq   #0,%d0
        rts

| Detour at 0x4000bfe8, immediately after stock publishes the stored machine
| byte to its per-ping operational mirror.  Preserve raw type 5 in the Part
| for UI/persistence, but expose FLEX (1) to the stock builder and common
| voice initializer.  Those paths otherwise reject type 5 and clear playback.
mu_live_type:
        .word   0x7332,0x2800             | displaced mvs.b (a2,d2.l),d1
        cmpi.l  #POLY_TYPE,%d1
        bne.s   .plt_done
        moveq   #1,%d1
        move.b  %d1,(%a2,%d2.l)
.plt_done:
        moveq   #7,%d0                    | displaced instruction
        and.l   %d1,%d0                   | stock builder-table index mask
        jmp     (CONTINUE_LIVE_TYPE).l

| The Part retains raw type 5, but this routine walks machine-specific
| configuration arrays (sample-slot assignment, SRC setup, and attributes).
| Normalize its local machine index to FLEX so POLY consumes the same layout.
| Without this, type 5 indexes past the five stock rows and turns track N into
| sample slot N+1 after a project load.
mu_config_type:
        .word   0x7130,0x0800             | displaced mvs.b (a0,d0.l),d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   .pct_done
        moveq   #1,%d0
.pct_done:
        movea.l %d0,%a5                   | displaced instructions
        add.l   %d0,%d0
        jmp     (CONTINUE_CONFIG_TYPE).l

| Detour at 0x4000c140, right after the config walk copied the six SRC SETUP
| bytes (LOOP SLIC LEN RATE TSTR TSNS) to 0x80000830 + 72*track, from where
| every ping copies them to lane bytes 24..29.  POLY renders its extension
| voices untimestretched only, and the render hook fell back to one voice
| whenever lane TSTR (byte 28) was non-zero -- which the stock default AUTO
| is, so a new POLY track played mono.  Force the live TSTR to OFF for POLY;
| the Part keeps whatever the user set.
| S4: the live LOOP setting is 0 OFF, 1 AUTO, 2 ON, 3 PIPO. The stock render makes the voice's loop mode
| (+23) from it at every call (0x4000771a .. 0x4000778e): 0 -> 0; 2, 3 -> 1, 2; and AUTO -> the sample's
| own loop attribute (its settings +292: the audio editor's LOOP MODE), 0 for a file nobody set it on.
| 245 wrote 1 here for a single cycle, meaning ON: a cycle with no attribute of its own (MULTI's CYC
| copies) played once and stopped whenever that 1 was what the render read (Zach's unit, 27 Nov 2026:
| every note on S3, which held the 1 in place; the first note after power-up before it). The port's
| fixtures carry LOOPMODE=1 on their sample, so AUTO looped there.
        .equ    LOOP_ON, 2
mu_config_tstr:
        move.l  %d0,-(%sp)                | Z10: the walk's first entry in a frame, and its count (mflt.c mu_cw_t)
        move.l  vx_t0,%d0
        cmp.l   mu_cw_f,%d0
        beq.s   1f
        move.l  %d0,mu_cw_f
        move.l  (0xfc07c00c).l,%d0
        move.l  %d0,mu_cw_t
        clr.l   mu_cw_n
1:      addq.l  #1,mu_cw_n
        move.l  (%sp)+,%d0
        move.l  114(%sp),%d2              | displaced: track
        move.l  %d2,%d0
        bsr.w   mu_is_track             | d1/a0 scratch, a0 reloaded below
        tst.l   %d0
        beq.s   .pcts_done
        move.l  %d2,%d0
        moveq   #72,%d1
        mulu.l  %d1,%d0
        lea     (0x80000834).l,%a0
        clr.b   (%a0,%d0.l)               | TSTR OFF in the live config
        clr.b   -3(%a0,%d0.l)             | 252: SLIC OFF, LEN mode OFF (the whole sample) and RATE
        clr.b   -2(%a0,%d0.l)             | mode PTCH: SETUP's SLIC, LEN and RATE are blank on MULTI
        clr.b   -1(%a0,%d0.l)
        moveq   #1,%d1                    | 252: AMP SETUP held at its defaults on MULTI (blank there):
        move.b  %d1,8(%a0,%d0.l)          | AMP RTRG
        move.b  %d1,9(%a0,%d0.l)          | SYNC ON
        clr.b   10(%a0,%d0.l)             | ATCK LIN
        clr.b   11(%a0,%d0.l)             | FX1 ANLG
        clr.b   12(%a0,%d0.l)             | FX2 ANLG
        lea     -12(%sp),%sp              | 245: a single cycle loops (LOOP ON, 4 bytes before TSTR)
        movem.l %d0-%d1/%a0,(%sp)
        move.l  %d2,-(%sp)
        jsr     mf_is_sc
        addq.l  #4,%sp
        tst.l   %d0
        movem.l (%sp),%d0-%d1/%a0
        lea     12(%sp),%sp
        beq.s   1f
        moveq   #LOOP_ON,%d1
        move.b  %d1,-4(%a0,%d0.l)
1:      lea     -12(%sp),%sp              | Y0: MULTIWAV, a sample with slices is layered (mf.c mw_config):
        movem.l %d0-%d1/%a0,(%sp)         | SLIC on, each note's layer a STRT lock (.arm_key)
        move.l  %d2,-(%sp)
        jsr     mw_config
        addq.l  #4,%sp
        tst.l   %d0
        movem.l (%sp),%d0-%d1/%a0
        lea     12(%sp),%sp
        beq.s   .pcts_done
        moveq   #1,%d1
        move.b  %d1,-3(%a0,%d0.l)         | SLIC ON
.pcts_done:
        lsl.l   #3,%d2                    | displaced
        jmp     (0x4000c146).l

| Y0: MULTIWAV. 0x4000d3ae, the packer, after `movel %d1,0x800062a8` (the frame's page records, which every voice
| start of the frame reads): a layered track's record gets SLIC on (mf.c mw_frame), as DRUMMER's dr_frame does.
| The live config's SLIC (mu_config_tstr) reaches the record only at a config walk: the first note of a set
| played its slice, every later one STRT as a fraction of the whole file. Displaced: movel #32,%macsr.
        .global mw_frame_stub
mw_frame_stub:
        lea     -16(%sp),%sp
        movem.l %d0-%d1/%a0-%a1,(%sp)
        jsr     mw_frame
        movem.l (%sp),%d0-%d1/%a0-%a1
        lea     16(%sp),%sp
        move.l  #32,%macsr
        jmp     (0x4000d3b4).l

| 253: the LEVEL handler's entry (0x4004eb24, the encoder table's encoder 6 via STEP VIEW's sg_lvl):
| on a MULTI track's AMP page the turn is ATK's (mf_lvl_take, mf.c), else the stock's track level.
        .global mu_lvl
mu_lvl:
        move.l  8(%sp),-(%sp)             | the delta
        move.l  8(%sp),-(%sp)             | the encoder
        jsr     mf_lvl_take
        addq.l  #8,%sp
        tst.l   %d0
        beq.s   1f
        rts
1:      lea     -16(%sp),%sp              | displaced
        movem.l %d2-%d5,(%sp)
        jmp     (0x4004eb2c).l

| 260: stock's encoder dispatch (0x40031944: encoder, detents) -- D / E showing HPQ / LPQ on
| MULTIFILTER's page turn the Q (mf_q_turn) -- and stock's key handler (0x40031734: code, down) --
| a click on D / E toggles which one shows (mf_q_key, never taking the key).
        .global mu_qturn, mu_qkey
mu_qturn:
        move.l  8(%sp),-(%sp)
        move.l  8(%sp),-(%sp)
        jsr     mf_q_turn
        addq.l  #8,%sp
        tst.l   %d0
        beq.s   1f
        rts
1:      move.l  %a2,-(%sp)                | displaced
        move.l  8(%sp),%d1
        jmp     (0x4003194a).l
mu_qkey:
        move.l  8(%sp),-(%sp)
        move.l  8(%sp),-(%sp)
        jsr     mf_q_key
        addq.l  #8,%sp
        lea     -16(%sp),%sp              | displaced
        movem.l %d2-%d4/%a2,(%sp)
        jmp     (0x4003173c).l

| Detour at 0x40004100, where the increment builder recomputes a track's
| increment (only on a retrigger or a pitch change; otherwise it reuses
| STATES+36).  This is the ratio the DSP resamples the track with and the
| rate its source frames are fetched at, so a POLY key's octave shift must
| land HERE; applied anywhere later it reaches neither.  Capped below 4.0:
| the caller masks a chunk's source frames with 63, so 16 samples at 4.0
| would wrap to zero -- octaves beyond the cap are dropped.
        .equ    INCREMENT_CAP, 0x0fc00000
        .equ    UNITY_INC, 0x04000000       | Q26 1.0
        .equ    PRIM_FLAT, 56               | the primaries' resampler state: flat index 56 + track
mu_increment_shift:
        .word   0xa1c0                    | displaced movclr.l %acc0,%d0
        asr.l   %d6,%d0                   | displaced
        lea     -12(%sp),%sp
        movem.l %d0-%d1/%a0,(%sp)
        move.l  64(%sp),%d0               | track (builder arg at 52)
        bsr.w   mu_is_track
        tst.l   %d0
        beq.s   .pis_done
        move.l  64(%sp),%d1
        lea     mu_primary_shift(%pc),%a0
        mvs.b   (%a0,%d1.l),%d1
        move.l  (%sp),%d0
        tst.l   %d1
        beq.s   .pis_cap
        bmi.s   .pis_down
.pis_up:
        cmpi.l  #INCREMENT_CAP/2,%d0
        bcc.s   .pis_cap
        add.l   %d0,%d0
        subq.l  #1,%d1
        bne.s   .pis_up
        bra.s   .pis_cap
.pis_down:
        lsr.l   #1,%d0
        addq.l  #1,%d1
        bne.s   .pis_down
.pis_cap:
        cmpi.l  #INCREMENT_CAP,%d0
        bcs.s   .pis_store
        lsr.l   #1,%d0
        bra.s   .pis_cap
.pis_store:
| R7: the note's increment stays with MULTI (mu_true_inc) and the track itself runs at 1.0: 16 source
| frames a chunk and no resampling in the DSP, whatever is played. MULTI pitches every voice itself,
| the primary included (.render_prim), so a voice costs the same at any pitch. Before, the track ran
| at the newest note's increment and every voice was resampled to that rate first: a chord under a
| high note cost each of its voices that note's ratio in frames (5 notes under a note 14 semitones
| over the sample: the work of 8 at the sample's pitch).
        move.l  64(%sp),%d1
        lea     mu_true_inc(%pc),%a0
        move.l  %d0,(%a0,%d1.l*4)
        tst.b   mu_unity
        beq.s   1f
        move.l  #UNITY_INC,%d0
1:      move.l  %d0,(%sp)
.pis_done:
        movem.l (%sp),%d0-%d1/%a0
        lea     12(%sp),%sp
        move.l  %d0,36(%a3)               | displaced
        jmp     (0x40004108).l

| Stock's stop helper addresses only the primary voice by track. During an
| extension render, redirect that operation to the selected extension and do
| not clear the track's shared increment state. Selector zero is exactly stock.
mu_stop_voice:
        move.l  mu_voice_selector(%pc),%d0
        beq.s   .psv_stock
        move.l  4(%sp),%d1
        cmpi.l  #7,%d1
        bhi.s   .psv_stock
        subq.l  #1,%d0
        move.l  %d1,%a0
        lsl.l   #3,%d1
        sub.l   %a0,%d1                   | track * 7
        add.l   %d0,%d1                   | plus extension slot
        move.l  #VOICE_SIZE,%d0
        mulu.l  %d0,%d1
        lea     mu_extra_voices(%pc),%a0
        clr.b   (%a0,%d1.l)
        rts
.psv_stock:
        move.l  %a2,-(%sp)                | displaced prologue
        move.l  %d2,-(%sp)
        move.l  12(%sp),%d1
        jmp     (CONTINUE_STOP).l

| Detour at 0x4000f450, the shared sample-machine voice initializer.  Its
| first argument is the track at 4(sp).  Preserve the active primary before
| stock overwrites it, rotating through the three extension records.  This
| catches sequencer, manual and MIDI triggers at the common boundary.
mu_voice_trigger:
        lea     -24(%sp),%sp
        movem.l %d0-%d2/%a0-%a2,(%sp)
        move.l  28(%sp),%d2
        move.l  %d2,%d0
        bsr.w   mu_is_track
        tst.l   %d0
        beq.w   .pvt_done
        move.l  (0xfc07c00c).l,%d0        | S8: the trigger's entry, DMA timer 3 (mflt.c: mu_tg)
        move.l  %d0,mu_tg_t
        moveq   #1,%d0
        move.b  %d0,mu_tg_new

| MULTI (233): a new note is a handoff -- the next render's change of the primary's increment is
| the new note's pitch, not modulation. The voices' ratios are rebased there against mu_ref, the
| primary's last rendered increment (kept from the first of several triggers before a render).
        lea     mu_handoff(%pc),%a2
        tst.b   (%a2,%d2.l)
        bne.s   1f
        moveq   #1,%d0
        move.b  %d0,(%a2,%d2.l)
        lea     mu_prim_inc(%pc),%a2
        move.l  (%a2,%d2.l*4),%d0
        lea     mu_ref(%pc),%a2
        move.l  %d0,(%a2,%d2.l*4)
1:
        move.l  %d2,%d0
        move.l  #VOICE_SIZE,%d1
        mulu.l  %d1,%d0
        lea     (VOICES).l,%a0
        adda.l  %d0,%a0
        tst.b   (%a0)
        bne.s   .pvt_active
        lea     mu_prim_ok(%pc),%a2      | the new primary has not rendered
        clr.b   (%a2,%d2.l)
        moveq   #PRIM_FLAT,%d0           | R7: its resampler and reader start fresh
        add.l   %d2,%d0
        lea     mu_ext_phase(%pc),%a2
        clr.l   (%a2,%d0.l*4)
        lea     mu_ext_carry(%pc),%a2
        clr.l   (%a2,%d0.l*4)
        lea     mu_rd_stable(%pc),%a2
        clr.b   (%a2,%d0.l)
        lsl.l   #4,%d0                    | S1: and its kept address
        lea     mu_pc(%pc),%a2
        clr.l   8(%a2,%d0.l)
        bsr.w   .pvt_set_primary_note
        bsr.w   .pvt_set_primary_shift
        pea     255.w                    | MULTI ADSR (222): no voice moved
        bsr.w   .pvt_env
        addq.l  #4,%sp
        bra.w   .pvt_done
.pvt_active:

| 240: the old primary moves to a FREE extension, else to one in its release, else the round-robin
| slot (the oldest). Before, it always took the round-robin slot: a held chord's notes were cut by
| a melody over them while other voices sat free (Zach, 21 Nov 2026).
        move.l  %d3,-(%sp)
        move.l  %d2,%d1
        lsl.l   #3,%d1
        sub.l   %d2,%d1                  | 7 t
        move.l  #VOICE_SIZE,%d0
        mulu.l  %d0,%d1
        lea     mu_extra_voices(%pc),%a2
        adda.l  %d1,%a2                  | the track's first extension
        moveq   #0,%d0
        lea     -12(%sp),%sp             | 269: over the voice cap (mflt_cap, the last chunk's load),
        movem.l %d1/%a0/%a2,(%sp)        | no free voice: the quietest is taken. Q7: a0 (the primary,
        move.l  %d2,-(%sp)               | the copy's source below) kept: 269 lost it and every
        jsr     mflt_cap                 | handed-off voice was copied from mflt_ellast (mono)
        addq.l  #4,%sp
        movem.l (%sp),%d1/%a0/%a2
        lea     12(%sp),%sp
        tst.l   %d0
        bne.s   .pvt_quiet
        moveq   #0,%d0
1:      tst.b   (%a2)
        beq.w   .pvt_pick                | free
        lea     VOICE_SIZE(%a2),%a2
        addq.l  #1,%d0
        cmpi.l  #EXTRA_PER_TRACK,%d0
        bcs.s   1b
| 259: none free: the QUIETEST voice, one in its release before any held one (its envelope level,
| mu_env_lvl Q16, plus 0x40000 when held). Before, the first one in release, else the round-robin
| slot: a loud voice was cut mid-wave and clicked (Zach, 23 Nov 2026: holding notes and playing
| new ones fast).
.pvt_quiet:
        lea     -20(%sp),%sp
        movem.l %d4-%d6/%a0/%a3,(%sp)    | Q7: a0 kept (the loop walks the extensions with it)
        lea     mu_env_st,%a2            | envelope states t * 8 + 1 + e: 4 = release
        lea     mu_env_lvl,%a3           | levels, the same index, longs
        move.l  %d2,%d1
        lsl.l   #3,%d1
        addq.l  #1,%d1                   | t * 8 + 1
        moveq   #-1,%d5                  | the best score (unsigned max)
        moveq   #0,%d6                   | its slot
        move.l  %d2,%d0                  | 269: a0 the track's first extension (a free one scores
        lsl.l   #3,%d0                   | last: under the voice cap a sounding one is taken)
        sub.l   %d2,%d0
        move.l  #VOICE_SIZE,%d3
        mulu.l  %d3,%d0
        lea     mu_extra_voices(%pc),%a0
        adda.l  %d0,%a0
        moveq   #0,%d0
2:      move.l  (%a3,%d1.l*4),%d4
        moveq   #4,%d3
        cmp.b   (%a2,%d1.l),%d3
        beq.s   3f
        addi.l  #0x40000,%d4             | held: after every voice in its release
        moveq   #1,%d3                   | Q6: in its attack at level 0 = not played yet (a chord's
        cmp.b   (%a2,%d1.l),%d3          | note handed off this tick): after every held voice, or
        bne.s   3f                       | the chord's notes took each other's voice
        cmpi.l  #0x40000,%d4
        bne.s   3f
        move.l  #0x60000,%d4
3:      tst.b   (%a0)
        bne.s   5f
        moveq   #-2,%d4                  | free: last
5:      cmp.l   %d5,%d4
        bcc.s   4f
        move.l  %d4,%d5
        move.l  %d0,%d6
4:      lea     VOICE_SIZE(%a0),%a0
        addq.l  #1,%d1
        addq.l  #1,%d0
        cmpi.l  #EXTRA_PER_TRACK,%d0
        bcs.s   2b
        move.l  %d6,%d0
        movem.l (%sp),%d4-%d6/%a0/%a3
        lea     20(%sp),%sp
.pvt_pick:
        move.l  (%sp)+,%d3
        lea     mu_next(%pc),%a1
        move.l  %d2,%d1
        lsl.l   #3,%d1
        sub.l   %d2,%d1                  | track * 7
        add.l   %d0,%d1                  | flat extension index

        addq.l  #1,%d0
        cmpi.l  #EXTRA_PER_TRACK,%d0
        bcs.s   .pvt_store_next
        moveq   #0,%d0
.pvt_store_next:
        move.b  %d0,(%a1,%d2.l)

| Associate the voice slot with its chromatic pitch so each held panel key
| can release its own voice instead of the stock "last key only" behavior.
        lea     mu_primary_note(%pc),%a2
        move.b  (%a2,%d2.l),%d0
        lea     mu_extra_note(%pc),%a2
        move.b  %d0,(%a2,%d1.l)
        bsr.w   .pvt_set_primary_note

        lea     mu_primary_shift(%pc),%a2
        move.b  (%a2,%d2.l),%d0
        lea     mu_extra_shift(%pc),%a2
        move.b  %d0,(%a2,%d1.l)
        bsr.w   .pvt_set_primary_shift
        move.l  %d1,%d0                  | MULTI ADSR (222): the old primary's envelope to slot d1 - 7 t
        move.l  %d2,-(%sp)
        lsl.l   #3,%d2
        sub.l   (%sp),%d2                | 7 t
        sub.l   %d2,%d0                  | the extension slot 0..6
        move.l  (%sp)+,%d2
        move.l  %d0,-(%sp)
        bsr.w   .pvt_env
        addq.l  #4,%sp

| The extension keeps the old primary's own increment, which the render
| publishes for that voice alone.  Measured order within a frame (octemu,
| 22 Sep 2026): consumer -> this initializer -> increment recompute ->
| render, so STATES+36 here still holds the OLD note's increment.  (Image 92
| took it from the last render instead; with keys pressed together the queue
| triggers the next note before the previous one has been rendered, the saved
| increment was 0, and that voice played DC and never ended.)
| MULTI (209): the increment the old primary was last RENDERED with (mu_call
| records it), when it has rendered since its trigger. STATES+36 here read 0
| or a stale value for a chord's later notes under the port (15 Nov 2026):
| their voices played at a wrong rate, grainy, and the rest fell to the slow
| path. STATES+36 stays the fallback (a trigger before any render).
        lea     mu_prim_ok(%pc),%a2
        tst.b   (%a2,%d2.l)
        beq.s   1f
        clr.b   (%a2,%d2.l)
        lea     mu_prim_inc(%pc),%a2
        move.l  (%a2,%d2.l*4),%d0
        bra.s   2f
1:      tst.b   mu_unity
        beq.s   7f
        lea     mu_true_inc(%pc),%a2      | R7: STATES+36 is the track's 1.0
        move.l  (%a2,%d2.l*4),%d0
        bra.s   2f
7:      move.l  %d2,%d0
        lsl.l   #2,%d0
        add.l   %d2,%d0
        lsl.l   #3,%d0                  | track * 40
        lea     (STATES).l,%a2
        move.l  36(%a2,%d0.l),%d0
2:      lea     mu_extra_increment(%pc),%a2
        move.l  %d0,(%a2,%d1.l*4)
| MULTI (233): the voice's pitch as a ratio to the primary's increment at mu_ref (Q16).
        lea     mu_ref(%pc),%a2
        tst.l   (%a2,%d2.l*4)
        bne.s   3f
        move.l  %d0,(%a2,%d2.l*4)        | no render yet: this voice is the reference
3:      move.l  %d1,-(%sp)
        move.l  (%a2,%d2.l*4),%d1
        bsr.w   mu_div16                 | d0 = A * 65536 / ref
        move.l  (%sp)+,%d1
        lea     mu_ext_ratio(%pc),%a2
        move.l  %d0,(%a2,%d1.l*4)

        move.l  %d1,%d0
        move.l  #VOICE_SIZE,%d2
        mulu.l  %d2,%d0
        lea     mu_extra_voices(%pc),%a1
        adda.l  %d0,%a1
        tst.b   (%a1)                     | R9: a sounding voice is overwritten: the declick takes the cut
        beq.s   8f
        move.l  28(%sp),%d0
        lea     mu_cut,%a2
        moveq   #1,%d2
        move.b  %d2,(%a2,%d0.l)
8:      moveq   #41,%d0                   | 42 longs = 168 bytes
.pvt_copy:
        move.l  (%a0)+,(%a1)+
        subq.l  #1,%d0
        bpl.s   .pvt_copy
| R7: the voice keeps the resampler it had as the primary (phase, carried frames), and the new
| primary starts fresh. With the track at its note's rate (mu_unity 0) the primary has none: zeros.
        move.l  28(%sp),%d0               | the track
        addi.l  #PRIM_FLAT,%d0
        lea     mu_ext_phase(%pc),%a1
        move.l  (%a1,%d0.l*4),%d2
        move.l  %d2,(%a1,%d1.l*4)
        clr.l   (%a1,%d0.l*4)
        lea     mu_ext_carry(%pc),%a1
        move.l  (%a1,%d0.l*4),%d2
        move.l  %d2,(%a1,%d1.l*4)
        clr.l   (%a1,%d0.l*4)
        lea     mu_ext_hist(%pc),%a1
        move.l  %d0,%d2
        lsl.l   #4,%d2
        lea     (%a1,%d2.l),%a2
        move.l  %d1,%d2
        lsl.l   #4,%d2
        adda.l  %d2,%a1
        move.l  (%a2)+,(%a1)+
        move.l  (%a2)+,(%a1)+
        move.l  (%a2)+,(%a1)+
        move.l  (%a2),(%a1)
| ... and what the reader knew of the record (R2), which moves as it is: the voice stays on the
| reader, and only the new primary's record waits for its first stock render.
        lea     mu_rd_stable(%pc),%a1
        move.b  (%a1,%d0.l),%d2
        move.b  %d2,(%a1,%d1.l)
        clr.b   (%a1,%d0.l)
        lea     mu_rd_sig(%pc),%a1
        move.l  %d0,%d2
        lsl.l   #3,%d2
        lea     (%a1,%d2.l),%a2
        move.l  %d1,%d2
        lsl.l   #3,%d2
        adda.l  %d2,%a1
        move.l  (%a2)+,(%a1)+
        move.l  (%a2),(%a1)
        lea     mu_pc(%pc),%a1            | S1: ... and the reader's kept address
        move.l  %d0,%d2
        lsl.l   #4,%d2
        lea     (%a1,%d2.l),%a2
        move.l  %d1,%d2
        lsl.l   #4,%d2
        adda.l  %d2,%a1
        move.l  (%a2),(%a1)+
        move.l  4(%a2),(%a1)+
        move.l  8(%a2),(%a1)+
        move.l  12(%a2),(%a1)
        clr.l   8(%a2)
        bra.w   .pvt_done

| A chromatic press leaves its key and octave shift pending; the trigger it
| causes consumes them.  Any other trigger (sequencer, MIDI, a trig key in
| another mode) finds none: no owning key, and no octave shift.
.pvt_set_primary_note:
        lea     mu_pending_key(%pc),%a2
        move.b  (%a2,%d2.l),%d0
        lea     mu_primary_note(%pc),%a2
        move.b  %d0,(%a2,%d2.l)
        moveq   #-1,%d0                   | consumed: 0xff = no key
        lea     mu_pending_key(%pc),%a2
        move.b  %d0,(%a2,%d2.l)
        rts

.pvt_set_primary_shift:
        lea     mu_pending_shift(%pc),%a2
        move.b  (%a2,%d2.l),%d0
        clr.b   (%a2,%d2.l)               | consumed
        lea     mu_primary_shift(%pc),%a2
        move.b  %d0,(%a2,%d2.l)
        rts

| mu_env_press(track d2, the primary's key, the slot at 4(sp)); keeps d1 a0 a2.
.pvt_env:
        lea     -8(%sp),%sp
        movem.l %d1/%a0,(%sp)
        move.l  12(%sp),-(%sp)
        lea     mu_primary_note(%pc),%a1
        moveq   #0,%d0
        move.b  (%a1,%d2.l),%d0
        move.l  %d0,-(%sp)
        move.l  %d2,-(%sp)
        jsr     mu_env_press
        lea     12(%sp),%sp
        move.l  12(%sp),-(%sp)            | MULTIFILTER (253): the voice's filter and envelope move with it
        lea     mu_primary_note(%pc),%a1
        moveq   #0,%d0
        move.b  (%a1,%d2.l),%d0
        move.l  %d0,-(%sp)
        move.l  %d2,-(%sp)
        jsr     mflt_press
        lea     12(%sp),%sp
        movem.l (%sp),%d1/%a0
        lea     8(%sp),%sp
        rts

.pvt_done:
        move.l  (0xfc07c00c).l,%d0        | S8: ... and its end (a track that is not MULTI's stamps it too:
        move.l  %d0,mu_tg_t+4             | read only where mu_tg_new was set)
        movem.l (%sp),%d0-%d2/%a0-%a2
        lea     24(%sp),%sp
        lea     -60(%sp),%sp              | displaced initializer prologue
        movem.l %d2-%d7/%a2-%fp,(%sp)
        jmp     (CONTINUE_TRIGGER).l

| Detour at 0x400041c4.  The stock caller has already pushed six arguments:
| output, renderer arg2, track, source frames, output samples, and flags.
| There is no JSR return address because the detour jumps here.  The wrapper
| replays the displaced call cleanup itself.
mu_call:
        lea     -40(%sp),%sp
        movem.l %d2-%d7/%a2-%a5,(%sp)
        movea.l %sp,%a5                   | fixed frame; original args at +40
        move.l  48(%a5),%d2               | track
        cmpi.l  #7,%d2
        bhi.w   .mono
        move.l  %d2,%d0
        bsr.w   mu_is_track
        tst.l   %d0
        beq.w   .reset_mono
        TBEG    0                         | Q9: MULTI's render
        PBEG    14
        move.l  %d2,-(%sp)                | R1: the load guard's clock, over all MULTI tracks
        jsr     mflt_begin
        addq.l  #4,%sp

        move.l  %d2,%d0
        moveq   #48,%d1
        mulu.l  %d1,%d0
        lea     (LANES).l,%a0
        clr.b   28(%a0,%d0.l)             | POLY is TSTR OFF only: forced here (239). A Part apply (project
        move.l  %d2,%d0                   | load, Part reload, a MULTI preset) copies the Part's TSTR into
        moveq   #72,%d1                   | the live lanes past mu_config_tstr, and 238 fell back to the
        mulu.l  %d1,%d0                   | stock mono render on it: one voice, at full level, until a
        lea     (0x80000834).l,%a0        | set load (Zach, 21 Nov 2026)
        clr.b   (%a0,%d0.l)
        lea     mu_sc(%pc),%a1            | S3: a single cycle's LOOP held on (mu_press_key has the why):
        tst.b   (%a1,%d2.l)               | the live setting, 4 bytes before TSTR, and both lanes
        beq.s   1f
        moveq   #LOOP_ON,%d1
        move.b  %d1,-4(%a0,%d0.l)
        move.l  %d2,%d0
        moveq   #48,%d1
        mulu.l  %d1,%d0
        lea     (RD_LANES).l,%a0
        adda.l  %d0,%a0
        moveq   #LOOP_ON,%d1
        move.b  %d1,24(%a0)
        move.b  %d1,384+24(%a0)
1:
        move.l  %d2,-(%sp)                | MULTI ADSR (222): ended voices stop, an owed release posts
        jsr     mu_env_pre
        addq.l  #4,%sp
        move.l  52(%a5),%d5               | rendered source frames, stereo
        beq.w   .mono
        cmpi.l  #MAX_SOURCE_FRAMES,%d5
        bhi.w   .reset_mono

        move.l  %d2,%d0
        move.l  #VOICE_SIZE,%d1
        mulu.l  %d1,%d0
        lea     (VOICES).l,%a3
        adda.l  %d0,%a3                   | stock primary voice
        move.l  %d2,%d0
        move.l  #EXTRA_TRACK_SIZE,%d1
        mulu.l  %d1,%d0
        lea     mu_extra_voices(%pc),%a2
        adda.l  %d0,%a2                   | first extension for this track

        moveq   #0,%d4                    | active count before this chunk
        tst.b   (%a3)
        beq.s   .count_ext
        addq.l  #1,%d4
.count_ext:
        movea.l %a2,%a0
        moveq   #EXTRA_PER_TRACK-1,%d0
.count_loop:
        tst.b   (%a0)
        beq.s   .count_next
        addq.l  #1,%d4
.count_next:
        lea     VOICE_SIZE(%a0),%a0
        subq.l  #1,%d0
        bpl.s   .count_loop
        tst.l   %d4
        beq.w   .idle                     | stock call clears the destination

        move.l  %d2,%d0
        move.l  %d0,%d1
        lsl.l   #2,%d0
        add.l   %d1,%d0
        lsl.l   #3,%d0                    | track * 40
        lea     (STATES).l,%a0
        move.l  36(%a0,%d0.l),%d7         | primary increment (octave applied)
        move.l  %d7,mu_finc               | the rate of the track's buffer: MULTIFILTER's
        tst.b   mu_unity
        beq.s   1f
        lea     mu_true_inc(%pc),%a0      | R7: the track runs at 1.0; the note's increment is here
        move.l  (%a0,%d2.l*4),%d7
1:

| MULTI (233): every extension plays at its ratio times the primary's LIVE increment, so pitch
| modulation (LFO, PTCH knob) moves all voices. The ratios change only here, after a new note:
| ratio *= ref / new primary's increment (ref: the old primary's last render), so they stay ratios
| to whichever note is the primary.
        lea     mu_handoff(%pc),%a0
        tst.b   (%a0,%d2.l)
        beq.s   .rb_done
        clr.b   (%a0,%d2.l)
        lea     mu_ref(%pc),%a0
        move.l  (%a0,%d2.l*4),%d0
        beq.s   .rb_done                  | no reference: the ratios stand
        move.l  %d7,%d1
        bsr.w   mu_div16                  | q = ref / primary, Q16
        cmpi.l  #0x10000,%d0
        beq.s   .rb_done                  | same pitch: nothing to rebase (keeps the fast path exact)
        move.l  %d0,%d3                   | q
        move.l  %d2,%d4
        lsl.l   #3,%d4
        sub.l   %d2,%d4                   | flat index of the track's first extension
        movea.l %a2,%a1
        moveq   #EXTRA_PER_TRACK-1,%d6
.rb_loop:
        tst.b   (%a1)
        beq.s   .rb_next
        lea     mu_ext_ratio(%pc),%a0
        move.l  (%a0,%d4.l*4),%d0
        move.l  %d3,%d1
        bsr.w   mu_mul16
        lea     mu_ext_ratio(%pc),%a0
        move.l  %d0,(%a0,%d4.l*4)
.rb_next:
        lea     VOICE_SIZE(%a1),%a1
        addq.l  #1,%d4
        subq.l  #1,%d6
        bpl.s   .rb_loop
.rb_done:

| The renderer does not resample: it fetches RAW source frames (d5 of them,
| the count the caller derived from the primary's increment) and the DSP
| resamples the whole track by that one increment.  So the primary renders
| as stock does, and each extension fetches its own frame count and is
| resampled here to the primary's source rate before the mix (.render_ext).
| Gain (210): every voice at -6 dB (a shift by 1), however many sound, so a
| note's level no longer drops when another starts (208/209 scaled the mix
| by the voice count: /2, /4, /8 -- Zach's unit, 15 Nov 2026). The mix
| saturates instead of wrapping when the voices add past full scale.
| 238: -12 dB (a shift by 2): at -6 dB five loud notes summed past full scale and
| clipped inside the track before AMP VOL (Zach, 21 Nov 2026: crackle at 5+ notes).
        moveq   #2,%d6
.gain_done:
        clr.l   mu_voice_selector
        bsr.w   .vl_open                  | T9: the voices' destination: the track's mix, or the DSP's block
        movea.l 40(%a5),%a4
        PEND    14
        TBEG    1
        tst.b   mu_unity
        beq.s   1f
        bsr.w   .render_prim              | R7: MULTI's own resampler, as an extension's
        bra.s   2f
1:      bsr.w   .render
2:
        TEND    1                         | Q9: the primary's render
        lea     mu_prim_inc(%pc),%a0      | the primary's rendered increment
        move.l  %d7,(%a0,%d2.l*4)
        lea     mu_prim_ok(%pc),%a0
        moveq   #1,%d0
        move.b  %d0,(%a0,%d2.l)
        moveq   #0,%d1                    | MULTI ADSR (222): the primary's envelope, this chunk
        bsr.w   .env_step
        mvz.b   vl_act,%d1                | U2: filtered on the DSP: its slot, and no filter or gain here
        subq.l  #2,%d1
        bne.s   .vl_pnot
        move.l  %d0,-(%sp)
        bsr.w   .vl_prim
        move.l  (%sp)+,%d0
        tst.b   vl_ph
        bne.w   .vl_pdone
.vl_pnot:
| S8: the primary's filter runs BEFORE its gain, as an extension's does (.ext_loop: filter, then the mix
| with the gain). It ran after: the filter's memory was a quarter-level, enveloped signal's, and
|   - at a new note the old primary became an extension with that memory under a full-level input: its
|     output dropped to a quarter and climbed back over the filter's settling (a click at every note
|     played over a held one, the louder the lower WDTH: clicks2.py, 100-260 times the tone's own
|     second difference);
|   - at the end of a release the gain reached 0 ahead of the filter, whose tail was then cut when the
|     voice stopped (a step about 5 ms after a note was let go).
| With no edge on, mflt_run returns at once and the order changes nothing. mu_pfirst 0 is the old order.
        tst.b   mu_pfirst
        beq.s   1f
        move.l  %d0,-(%sp)
        bsr.w   .prim_flt
        move.l  (%sp)+,%d0
1:
        TBEG    6                         | Q9: the primary's gain
        movea.l 40(%a5),%a0
        cmpi.l  #65536,%d0
        bcs.s   .scale_env
        move.l  mu_g0,%d1                 | S0: full now, but up from less: the ramp's last chunk
        cmpi.l  #65536,%d1
        bcs.s   .scale_env
        move.l  %d5,%d0
        lsl.l   #1,%d0
        subq.l  #1,%d0
.scale:
        move.l  (%a0),%d1
        asr.l   %d6,%d1
        move.l  %d1,(%a0)+
        subq.l  #1,%d0
        bpl.s   .scale
        bra.s   .ext_start
.scale_env:
        move.l  %d7,-(%sp)
        move.l  %d0,%d7
        lsr.l   #2,%d7                    | the gain with the -12 dB, Q16
        move.l  mu_g0,%d1                 | S0: from the last chunk's gain to this one's, a step a word
        lsr.l   #2,%d1
        sub.l   %d1,%d7
        move.l  %d5,%d0
        add.l   %d0,%d0
        divs.l  %d0,%d7
        move.l  %d7,mu_fdg
        move.l  %d1,%d7
        subq.l  #1,%d0
1:      move.l  (%a0),%d1
        swap    %d1
        ext.l   %d1
        muls.l  %d7,%d1
        move.l  %d1,(%a0)+
        add.l   mu_fdg(%pc),%d7
        subq.l  #1,%d0
        bpl.s   1b
        move.l  (%sp)+,%d7
.ext_start:
        TEND    6
        tst.b   mu_pfirst
        bne.s   1f
        bsr.w   .prim_flt
1:
.vl_pdone:
        move.l  40(%a5),-(%sp)            | R9: the declick's share of a new note: its own first frame
        move.l  %d2,-(%sp)
        jsr     mu_dc_prim
        addq.l  #8,%sp
        moveq   #1,%d3
        moveq   #0,%d4                    | the extension's offset from a2
.ext_loop:
        tst.b   (%a2,%d4.l)
        beq.w   .ext_next
        tst.b   mu_touch                  | S6: is the voice's record still in the data cache from the
        bne.w   .Ltouch                   | chunk before? Its eleven lines read once, and once more
.Ltouch_r:
2:
        .pushsection .text,1
.Ltouch:
        lea     (%a2,%d4.l),%a0
        PBEG    11
        tst.l   (%a0)
        tst.l   16(%a0)
        tst.l   32(%a0)
        tst.l   48(%a0)
        tst.l   64(%a0)
        tst.l   80(%a0)
        tst.l   96(%a0)
        tst.l   112(%a0)
        tst.l   128(%a0)
        tst.l   144(%a0)
        tst.l   160(%a0)
        PEND    11
        PBEG    12
        tst.l   (%a0)
        tst.l   16(%a0)
        tst.l   32(%a0)
        tst.l   48(%a0)
        tst.l   64(%a0)
        tst.l   80(%a0)
        tst.l   96(%a0)
        tst.l   112(%a0)
        tst.l   128(%a0)
        tst.l   144(%a0)
        tst.l   160(%a0)
        PEND    12
        bra.w   .Ltouch_r
        .popsection
        PBEG    0
        move.l  %d3,%d1                   | MULTI ADSR (222): this voice's envelope, this chunk
        bsr.w   .env_step
        PEND    0
        tst.l   %d0
        bne.s   1f
        tst.l   mu_g0                     | S0: at 0 now, from more: the ramp down's last chunk plays
        beq.w   .ext_next                 | silent: ends at the next chunk (mu_env_pre)
1:
        clr.b   vl_pend                   | T9: mixed voices: its frames go to vl_stage, packed at .ext_next
        mvz.b   vl_act,%d1
        subq.l  #1,%d1
        bne.s   .vl_np1
        moveq   #1,%d1
        move.b  %d1,vl_pend
.vl_np1:
        move.l  %d0,-(%sp)
        move.l  %d3,mu_voice_selector
        bsr.w   .render_ext
        clr.l   mu_voice_selector
        clr.b   vl_wrote                  | U2: filtered on the DSP: mflt_run writes its slot
        mvz.b   vl_act,%d0
        subq.l  #2,%d0
        bne.s   .vl_ne1
        move.l  %d3,%d0
        bsr.w   .vl_slot
.vl_ne1:
        move.l  mu_finc,-(%sp)            | MULTIFILTER (253): this voice's filter, before the mix
        move.l  %d5,-(%sp)
        pea     mu_scratch(%pc)
        move.l  %d3,-(%sp)
        move.l  %d2,-(%sp)
        TBEG    5
        PBEG    13
        jsr     mflt_run
        PEND    13
        TEND    5
        lea     20(%sp),%sp
        clr.l   vl_ctl
        tst.b   mu_fused                  | R3: interpolated straight into the mix (.re_mix)
        beq.s   1f
        addq.l  #4,%sp
        bra.w   .ext_next
1:
        TBEG    6                         | Q9: the voice's gain and mix
        move.l  (%sp)+,%d0
        tst.b   vl_wrote                  | U2: its slot is written: its gains and frames, nothing mixed here
        beq.s   .vl_lmix
        movea.l vl_slotp,%a1
        bsr.w   .vl_gains
        lea     mu_scratch,%a0
        movea.l vl_slotp,%a1
        bsr.w   .vl_packm
        TEND    6
        bra.w   .ext_next
.vl_lmix:
        movea.l mu_vdst,%a0               | the track's mix, or vl_stage (T9)
        lea     mu_scratch(%pc),%a1
        cmpi.l  #65536,%d0
        bcs.w   .mix_env
        move.l  mu_g0,%d1
        cmpi.l  #65536,%d1
        bcs.w   .mix_env
        tst.b   mu_ism                    | S7: a mono voice: a frame's word read once (11 instructions
        beq.s   4f                        | a frame for 16; the same values)
        move.l  %d5,%d0
        subq.l  #1,%d0
        move.l  %d2,-(%sp)
.mixm:
        move.l  (%a1),%d1
        addq.l  #8,%a1
        asr.l   %d6,%d1
        move.l  (%a0),%d2
        add.l   %d1,%d2
        bvc.s   1f
        move.l  #0x7fff0000,%d2
        tst.l   %d1
        bpl.s   1f
        move.l  #0x80000000,%d2
1:      move.l  %d2,(%a0)+
        move.l  (%a0),%d2
        add.l   %d1,%d2
        bvc.s   1f
        move.l  #0x7fff0000,%d2
        tst.l   %d1
        bpl.s   1f
        move.l  #0x80000000,%d2
1:      move.l  %d2,(%a0)+
        subq.l  #1,%d0
        bpl.s   .mixm
        move.l  (%sp)+,%d2
        TEND    6
        bra.w   .ext_next
4:
        move.l  %d5,%d0
        lsl.l   #1,%d0
        subq.l  #1,%d0
        move.l  %d2,-(%sp)
.mix:
        move.l  (%a1)+,%d1
        asr.l   %d6,%d1
        move.l  (%a0),%d2
        add.l   %d1,%d2
        bvc.s   1f
        move.l  #0x7fff0000,%d2           | past full scale: clip, never wrap
        tst.l   %d1
        bpl.s   1f
        move.l  #0x80000000,%d2
1:      move.l  %d2,(%a0)+
        subq.l  #1,%d0
        bpl.s   .mix
        move.l  (%sp)+,%d2
        TEND    6
        bra.w   .ext_next
.mix_env:
        lea     -8(%sp),%sp
        movem.l %d2/%d7,(%sp)
        move.l  %d0,%d7
        lsr.l   #2,%d7                    | the gain with the -12 dB, Q16
        move.l  mu_g0,%d2                 | S0: ramped, as .scale_env
        lsr.l   #2,%d2
        sub.l   %d2,%d7
        move.l  %d5,%d0
        add.l   %d0,%d0
        divs.l  %d0,%d7
        move.l  %d7,mu_fdg
        move.l  %d2,%d7
        tst.b   mu_ism                    | S7: a mono voice: the word read and narrowed once a frame;
        beq.w   5f                        | the gain still steps a word, so the two products stand
        move.l  %d3,-(%sp)
        move.l  %d5,%d0
        subq.l  #1,%d0
6:      move.l  (%a1),%d1
        addq.l  #8,%a1
        swap    %d1
        ext.l   %d1
        move.l  %d1,%d3
        muls.l  %d7,%d1
        add.l   mu_fdg(%pc),%d7
        move.l  (%a0),%d2
        add.l   %d1,%d2
        bvc.s   3f
        move.l  #0x7fff0000,%d2
        tst.l   %d1
        bpl.s   3f
        move.l  #0x80000000,%d2
3:      move.l  %d2,(%a0)+
        muls.l  %d7,%d3
        add.l   mu_fdg(%pc),%d7
        move.l  (%a0),%d2
        add.l   %d3,%d2
        bvc.s   3f
        move.l  #0x7fff0000,%d2
        tst.l   %d3
        bpl.s   3f
        move.l  #0x80000000,%d2
3:      move.l  %d2,(%a0)+
        subq.l  #1,%d0
        bpl.s   6b
        move.l  (%sp)+,%d3
        movem.l (%sp),%d2/%d7
        lea     8(%sp),%sp
        TEND    6
        bra.w   .ext_next
5:
        subq.l  #1,%d0
2:      move.l  (%a1)+,%d1
        swap    %d1
        ext.l   %d1
        muls.l  %d7,%d1
        add.l   mu_fdg(%pc),%d7
        move.l  (%a0),%d2
        add.l   %d1,%d2
        bvc.s   3f
        move.l  #0x7fff0000,%d2
        tst.l   %d1
        bpl.s   3f
        move.l  #0x80000000,%d2
3:      move.l  %d2,(%a0)+
        subq.l  #1,%d0
        bpl.s   2b
        movem.l (%sp),%d2/%d7
        lea     8(%sp),%sp
        TEND    6
.ext_next:
        tst.b   vl_pend
        beq.s   .vl_nopack
        bsr.w   .vl_pack
.vl_nopack:
        addi.l  #VOICE_SIZE,%d4
        addq.l  #1,%d3
        cmpi.l  #EXTRA_PER_TRACK+1,%d3
        bcs.w   .ext_loop
        tst.b   vl_act
        beq.s   .vl_noclose
        movea.l vl_m,%a0                  | this call's frames are written
        mvz.b   3(%a0),%d0
        add.l   %d5,%d0
        move.b  %d0,3(%a0)
        tst.b   5(%a0)
        beq.s   .vl_noclose
        mvz.b   1(%a0),%d0                | filtered voices: the header, a long: $5b00 + 1 + the track, and
        addi.l  #0x5b00,%d0               | which slots this frame wrote (a slot not written keeps an earlier
        swap    %d0                       | frame's words on the DSP, and one past the highest is not sent)
        mvz.b   6(%a0),%d1
        move.w  %d1,%d0
        movea.l vl_cur,%a0
        move.l  %d0,(%a0)
.vl_noclose:
        PBEG    15
        move.l  %d5,-(%sp)                | 261: the declick offset over the track's mix
        move.l  40(%a5),-(%sp)
        move.l  %d2,-(%sp)
        jsr     mu_dc_apply
        lea     12(%sp),%sp
        move.l  mu_finc,-(%sp)            | ZT: the track's one filter, over its mix (mflt.c mflt_mix)
        move.l  %d5,-(%sp)
        move.l  40(%a5),-(%sp)
        move.l  %d2,-(%sp)
        jsr     mflt_mix
        lea     16(%sp),%sp
        move.l  %d2,-(%sp)                | R1: this track's work into the chunk's load
        jsr     mflt_end
        addq.l  #4,%sp
        PEND    15
        TEND    0
        clr.l   mu_voice_selector
        bra.w   .done

| ---- VOICE LINK (T9): the extension voices to the DSP of tracks 1-4 ----
| With vl_dsp set, a MULTI track of tracks 1-4 keeps its primary in the track's block (stock's stream)
| and writes each extension, after its gain, into a block of its own that the transfer chain sends
| (.vl_send) and VOICE LINK's vl_mix adds to the track's block on the DSP, before FX1. The block has
| two buffers, built and sent as stock's records are: built into the buffer of this frame's ping
| (0x800000e0), sent the frame after as the buffer of the last ping (0x800000e4). 512 bytes each, in
| 64-byte slots: slot 0 the header (word 0 = 0x5a00 | 1 + track, words 1-7 a gain a voice: 0x7fff or 0),
| slot v voice v's 16 frames, left and right, 16 bits a sample. The buffers are DMA'd: written through
| the uncached alias only, a long a frame.
| vl_meta, 8 bytes a buffer: +0 the frame it was built in (stock's count 0x46104d00, mod 8), +1 1 + its
| track (0: free, or sent), +2 its highest voice, +3 the frames written, +4 the voices written (bits),
| +5 1 = filtered voices, +6 the slots written (bits).
| .vl_open: d2 track, d5 frames. Sets mu_vdst, vl_act. Clobbers d0/d1/a0/a1.
.vl_open:
        move.l  40(%a5),%d0
        move.l  %d0,mu_vdst
        clr.b   vl_act
        clr.b   vl_pend
        clr.b   vl_ph
        clr.l   vl_ctl
        tst.b   vl_dsp
        beq.w   9f
        tst.b   mu_unity                  | the track at 1.0: a call's frames are the frame's
        beq.w   9f
        cmpi.l  #3,%d2                    | tracks 1-4: the core with VOICE LINK
        bhi.w   9f
        move.l  (0x800000e0).l,%d0
        lea     (vl_buf+VX_UNC).l,%a1
        lea     vl_meta,%a0
        tst.l   %d0
        beq.s   1f
        lea     704(%a1),%a1
        addq.l  #8,%a0
1:      move.l  (0x46104d00).l,%d1        | the frame's id
        mvz.b   1(%a0),%d0
        beq.s   2f                        | free
        mvz.b   (%a0),%d0
        cmp.l   %d0,%d1
        bne.s   2f                        | an earlier frame's: start afresh
        mvz.b   1(%a0),%d0
        subq.l  #1,%d0
        cmp.l   %d0,%d2
        bne.w   9f                        | another MULTI track has this frame's block: this one mixes here
        bra.w   3f                        | this track's next call of the frame
2:      move.b  %d1,(%a0)
        move.l  %d2,%d0
        addq.l  #1,%d0
        move.b  %d0,1(%a0)
        clr.b   2(%a0)
        clr.b   3(%a0)
        clr.b   4(%a0)
        clr.b   5(%a0)
        clr.b   6(%a0)
        move.l  %a0,vl_m
        move.l  %a1,vl_cur
        move.l  %d2,-(%sp)
        jsr     mflt_any                  | U2: is an edge of MULTIFILTER on? Then the DSP filters the voices
        addq.l  #4,%sp
        movea.l vl_m,%a0
        movea.l vl_cur,%a1
        tst.l   %d0
        beq.s   4f
        subq.l  #1,%d0
        bne.s   5f                        | ZT: one filter for the mix (mflt_mix): the ColdFire mixes
        moveq   #1,%d0
        move.b  %d0,5(%a0)                | filtered voices: the header is written when the call ends
        bra.s   3f
4:      tst.b   vl_mixed                  | U5: the filter open: the ColdFire mixes, as before VOICE LINK
        bne.s   8f
5:      clr.b   1(%a0)                    | the block is not this track's
        bra.w   9f
8:      move.l  %d2,%d0
        addi.l  #0x5a01,%d0
        swap    %d0
        clr.w   %d0
        move.l  %d0,(%a1)                 | the header: mixed voices, whose, and no voice yet
        clr.l   4(%a1)
        clr.l   8(%a1)
        clr.l   12(%a1)
3:      mvz.b   3(%a0),%d0
        move.l  %d0,vl_foffl
        add.l   %d5,%d0
        cmpi.l  #16,%d0
        bhi.s   9f                        | past a frame's 16: not a block's shape, mixed here
        move.l  %a1,vl_cur
        move.l  %a0,vl_m
        moveq   #2,%d0
        tst.b   5(%a0)
        bne.s   7f
        moveq   #1,%d0
        lea     vl_stage,%a0
        move.l  %a0,mu_vdst
7:      move.b  %d0,vl_act
9:      rts

| ---- filtered voices (U2): a voice goes to its slot before its filter and its gain ----
| .vl_slot: d0 slot (0 the primary, 1-7 the extensions) -> a1, vl_slotp, vl_ctl. Clobbers d0/d1/a0.
.vl_slot:
        movea.l vl_m,%a0
        mvz.b   2(%a0),%d1
        cmp.l   %d1,%d0
        bls.s   1f
        move.b  %d0,2(%a0)                | the highest slot sent
1:      move.l  %d0,vl_slotn
        move.l  %d0,%d1
        lsl.l   #6,%d0
        lsl.l   #4,%d1
        add.l   %d1,%d0                   | 80 bytes a slot
        movea.l vl_cur,%a1
        lea     16(%a1,%d0.l),%a1
        move.l  %a1,vl_slotp
        move.l  %a1,vl_ctl
        rts
| .vl_gains: a1 the slot mflt_run made flags for (vl_fw), d0 this chunk's gain (Q16), mu_g0 the last
| chunk's -> the slot's first two longs: flags and the gain at the frame's start, the gain at its end
| (each with the -12 dB), and the slot counted as written (the header's word 1, .vl_noclose). A later
| call of the same frame writes the flags and the end gain alone. Clobbers d0/d1/a0.
.vl_gains:
        movea.l vl_m,%a0
        moveq   #1,%d1
        move.b  %d1,4(%a0)
        move.l  %d2,-(%sp)
        move.l  vl_slotn,%d2
        mvz.b   6(%a0),%d1
        bset    %d2,%d1
        move.b  %d1,6(%a0)
        move.l  (%sp)+,%d2
        cmpi.l  #65536,%d0
        bls.s   1f
        move.l  #65536,%d0
1:      lsr.l   #2,%d0                    | the end gain
        tst.l   vl_foffl
        bne.s   3f
        swap    %d0
        clr.w   %d0
        move.l  %d0,4(%a1)
        move.l  mu_g0,%d1
        cmpi.l  #65536,%d1
        bls.s   2f
        move.l  #65536,%d1
2:      lsr.l   #2,%d1
        mvz.w   vl_fw,%d0
        swap    %d0
        move.w  %d1,%d0
        move.l  %d0,(%a1)
        rts
3:      move.w  %d0,4(%a1)
        mvz.w   vl_fw,%d0
        move.w  %d0,(%a1)
        rts
| .vl_packm: a0 d5 stereo frames (PCM << 16) -> a1's slot, one channel, 16 bits a frame, a long for two
| frames (the uncached alias). Clobbers d0/d1/a0/a1.
.vl_packm:
        lea     -8(%sp),%sp
        movem.l %d2-%d3,(%sp)
        move.l  vl_foffl,%d1
        add.l   %d1,%d1
        lea     8(%a1,%d1.l),%a1
        move.l  %d5,%d1
        lsr.l   #1,%d1
        beq.s   3f
1:      move.l  (%a0)+,%d0
        asr.l   #1,%d0
        move.l  (%a0)+,%d2
        asr.l   #1,%d2
        add.l   %d2,%d0
        move.l  (%a0)+,%d2
        asr.l   #1,%d2
        move.l  (%a0)+,%d3
        asr.l   #1,%d3
        add.l   %d3,%d2
        swap    %d2
        move.w  %d2,%d0
        move.l  %d0,(%a1)+
        subq.l  #1,%d1
        bne.s   1b
3:      btst    #0,%d5
        beq.s   4f
        move.l  (%a0)+,%d0
        asr.l   #1,%d0
        move.l  (%a0)+,%d2
        asr.l   #1,%d2
        add.l   %d2,%d0
        swap    %d0
        move.w  %d0,(%a1)+
4:      movem.l (%sp),%d2-%d3
        lea     8(%sp),%sp
        rts
| .vl_prim: the primary, rendered into the track's block, d0 its gain: its slot's flags and
| coefficients from mflt_run, its gains and frames, and the track's block cleared (the stream then
| carries no voice). vl_ph 1 when it went; 0: MULTIFILTER passed it this chunk, the stream carries it.
| Clobbers d0/d1/a0/a1.
.vl_prim:
        move.l  %d0,-(%sp)
        moveq   #0,%d0
        bsr.w   .vl_slot
        clr.b   vl_wrote
        bsr.w   .prim_flt
        clr.l   vl_ctl
        move.l  (%sp)+,%d0
        tst.b   vl_wrote
        beq.s   9f
        movea.l vl_slotp,%a1
        bsr.w   .vl_gains
        movea.l 40(%a5),%a0
        movea.l vl_slotp,%a1
        bsr.w   .vl_packm
        movea.l 40(%a5),%a0
        move.l  %d5,%d1
        add.l   %d1,%d1
        subq.l  #1,%d1
1:      clr.l   (%a0)+
        subq.l  #1,%d1
        bpl.s   1b
        moveq   #1,%d1
        move.b  %d1,vl_ph
9:      rts

| .vl_pack: voice d3's d5 frames from vl_stage (cleared as read) into its slot. Clobbers d0/d1/a0/a1.
.vl_pack:
        clr.b   vl_pend
        addq.l  #1,vl_packs
        movea.l vl_m,%a0
        movea.l vl_cur,%a1
        mvz.b   4(%a0),%d0
        btst    %d3,%d0
        bne.s   2f
        bset    %d3,%d0                   | its first frames of this frame
        move.b  %d0,4(%a0)
        mvz.b   2(%a0),%d0
        cmp.l   %d0,%d3
        bls.s   1f
        move.b  %d3,2(%a0)
1:      move.w  #0x7fff,%d0               | its gain on the DSP: full (its own gain is in the frames)
        move.w  %d0,(%a1,%d3.l*2)
        cmpi.l  #16,%d5
        beq.s   2f
        move.l  %d3,%d0                   | fewer than 16: the rest of the slot is silence
        lsl.l   #6,%d0
        lea     (%a1,%d0.l),%a0
        moveq   #15,%d1
3:      clr.l   (%a0)+
        subq.l  #1,%d1
        bpl.s   3b
        movea.l vl_m,%a0
2:      mvz.b   3(%a0),%d0                | the frames before this call's
        lsl.l   #2,%d0
        move.l  %d3,%d1
        lsl.l   #6,%d1
        add.l   %d1,%d0
        adda.l  %d0,%a1
        lea     vl_stage,%a0
        move.l  %d5,%d1
        subq.l  #1,%d1
4:      move.l  (%a0),%d0                 | left: its top half stays the long's
        clr.l   (%a0)+
        move.w  (%a0),%d0                 | right's top half below it
        clr.l   (%a0)+
        move.l  %d0,(%a1)+
        subq.l  #1,%d1
        bpl.s   4b
        rts

.reset_mono:
        move.l  %d2,%d0
        move.l  #EXTRA_TRACK_SIZE,%d1
        mulu.l  %d1,%d0
        lea     mu_extra_voices(%pc),%a0
        adda.l  %d0,%a0
        moveq   #EXTRA_PER_TRACK-1,%d0
.rm_clear:
        clr.b   (%a0)
        lea     VOICE_SIZE(%a0),%a0
        subq.l  #1,%d0
        bpl.s   .rm_clear
        lea     mu_next(%pc),%a0
        clr.b   (%a0,%d2.l)
.mono:
        clr.l   mu_voice_selector
        movea.l 40(%a5),%a4
        bsr.w   .render
        bra.s   .done
| ZT: a MULTI track with no voice: stock's call clears the destination, and the track's one filter (mflt.c
| mflt_mix, no rate: the last chunk's) rings out over it
.idle:
        clr.l   mu_voice_selector
        movea.l 40(%a5),%a4
        bsr.w   .render
        clr.l   -(%sp)
        move.l  52(%a5),-(%sp)
        move.l  40(%a5),-(%sp)
        move.l  48(%a5),-(%sp)
        jsr     mflt_mix
        lea     16(%sp),%sp
.done:
        clr.l   mu_voice_selector
        movem.l (%sp),%d2-%d7/%a2-%a5
        lea     40(%sp),%sp
        lea     24(%sp),%sp               | displaced caller cleanup
        jmp     (CONTINUE_CALLER).l

| MULTIFILTER (253): the primary's own filter over the track's buffer. Clobbers d0/d1/a0/a1.
.prim_flt:
        move.l  mu_finc,-(%sp)
        move.l  %d5,-(%sp)
        move.l  40(%a5),-(%sp)
        clr.l   -(%sp)
        move.l  %d2,-(%sp)
        TBEG    5
        jsr     mflt_run
        TEND    5
        lea     20(%sp),%sp
        rts

| S0: mu_env_step for voice d1 (0 the primary) of track d2: d0 = this chunk's gain, mu_g0 = the gain
| the chunk starts from (the level before the step). The loops ramp from one to the other, so a
| short release or a repeated note's fade is a slope, not 16-sample steps. An instant attack (from 0
| to full in one step: ATK 0) stays instant. mu_ramp 0: mu_g0 = d0, one gain a chunk as before.
.env_step:
        move.l  %d1,-(%sp)               | X1: v, for the velocity's gain
        move.l  %d2,%d0
        lsl.l   #3,%d0
        add.l   %d1,%d0
        lea     mu_env_lvl,%a0
        move.l  (%a0,%d0.l*4),%d0
        move.l  %d0,mu_g0
        move.l  %d1,-(%sp)
        move.l  %d2,-(%sp)
        TBEG    2
        jsr     mu_env_step
        TEND    2
        addq.l  #8,%sp
        tst.b   mu_ramp
        beq.s   1f
        tst.l   mu_g0
        bne.s   2f
        cmpi.l  #65536,%d0
        bcs.s   2f
1:      move.l  %d0,mu_g0
2:      move.l  (%sp),%d1
        move.l  %d0,-(%sp)
        move.l  %d1,-(%sp)
        move.l  %d2,-(%sp)
        jsr     mf_velg                  | X1: (track, voice, gain): the gain and mu_g0 scaled by the note's velocity
        lea     16(%sp),%sp              | and v
        rts

| Call the stock renderer with a fresh copy of the caller's six arguments.
| a5 remains the fixed wrapper frame and a4 selects the output buffer.
.render:
        move.l  60(%a5),-(%sp)
        move.l  56(%a5),-(%sp)
        move.l  52(%a5),-(%sp)
        move.l  48(%a5),-(%sp)
        move.l  44(%a5),-(%sp)
        move.l  %a4,-(%sp)
        jsr     (RENDER).l
        lea     24(%sp),%sp
        rts

| .render with the fetch count in d0 and the destination in a4.
.render_count:
        move.l  60(%a5),-(%sp)
        move.l  56(%a5),-(%sp)
        move.l  %d0,-(%sp)
        move.l  48(%a5),-(%sp)
        move.l  44(%a5),-(%sp)
        move.l  %a4,-(%sp)
        jsr     (RENDER).l
        lea     24(%sp),%sp
        rts

| Y0: .render_count for voice d4 (d0 frames); an extension of a layered track (MULTIWAV) renders with its own
| STRT word (mu_rd_sig, set by .fd_stock just before) in the lane the stock setup reads, put back after.
.render_own:
        move.l  48(%a5),%d1
        lea     mw_on,%a0
        tst.b   (%a0,%d1.l)
        beq.w   .render_count
        cmpi.l  #PRIM_FLAT,%d4
        bcc.w   .render_count
        lea     -16(%sp),%sp
        movem.l %d0/%d2/%a2-%a3,(%sp)
        moveq   #48,%d2
        mulu.l  %d2,%d1
        move.l  44(%a5),%d2
        move.l  #384,%d0
        mulu.l  %d0,%d2
        add.l   %d2,%d1
        lea     (RD_LANES).l,%a2
        adda.l  %d1,%a2                   | the lane
        lea     mu_rd_sig(%pc),%a3
        move.l  %d4,%d1
        lsl.l   #3,%d1
        move.w  2(%a2),%d2                | the lane's STRT, kept
        move.w  (%a3,%d1.l),%d0
        move.w  %d0,2(%a2)                | the voice's own
        move.l  (%sp),%d0
        bsr.w   .render_count
        move.w  %d2,2(%a2)
        movem.l (%sp),%d0/%d2/%a2-%a3
        lea     16(%sp),%sp
        rts

| R2: MULTI's own sample reader. .render_count for an extension (d4 = its flat index): d0 raw source
| frames to a4, the voice advanced by them, exactly as the stock renderer leaves both -- without its
| per-call setup (about 335 instructions and 7 a frame of position walk for a 6-instruction-a-frame
| copy). The stock setup recomputes the voice's segments, loop mode and direction from the track's
| settings every call; the reader runs only where that is known to change nothing:
|   - the last stock render of this record left its segments (+40..+63), loop mode (+23) and
|     direction (+36) as it found them (mu_rd_stable), and
|   - the settings it read are the same now (mu_rd_sig: STRT, LEN, RATE, LOOP, TSTR of the lane), and
|   - the voice plays forward, untimestretched, FLEX, its sample still loaded, and every frame asked
|     for lies inside the current segment (no end, no loop wrap this call).
| Anything else is the stock render, which then decides whether the reader may take the next call.
| The frames come through stock's own position-to-memory routine (pointer and contiguous run for a
| position: the page table of the sample arena), copied by stock's four formats.
| The timestretch window of the record (+26, +80) stands still while the reader runs: untimestretched
| it crossfades a position with itself. +76 moves with +72 so a window left mid-fade stays aligned.
| Clobbers d0/d1/a0/a1, as the stock call.
        .equ    RD_MAP, 0x40095bdc          | (voice, position) -> d0 = address, d1 = frames there
        .equ    RD_LANES, 0x80000510        | + 384 * the render's second argument + 48 * track
.fetch:
        tst.b   mu_reader
        beq.w   .render_count
        PBEG    4
        lea     -36(%sp),%sp
        movem.l %d2-%d7/%a2-%a4,(%sp)
        move.l  %d0,%d6                   | frames
        bsr.w   .voice_a2                 | the voice
        move.l  48(%a5),%d0
        moveq   #48,%d1
        mulu.l  %d1,%d0
        move.l  44(%a5),%d1
        move.l  #384,%d2
        mulu.l  %d2,%d1
        add.l   %d1,%d0
        lea     (RD_LANES).l,%a0
        adda.l  %d0,%a0                   | the lane the stock setup reads
        move.w  2(%a0),%d2
        swap    %d2
        move.w  4(%a0),%d2                | d2 = STRT, LEN words
        mvz.w   6(%a0),%d3
        lsl.l   #8,%d3
        move.b  24(%a0),%d3
        lsl.l   #8,%d3
        move.b  28(%a0),%d3               | d3 = RATE word, LOOP, TSTR
| Y0: MULTIWAV, an extension of a layered track plays its own layer: the lane's STRT is the newest note's,
| so the STRT word its own last stock render saw (mu_rd_sig) stands in for it, here and in .render_own.
        move.l  48(%a5),%d0
        lea     mw_on,%a0
        tst.b   (%a0,%d0.l)
        beq.s   8f
        cmpi.l  #PRIM_FLAT,%d4
        bcc.s   8f
        lea     mu_rd_sig(%pc),%a0
        move.l  %d4,%d0
        lsl.l   #3,%d0
        move.w  (%a0,%d0.l),%d0
        swap    %d2
        move.w  %d0,%d2
        swap    %d2
8:      lea     mu_rd_sig(%pc),%a3
        move.l  %d4,%d0
        lsl.l   #3,%d0
        adda.l  %d0,%a3                   | this extension's two longs
        lea     mu_rd_stable(%pc),%a0
        tst.b   (%a0,%d4.l)
        beq.w   .fd_fresh
        cmp.l   (%a3),%d2
        bne.w   .fd_stock
        cmp.l   4(%a3),%d3
        bne.w   .fd_stock
.fd_checks:
        tst.b   (%a2)
        beq.w   .fd_stock                 | idle: stock clears the destination
        moveq   #1,%d0
        cmp.b   20(%a2),%d0
        bne.w   .fd_stock                 | not FLEX (1): STATIC (0) streams through another routine
        tst.b   24(%a2)
        bne.w   .fd_stock                 | timestretched
        tst.w   36(%a2)
        ble.w   .fd_stock                 | reverse
        move.b  34(%a2),%d0
        cmp.b   35(%a2),%d0
        bne.w   .fd_stock                 | a direction change pending
        movea.l 4(%a2),%a0                | the sample slot, as stock's first checks
        tst.l   8(%a0)
        bne.w   .fd_stock
        tst.l   16(%a0)
        ble.w   .fd_stock
        move.l  20(%a0),%d0
        cmp.l   16(%a2),%d0
        bne.w   .fd_stock
        move.l  72(%a2),%d0
        cmp.l   68(%a2),%d0
        bne.w   .fd_stock                 | read and nominal positions apart
        cmp.l   48(%a2),%d0
        blt.w   .fd_stock
        add.l   %d6,%d0
        cmp.l   52(%a2),%d0
        blt.s   .fd_inseg
| S3: the fetch reaches the segment's end. A plain forward loop (loop mode 1, the record's three
| segments one and the same, as a looped sample has them once it plays) the reader wraps itself
| (.fd_run); anything else is stock's end and loop logic. Before, every wrap was a stock render,
| and on a unit a stock render that comes once in twenty chunks costs about a third of a frame
| (read on Zach's unit, 27 Nov 2026, a 337-frame single cycle: one voice, worst chunk 32 % against
| 5 % average; five voices put frames late 3-4 times a second). mu_wrap 0 keeps the stock render.
        tst.b   mu_wrap
        beq.w   .fd_stock
        moveq   #1,%d0
        cmp.b   23(%a2),%d0
        bne.w   .fd_stock
        move.l  48(%a2),%d0
        cmp.l   40(%a2),%d0
        bne.w   .fd_stock
        cmp.l   56(%a2),%d0
        bne.w   .fd_stock
        move.l  52(%a2),%d0
        cmp.l   44(%a2),%d0
        bne.w   .fd_stock
        cmp.l   60(%a2),%d0
        bne.w   .fd_stock
        cmp.l   48(%a2),%d0
        ble.w   .fd_stock                 | no frames in the loop
.fd_inseg:
        PEND    4
        PBEG    5
        moveq   #0,%d7
        move.b  30(%a2),%d7               | 0 24-bit mono, 1 24-bit stereo, 2 16-bit mono, 3 16-bit stereo
        cmpi.l  #3,%d7
        bhi.w   .fd_stock
        btst    #0,%d7                    | S5: stereo frames: the chunk is not mono (.re_fetched)
        beq.s   1f
        clr.b   mu_monoq
1:
        moveq   #2,%d0
        cmp.b   mu_reader,%d0
        beq.w   .fd_proof
        movea.l %a4,%a3
        bsr.w   .fd_own
        addq.l  #1,mu_rd_own
        PEND    7
        movem.l (%sp),%d2-%d7/%a2-%a4
        lea     36(%sp),%sp
        rts
| S3: a new note's record, as the voice initializer leaves it (+24 ff: timestretch not resolved, +26 0:
| no window yet). Its first stock render sets the loop mode (+23) and the direction and rate word (+36)
| from the lane, resolves +24 to 0, opens a plain window (+26 1, +76 0, +80 512 less the frames) and
| reads the frames; the segments are the initializer's already (the port's mu_dbg look, first_render.py).
| The +36 word is worked out here as stock's setup works it out (0x40007a3a..0x40007a78): the lane's RATE word
| less 0x4000 (0x4000 past 0x3eff), negated when the record's direction bytes +34 / +35 differ; a sign change
| from the record's old word copies +68 to +64. The loop mode is made from the lane's LOOP as stock makes it
| (S4), and the reader reads the note from its first chunk. On a unit that stock render, coming once a
| note, cost about a quarter of a frame (one voice, the chunk with a new note 36-38 % against 5 % average).
| ZK: S3 kept the +36 word of a first stock render, keyed on STRT / LEN, RATE / LOOP / TSTR and the slot, 32
| at a time: a layered set's notes and layers outnumbered them and 18 % of notes on the unit still took the
| stock render. mu_first 0 keeps the stock render.
.fd_fresh:
        tst.b   mu_first
        beq.w   .fd_stock
        tst.b   (%a2)
        beq.w   .fd_stock
        moveq   #-1,%d0
        cmp.b   24(%a2),%d0
        bne.w   .fd_stock
        tst.b   26(%a2)
        bne.w   .fd_stock
        moveq   #1,%d0
        cmp.b   20(%a2),%d0
        bne.w   .fd_stock
        move.l  %d3,%d0                   | S4: LOOP AUTO takes the sample's own attribute: stock's to work out
        lsr.l   #8,%d0
        andi.l  #0xff,%d0
        cmpi.l  #1,%d0
        beq.w   .fd_stock
        move.l  %d3,%d7                   | ZK: the rate word, as stock's setup (d7 is free until .fd_inseg)
        clr.w   %d7
        swap    %d7                       | the lane's RATE word
        subi.l  #0x4000,%d7
        cmpi.l  #0x3eff,%d7
        ble.s   1f
        move.l  #0x4000,%d7
1:      move.b  34(%a2),%d0
        cmp.b   35(%a2),%d0
        beq.s   2f
        neg.l   %d7
2:      tst.l   %d7
        ble.w   .fd_stock                 | reverse or still: stock's
3:      moveq   #2,%d0                    | the proof renders the record as it came (.fd_proof)
        cmp.b   mu_reader,%d0
        bne.s   4f
        lea     -8(%sp),%sp
        movem.l %a0-%a1,(%sp)
        lea     mu_pf_fresh(%pc),%a0
        movea.l %a2,%a1
        moveq   #41,%d0
5:      move.l  (%a1)+,(%a0)+
        subq.l  #1,%d0
        bpl.s   5b
        movem.l (%sp),%a0-%a1
        lea     8(%sp),%sp
        moveq   #1,%d0
        move.b  %d0,mu_pf_tpl
4:      move.l  %d3,%d0                   | S4: the loop mode as stock makes it from the lane's LOOP
        lsr.l   #8,%d0                    | (0 OFF -> 0, 2 ON -> 1, 3 PIPO -> 2), never a kept one: a kept
        andi.l  #0xff,%d0                 | one was the first note's, whatever the setting had been then
        beq.s   6f
        subq.l  #1,%d0
6:      move.b  %d0,23(%a2)
        mvs.w   36(%a2),%d0               | stock: a word whose sign changes to plus copies +68 to +64
        eor.l   %d7,%d0
        bge.s   7f
        move.l  68(%a2),64(%a2)
7:      move.w  %d7,36(%a2)
        clr.b   24(%a2)
        moveq   #1,%d0
        move.b  %d0,26(%a2)
        clr.l   76(%a2)
        move.l  #512,%d0
        move.l  %d0,80(%a2)
        move.l  %d2,(%a3)
        move.l  %d3,4(%a3)
        lea     mu_rd_stable(%pc),%a0
        moveq   #1,%d0
        move.b  %d0,(%a0,%d4.l)
        addq.l  #1,mu_tpl_hits
        lea     mu_pcw(%pc),%a0           | S6: a new note: its loop's start is asked for once (.fd_map)
        move.l  %d4,%d0
        lsl.l   #4,%d0
        clr.l   8(%a0,%d0.l)
        bra.w   .fd_checks
| mu_reader 2, the port's proof: the same fetch both ways from the same record, the frames and the
| positions compared, the stock result kept. A frame may differ only where the record is in its
| crossfade window (+26 negative before or after the fetch), by the rounding of stock's two fade
| weights (under 1/16384 of the sample).
.fd_proof:
        lea     mu_pf_rec(%pc),%a0
        movea.l %a2,%a1
        moveq   #41,%d0
1:      move.l  (%a1)+,(%a0)+
        subq.l  #1,%d0
        bpl.s   1b
        move.b  26(%a2),%d2               | the window state the fetch starts in
        lea     mu_pf_buf(%pc),%a3
        bsr.w   .fd_own
        move.l  76(%a2),-(%sp)
        move.l  68(%a2),-(%sp)
        move.l  72(%a2),-(%sp)
        lea     mu_pf_rec(%pc),%a0
        tst.b   mu_pf_tpl                 | S3: set up in .fd_fresh: stock gets the record as it came,
        beq.s   6f                        | and what it sets is compared with what was kept
        lea     mu_pf_fresh(%pc),%a0
6:      movea.l %a2,%a1
        moveq   #41,%d0
1:      move.l  (%a0)+,(%a1)+
        subq.l  #1,%d0
        bpl.s   1b
        move.l  %d6,%d0
        bsr.w   .render_count
        tst.b   mu_pf_tpl
        beq.s   7f
        clr.b   mu_pf_tpl
        addq.l  #1,mu_pf_tpln
        move.b  23(%a2),%d0
        cmp.b   mu_pf_rec+23(%pc),%d0
        bne.s   8f
        move.w  36(%a2),%d0
        cmp.w   mu_pf_rec+36(%pc),%d0
        bne.s   8f
        tst.b   24(%a2)
        bne.s   8f
        moveq   #1,%d0
        cmp.b   26(%a2),%d0
        beq.s   7f
8:      addq.l  #1,mu_pf_badtpl
7:
        move.l  (%sp)+,%d0
        cmp.l   72(%a2),%d0
        beq.s   1f
        addq.l  #1,mu_pf_badpos
1:      move.l  (%sp)+,%d0
        cmp.l   68(%a2),%d0
        beq.s   1f
        addq.l  #1,mu_pf_badpos
1:      move.l  (%sp)+,%d0
        cmp.l   76(%a2),%d0
        beq.s   1f
        addq.l  #1,mu_pf_bad76
1:      tst.b   mu_wrapped
        beq.s   1f
        addq.l  #1,mu_pf_wraps
1:      movea.l %a4,%a0
        lea     mu_pf_buf(%pc),%a1
        move.l  %d6,%d5
        add.l   %d5,%d5                   | two words a frame
        bra.s   4f
2:      move.l  (%a0)+,%d0                | stock
        move.l  (%a1)+,%d1                | the reader
        cmp.l   %d0,%d1
        beq.s   4f
        tst.b   %d2
        blt.s   5f
        tst.b   26(%a2)
        bge.s   3f                        | no crossfade before or after: any difference is a fault
5:
        sub.l   %d0,%d1
        bpl.s   1f
        neg.l   %d1
1:      tst.l   %d0
        bpl.s   1f
        neg.l   %d0
1:      moveq   #14,%d3
        lsr.l   %d3,%d0
        cmp.l   %d0,%d1
        bhi.s   3f
        addq.l  #1,mu_pf_xf
        bra.s   4f
3:      addq.l  #1,mu_pf_bad
        tst.l   mu_pf_first
        bne.s   4f
        move.l  -4(%a0),%d3               | stock's word
        move.l  %d3,mu_pf_first
        move.l  -4(%a1),%d3               | the reader's
        move.l  %d3,mu_pf_first+4
        move.l  %d5,mu_pf_first+8         | words left
        move.l  %d6,mu_pf_first+12        | frames
        move.b  %d2,mu_pf_first+16        | the window state before
        move.b  26(%a2),%d3               | ... and after
        move.b  %d3,mu_pf_first+17
        move.l  80(%a2),%d3
        move.l  %d3,mu_pf_first+20
4:      subq.l  #1,%d5
        bge.s   2b
        addq.l  #1,mu_pf_n
        movem.l (%sp),%d2-%d7/%a2-%a4
        lea     36(%sp),%sp
        rts
| The reader itself: d6 frames of voice a2 (format d7) to a3. Clobbers d0/d1/d3/d5/a0/a1/a3.
| S1: the address is kept between fetches (mu_pc, 16 bytes a voice: the position it is for, its
| address, the frames left in that contiguous run, the sample slot). Stock's map routine was called
| for every fetch, and a run is up to a page of the sample arena (about 60 chunks): it is asked again
| only when the run is used up, or the voice is not where the last fetch left it (a stock render in
| between, a new record). mu_pcache 0 asks every time.
.fd_own:
        move.l  %d6,%d5                   | frames left
        clr.b   mu_wrapped
.fd_run:
        move.l  72(%a2),%d0               | S3: at the segment's end (.fetch let a plain loop through):
        cmp.l   52(%a2),%d0               | on from the loop's start
        blt.s   1f
        move.l  48(%a2),%d0
        move.l  %d0,72(%a2)
        moveq   #1,%d0
        move.b  %d0,mu_wrapped
1:      lea     mu_pc(%pc),%a1
        move.l  %d4,%d0
        lsl.l   #4,%d0
        adda.l  %d0,%a1
        tst.b   mu_pcache
        beq.s   .fd_map
        move.l  72(%a2),%d0
        cmp.l   (%a1),%d0
        bne.s   .fd_map
        move.l  4(%a2),%d0
        cmp.l   12(%a1),%d0
        bne.s   .fd_map
        move.l  8(%a1),%d1
        ble.s   .fd_map
        move.l  4(%a1),%d0
        bra.w   .fd_have
| S6: the loop's start has its own entry (mu_pcw: position, address, frames in the run, slot). A wrap
| put the voice at a position the last fetch did not end on, so every wrap asked stock's map routine
| (a single cycle of 337 frames: once in 21 chunks a voice, and a stock routine that runs that seldom
| runs from memory, not from the cache). The entry is filled by the first wrap of a note and dropped
| at a new note (.fd_fresh) and at any stock render (.fd_stock). mu_wcache 0 asks every wrap.
.fd_map:
        tst.b   mu_wcache
        beq.s   .fd_map1
        lea     mu_pcw(%pc),%a0
        move.l  %d4,%d0
        lsl.l   #4,%d0
        adda.l  %d0,%a0
        move.l  72(%a2),%d0
        cmp.l   (%a0),%d0
        bne.s   .fd_map1
        move.l  4(%a2),%d0
        cmp.l   12(%a0),%d0
        bne.s   .fd_map1
        move.l  8(%a0),%d1
        ble.s   .fd_map1
        move.l  %d1,8(%a1)
        move.l  %d0,12(%a1)
        move.l  4(%a0),%d0
        addq.l  #1,mu_wc_hits
        bra.s   .fd_have
.fd_map1:
        addq.l  #1,mu_map_n
        move.l  72(%a2),-(%sp)
        move.l  %a2,-(%sp)
        jsr     (RD_MAP).l
        addq.l  #8,%sp
        tst.l   %d1
        ble.w   .fd_end
        lea     mu_pc(%pc),%a1
        move.l  %d4,%d3
        lsl.l   #4,%d3
        adda.l  %d3,%a1
        move.l  %d1,8(%a1)
        move.l  4(%a2),%d3
        move.l  %d3,12(%a1)
        move.l  72(%a2),%d3               | S6: the loop's start: kept for the next wrap
        cmp.l   48(%a2),%d3
        bne.s   .fd_have
        lea     mu_pcw(%pc),%a0
        move.l  %d0,-(%sp)
        move.l  %d4,%d0
        lsl.l   #4,%d0
        adda.l  %d0,%a0
        move.l  (%sp)+,%d0
        move.l  %d3,(%a0)
        move.l  %d0,4(%a0)
        move.l  %d1,8(%a0)
        move.l  4(%a2),%d3
        move.l  %d3,12(%a0)
.fd_have:
        PEND    5
        PBEG    6
        cmp.l   %d5,%d1
        bls.s   1f
        move.l  %d5,%d1
1:      move.l  52(%a2),%d3               | S3: never past the segment's end
        sub.l   72(%a2),%d3
        cmp.l   %d3,%d1
        bls.s   1f
        move.l  %d3,%d1
1:      add.l   %d1,72(%a2)
        sub.l   %d1,%d5
        sub.l   %d1,8(%a1)
        move.l  72(%a2),%d3
        move.l  %d3,(%a1)
        movea.l %d0,%a0
        move.l  %d1,%d0
        cmpi.l  #3,%d7
        beq.s   .fd_s16n
        cmpi.l  #2,%d7
        beq.s   .fd_m16n
        tst.l   %d7
        beq.s   .fd_m24n
        bra.s   .fd_s24n
.fd_s16:
        move.w  (%a0)+,(%a3)+
        clr.w   (%a3)+
        move.w  (%a0)+,(%a3)+
        clr.w   (%a3)+
.fd_s16n:
        subq.l  #1,%d0
        bge.s   .fd_s16
        bra.s   .fd_next
.fd_m16:
        mvz.w   (%a0)+,%d1
        swap    %d1
        move.l  %d1,(%a3)+
        move.l  %d1,(%a3)+
.fd_m16n:
        subq.l  #1,%d0
        bge.s   .fd_m16
        bra.s   .fd_next
.fd_m24:
        move.l  (%a0),%d1
        addq.l  #3,%a0
        clr.b   %d1
        move.l  %d1,(%a3)+
        move.l  %d1,(%a3)+
.fd_m24n:
        subq.l  #1,%d0
        bge.s   .fd_m24
        bra.s   .fd_next
.fd_s24:
        move.l  (%a0)+,%d1
        move.l  %d1,%d3
        swap    %d3
        move.w  (%a0)+,%d3
        clr.b   %d1
        lsl.l   #8,%d3
        move.l  %d1,(%a3)+
        move.l  %d3,(%a3)+
.fd_s24n:
        subq.l  #1,%d0
        bge.s   .fd_s24
.fd_next:
        PEND    6
        PBEG    5
        PBEG    7
        move.l  %a0,4(%a1)                | the address after the frames copied
        tst.l   %d5
        bgt.w   .fd_run
        bra.s   .fd_done
.fd_end:                                  | no frames at the position: the voice ends, as stock
        clr.b   (%a2)
        bra.s   2f
1:      clr.l   (%a3)+
        clr.l   (%a3)+
2:      subq.l  #1,%d5
        bge.s   1b
.fd_done:
        move.l  72(%a2),%d0               | S3: ended on the segment's last frame: the loop's start is next
        cmp.l   52(%a2),%d0
        blt.s   1f
        tst.b   mu_wrap_end
        beq.s   1f
        move.l  48(%a2),%d0
        move.l  %d0,72(%a2)
        moveq   #1,%d0
        move.b  %d0,mu_wrapped
1:      tst.b   mu_wrapped
        bne.s   2f
        add.l   %d6,68(%a2)
        add.l   %d6,76(%a2)
        rts
2:      move.l  72(%a2),%d0               | wrapped: the nominal position is the read one, and the
        move.l  %d0,68(%a2)               | crossfade's other position goes round the loop with them
        move.l  76(%a2),%d0
        add.l   %d6,%d0
        move.l  52(%a2),%d1
        sub.l   48(%a2),%d1
3:      cmp.l   52(%a2),%d0
        blt.s   4f
        sub.l   %d1,%d0
        bra.s   3b
4:      move.l  %d0,76(%a2)
        rts
| The stock render, and whether it changed the record's segments, loop mode or direction.
.fd_stock:
        clr.b   mu_monoq                  | S5: stock's frames: not taken as mono
        lea     mu_pcw(%pc),%a0           | S6: and the loop's start is asked for again
        move.l  %d4,%d0
        lsl.l   #4,%d0
        clr.l   8(%a0,%d0.l)
        move.l  %d2,(%a3)
        move.l  %d3,4(%a3)
        lea     -28(%sp),%sp
        move.l  40(%a2),(%sp)
        move.l  44(%a2),4(%sp)
        move.l  48(%a2),8(%sp)
        move.l  52(%a2),12(%sp)
        move.l  56(%a2),16(%sp)
        move.l  60(%a2),20(%sp)
        mvz.w   36(%a2),%d0
        lsl.l   #8,%d0
        move.b  23(%a2),%d0
        move.l  %d0,24(%sp)
        tst.b   mu_dbg                    | the port's look at a first render: the record before and after
        bne.w   .Ldbg
.Ldbg_r:
8:
        move.l  %d6,%d0
        bsr.w   .render_own
        .pushsection .text,1
.Ldbg:
        lea     mu_rd_stable(%pc),%a0
        tst.b   (%a0,%d4.l)
        bne.w   .Ldbg_r
        move.l  mu_dbg_n(%pc),%d0
        cmpi.l  #12,%d0
        bcc.w   .Ldbg_r
        addq.l  #1,mu_dbg_n
        move.l  #344,%d1
        mulu.l  %d1,%d0
        lea     mu_dbg_rec,%a0
        adda.l  %d0,%a0
        move.l  %a0,mu_dbg_at
        movea.l %a2,%a1
        moveq   #41,%d0
.Ldbg7a:
        move.l  (%a1)+,(%a0)+
        subq.l  #1,%d0
        bpl.s   .Ldbg7a
        move.l  %d6,(%a0)+                | the frames asked for
        move.l  %d4,(%a0)                 | the voice
        move.l  %d6,%d0
        bsr.w   .render_own
        movea.l mu_dbg_at(%pc),%a0
        lea     176(%a0),%a0
        movea.l %a2,%a1
        moveq   #41,%d0
.Ldbg7b:
        move.l  (%a1)+,(%a0)+
        subq.l  #1,%d0
        bpl.s   .Ldbg7b
        bra.w   .Ldbg_9
        .popsection
.Ldbg_9:
9:      moveq   #0,%d1
        move.l  40(%a2),%d0
        cmp.l   (%sp),%d0
        bne.s   1f
        move.l  44(%a2),%d0
        cmp.l   4(%sp),%d0
        bne.s   1f
        move.l  48(%a2),%d0
        cmp.l   8(%sp),%d0
        bne.s   1f
        move.l  52(%a2),%d0
        cmp.l   12(%sp),%d0
        bne.s   1f
        move.l  56(%a2),%d0
        cmp.l   16(%sp),%d0
        bne.s   1f
        move.l  60(%a2),%d0
        cmp.l   20(%sp),%d0
        bne.s   1f
        mvz.w   36(%a2),%d0
        lsl.l   #8,%d0
        move.b  23(%a2),%d0
        cmp.l   24(%sp),%d0
        bne.s   1f
        moveq   #1,%d1
1:      lea     28(%sp),%sp
        tst.b   mu_rd_trust               | R9: one stock render is enough (see mu_rd_trust)
        beq.s   2f
        moveq   #1,%d1
2:      lea     mu_rd_stable(%pc),%a0
        move.b  %d1,(%a0,%d4.l)
        addq.l  #1,mu_rd_stock
        movem.l (%sp),%d2-%d7/%a2-%a4
        lea     36(%sp),%sp
        rts

| Render extension d3 (1..3) of track d2 into mu_scratch + (d3-1)*512 as
| d5 stereo frames at the PRIMARY's source rate (d7 = primary increment).
|
| r = inc_ext / inc_primary (Q16).  Output frame j sits at p + j*r in the
| fetch buffer, linearly interpolated.  The renderer advances the voice by
| every frame it fetches, so nothing fetched may be dropped: the frames from
| the next start's floor onward (one or two) are carried to the next chunk,
| and p stays in [0,1) relative to the first carried frame.  A voice fresh
| from mu_voice_trigger has no carried frames and p = 0.
.render_ext:
        TBEG    3                         | Q9: the extension's render, fetch and interpolation
        PBEG    1
        clr.b   mu_fused
        clr.b   mu_ism
        lea     -36(%sp),%sp
        movem.l %d2-%d7/%a2-%a4,(%sp)
        move.l  %d2,%d4
        lsl.l   #3,%d4
        sub.l   %d2,%d4                   | track * 7
        add.l   %d3,%d4
        subq.l  #1,%d4                    | d4 = flat extension index
        lea     mu_scratch(%pc),%a3     | a3 = output (the one scratch buffer)
        bsr.w   .voice_a2
        tst.b   (%a2)
        bne.s   .re_active
.re_idle:
        move.l  %d5,%d0                   | idle voice: silence
        bra.s   .re_zero_next
.re_zero:
        clr.l   (%a3)+
        clr.l   (%a3)+
.re_zero_next:
        subq.l  #1,%d0
        bpl.s   .re_zero
        bra.w   .re_out

.re_active:
| MULTI (233): r is the voice's ratio to the primary (mu_ext_ratio, rebased at each new note), so
| the voice follows the primary's live increment. A voice with no ratio falls back to 209's.
        lea     mu_ext_ratio(%pc),%a0
        move.l  (%a0,%d4.l*4),%d6
        bne.w   .re_have_ratio
| r16 = inc_ext * 65536 / inc_primary, with 32-bit divides: both >> 8, then
| the integer part and two 8-bit fraction digits.
        lea     mu_extra_increment(%pc),%a0
        move.l  (%a0,%d4.l*4),%d0
        lsr.l   #8,%d0                    | a
        move.l  %d7,%d1
        lsr.l   #8,%d1                    | b
        bne.s   .re_div
        move.l  #0x10000,%d6
        bra.s   .re_have_ratio
.re_div:
        move.l  %d0,%d3
        divu.l  %d1,%d3                   | q
        move.l  %d3,%d6
        swap    %d6
        clr.w   %d6                       | q << 16
        mulu.l  %d1,%d3
        sub.l   %d3,%d0                   | rem
        lsl.l   #8,%d0
        move.l  %d0,%d3
        divu.l  %d1,%d3                   | first fraction digit
        move.l  %d3,%d2
        lsl.l   #8,%d2
        add.l   %d2,%d6
        mulu.l  %d1,%d3
        sub.l   %d3,%d0
        lsl.l   #8,%d0
        divu.l  %d1,%d0                   | second fraction digit
        add.l   %d0,%d6                   | d6 = r
.re_have_ratio:
        PEND    1
        PBEG    2
        tst.b   mu_unity
        beq.s   .re_ratio_done
        move.l  %d7,%d1                   | R7: the track is at 1.0, so the voice's ratio to it is its
        moveq   #10,%d0                   | ratio to the primary times the primary's own (Q26 -> Q16)
        lsr.l   %d0,%d1
        move.l  %d6,%d0
        bsr.w   mu_mul16
        move.l  %d0,%d6
.re_ratio_done:
        PEND    2
        PBEG    3
        tst.l   %d5
        beq.w   .re_out                   | nothing to produce this chunk

| MULTI's fast path: a voice at the primary's rate (a multisample's own note,
| PTCH 0, as the primary's) with no carried frames fetches its frames straight
| into the output, no interpolation.
        cmpi.l  #0x10000,%d6
        bne.w   .re_slow
        lea     mu_ext_carry(%pc),%a0
        tst.l   (%a0,%d4.l*4)
        bne.s   .re_slow
        lea     mu_ext_phase(%pc),%a0
        tst.l   (%a0,%d4.l*4)
        bne.s   .re_slow
        cmpi.l  #63,%d5
        bhi.s   .re_slow
        movea.l %a3,%a4
        move.l  %d5,%d0
        PEND    3
        TBEG    4
        bsr.w   .fetch
        TEND    4
        addq.l  #1,mu_fast
        bra.w   .re_out
.re_slow:
        addq.l  #1,mu_slow
        moveq   #1,%d0                    | S5: until a fetch of this chunk says otherwise (.fetch)
        move.b  %d0,mu_monoq

| Carried frames go to the front of the fetch buffer.
        lea     mu_fetch(%pc),%a4
        lea     mu_ext_carry(%pc),%a0
        move.l  (%a0,%d4.l*4),%d2         | carried frames c (0..2)
        move.l  %d4,%d0
        lsl.l   #4,%d0                    | 16 bytes of history per voice
        lea     mu_ext_hist(%pc),%a0
        adda.l  %d0,%a0
        move.l  (%a0)+,(%a4)
        move.l  (%a0)+,4(%a4)
        move.l  (%a0)+,8(%a4)
        move.l  (%a0),12(%a4)

| last = max(floor(p+(N-1)r)+1, floor(p+N*r)); frames needed = last+1.
        lea     mu_ext_phase(%pc),%a0
        move.l  (%a0,%d4.l*4),%d3         | p
        move.l  %d5,%d0
        subq.l  #1,%d0
        mulu.l  %d6,%d0
        add.l   %d3,%d0
        clr.w   %d0
        swap    %d0
        addq.l  #1,%d0                    | m
        move.l  %d5,%d1
        mulu.l  %d6,%d1
        add.l   %d3,%d1
        clr.w   %d1
        swap    %d1                       | k
        cmp.l   %d1,%d0
        bcc.s   .re_last
        move.l  %d1,%d0
.re_last:
        addq.l  #1,%d0                    | total frames in the buffer
        cmpi.l  #FETCH_FRAMES,%d0
        bls.s   .re_total_ok
        move.l  #FETCH_FRAMES,%d0         | out of range: cap, never overrun
.re_total_ok:
        movea.l %d0,%a2                   | a2 = total
        PEND    3
        sub.l   %d2,%d0                   | frames to fetch
        ble.s   .re_fetched
        move.l  %d2,%d1
        lsl.l   #3,%d1
        adda.l  %d1,%a4                   | fetch after the carried frames
.re_fetch:
        move.l  %d0,%d1
        cmpi.l  #63,%d1
        bls.s   .re_fetch_n
        moveq   #63,%d1
.re_fetch_n:
        sub.l   %d1,%d0
        move.l  %d0,-(%sp)
        move.l  %d1,-(%sp)
        move.l  %d1,%d0
        TBEG    4
        bsr.w   .fetch
        TEND    4
        move.l  (%sp)+,%d1
        move.l  (%sp)+,%d0
        lsl.l   #3,%d1
        adda.l  %d1,%a4
        tst.l   %d0
        bgt.s   .re_fetch
.re_fetched:
        PBEG    8

| Interpolate d5 output frames.  Sample words are 16-bit PCM << 16, so the
| difference is taken on the top halves and scaled by a 13-bit fraction.
| R3: the top halves are read as words (the same values in 7 instructions a channel for 11), and
| where MULTIFILTER is off on the track the frames go straight into the track's mix with the voice's
| gain (.re_mix / .re_mixenv: one pass for the three over mu_scratch; mu_fused tells .ext_loop).
| mu_fuse 0 keeps the separate passes (the port's comparison).
        lea     mu_fetch(%pc),%a4
        move.l  %d3,%d2                   | pos = p
        move.l  %d5,%d7
        subq.l  #1,%d7
        tst.b   mu_fuse
        beq.w   .re_interp0
        cmpi.l  #PRIM_FLAT,%d4
        bcc.w   .re_interp0               | the primary is written: the mix starts with it
        move.l  (%sp),%d0                 | the track (.render_ext's saved d2)
        lea     mflt_on,%a0
        tst.b   (%a0,%d0.l)
        bne.w   .re_interp0               | the filter wants the voice alone first
        moveq   #1,%d0
        move.b  %d0,mu_fused
        movea.l mu_vdst,%a3               | the track's mix, or vl_stage (T9)
| S5: a mono sample's frames are the same word twice (.fd_m16, .fd_m24), so one interpolation serves
| both channels (.re_mixm / .re_mixenvm: 23 instructions a frame for 30, 26 for 36; the same values).
| Taken when every fetch of this chunk was the reader's own of a mono sample (mu_monoq) and the two
| frames at the buffer's head, which may be carried from the chunk before, are mono too. On Zach's unit
| (27 Nov 2026, 16-bit mono single cycles, seven voices) this loop was two thirds of MULTI's time.
| mu_mono 0 keeps the stereo loops.
        clr.b   mu_ism
        tst.b   mu_mono
        beq.s   8f
        tst.b   mu_monoq
        beq.s   8f
        moveq   #1,%d0
        cmp.b   mu_reader,%d0
        bne.s   8f
        move.l  (%a4),%d0
        cmp.l   4(%a4),%d0
        bne.s   8f
        move.l  8(%a4),%d0
        cmp.l   12(%a4),%d0
        bne.s   8f
        moveq   #1,%d0
        move.b  %d0,mu_ism
        addq.l  #1,mu_monoc
        tst.b   mu_dbg                    | the port's check: is every frame of the buffer mono?
        bne.w   .Lmono1
.Lmono1_r:
8:
        .pushsection .text,1
.Lmono1:
        move.l  %a2,%d0                   | total frames
        movea.l %a4,%a0
        bra.s   .Lmono1_7
.Lmono1_6:
        move.l  (%a0),%d1
        cmp.l   4(%a0),%d1
        beq.s   .Lmono1_5
        addq.l  #1,mu_dbg_lr
        tst.l   mu_dbg_lr1
        bne.s   .Lmono1_5
        move.l  %d4,mu_dbg_lr1            | the first: voice, frames left, total, the two words
        move.l  %d0,mu_dbg_lr1+4
        move.l  %a2,mu_dbg_lr1+8
        move.l  (%a0),%d1
        move.l  %d1,mu_dbg_lr1+12
        move.l  4(%a0),%d1
        move.l  %d1,mu_dbg_lr1+16
.Lmono1_5:
        addq.l  #8,%a0
.Lmono1_7:
        subq.l  #1,%d0
        bpl.s   .Lmono1_6
        bra.w   .Lmono1_r
        .popsection
        PEND    8
        PBEG    9
        move.l  40(%sp),%d0               | the voice's gain (.ext_loop pushed it), Q16
        cmpi.l  #65536,%d0
        bcs.w   .re_mixenv
        move.l  mu_g0,%d1
        cmpi.l  #65536,%d1
        bcs.w   .re_mixenv
        tst.b   mu_ism
        bne.w   .re_mixm
.re_mix:                                  | full level: -12 dB, a shift by 2
        move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0
        mvz.w   %d2,%d1
        lsr.l   #3,%d1
        mvs.w   8(%a0),%d0
        mvs.w   (%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        asr.l   #2,%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   1f
        move.l  #0x7fff0000,%d3           | past full scale: clip, never wrap
        tst.l   %d0
        bpl.s   1f
        move.l  #0x80000000,%d3
1:      move.l  %d3,(%a3)+
        mvs.w   12(%a0),%d0
        mvs.w   4(%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   4(%a0),%d0
        asr.l   #2,%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   1f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   1f
        move.l  #0x80000000,%d3
1:      move.l  %d3,(%a3)+
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   .re_mix
        bra.w   .re_carry
.re_mixm:                                 | S5: .re_mix for mono frames
        move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0
        mvz.w   %d2,%d1
        lsr.l   #3,%d1
        mvs.w   8(%a0),%d0
        mvs.w   (%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        asr.l   #2,%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   1f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   1f
        move.l  #0x80000000,%d3
1:      move.l  %d3,(%a3)+
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   1f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   1f
        move.l  #0x80000000,%d3
1:      move.l  %d3,(%a3)+
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   .re_mixm
        bra.w   .re_carry
.re_mixenv:                               | under the envelope: the top half times gain / 4
        lsr.l   #2,%d0
        move.l  mu_g0,%d1                 | S0: the gain runs from the last chunk's to this one's, a step
        lsr.l   #2,%d1                    | a frame (it was one value a chunk: a staircase under a short
        sub.l   %d1,%d0                   | release, which clicked)
        divs.l  %d5,%d0
        move.l  %d0,mu_fdg
        move.l  %d1,mu_fgain
        lea     mu_fgain(%pc),%a1
        tst.b   mu_ism
        bne.w   .re_mixenvm
1:      move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0
        mvz.w   %d2,%d1
        lsr.l   #3,%d1
        mvs.w   8(%a0),%d0
        mvs.w   (%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        swap    %d0
        ext.l   %d0
        muls.l  (%a1),%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   2f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   2f
        move.l  #0x80000000,%d3
2:      move.l  %d3,(%a3)+
        mvs.w   12(%a0),%d0
        mvs.w   4(%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   4(%a0),%d0
        swap    %d0
        ext.l   %d0
        muls.l  (%a1),%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   2f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   2f
        move.l  #0x80000000,%d3
2:      move.l  %d3,(%a3)+
        move.l  mu_fdg(%pc),%d1
        add.l   %d1,(%a1)
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   1b
        bra.w   .re_carry
.re_mixenvm:                              | S5: .re_mixenv for mono frames
1:      move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0
        mvz.w   %d2,%d1
        lsr.l   #3,%d1
        mvs.w   8(%a0),%d0
        mvs.w   (%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        swap    %d0
        ext.l   %d0
        muls.l  (%a1),%d0
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   2f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   2f
        move.l  #0x80000000,%d3
2:      move.l  %d3,(%a3)+
        move.l  (%a3),%d3
        add.l   %d0,%d3
        bvc.s   2f
        move.l  #0x7fff0000,%d3
        tst.l   %d0
        bpl.s   2f
        move.l  #0x80000000,%d3
2:      move.l  %d3,(%a3)+
        move.l  mu_fdg(%pc),%d1
        add.l   %d1,(%a1)
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   1b
        bra.w   .re_carry
| S7: the separate way (an edge of MULTIFILTER on, or the primary) for a mono sample: S5's test, one
| interpolation a frame written to both words (17 instructions a frame for 24; the same values), and
| mu_ism tells .ext_loop's mix that the two words of every frame are one (MULTIFILTER sums a frame to
| one channel and writes its result to both, so they still are after it).
.re_interp0:
        tst.b   mu_mono
        beq.w   .re_interp1
        tst.b   mu_monoq
        beq.w   .re_interp1
        moveq   #1,%d0
        cmp.b   mu_reader,%d0
        bne.w   .re_interp1
        move.l  (%a4),%d0
        cmp.l   4(%a4),%d0
        bne.w   .re_interp1
        move.l  8(%a4),%d0
        cmp.l   12(%a4),%d0
        bne.w   .re_interp1
        moveq   #1,%d0
        move.b  %d0,mu_ism
        addq.l  #1,mu_monoc
        tst.b   mu_dbg                    | the port's check, as the one-pass way's
        bne.w   .Lmono2
.Lmono2_r:
8:
        .pushsection .text,1
.Lmono2:
        move.l  %a2,%d0
        movea.l %a4,%a0
        bra.s   .Lmono2_7
.Lmono2_6:
        move.l  (%a0),%d1
        cmp.l   4(%a0),%d1
        beq.s   .Lmono2_5
        addq.l  #1,mu_dbg_lr
        tst.l   mu_dbg_lr1
        bne.s   .Lmono2_5
        move.l  %d4,mu_dbg_lr1
        move.l  %d0,mu_dbg_lr1+4
        move.l  %a2,mu_dbg_lr1+8
        move.l  (%a0),%d1
        move.l  %d1,mu_dbg_lr1+12
        move.l  4(%a0),%d1
        move.l  %d1,mu_dbg_lr1+16
.Lmono2_5:
        addq.l  #8,%a0
.Lmono2_7:
        subq.l  #1,%d0
        bpl.s   .Lmono2_6
        bra.w   .Lmono2_r
        .popsection
        PEND    8
        PBEG    9
.re_interpm:
        move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0
        mvz.w   %d2,%d1
        lsr.l   #3,%d1
        mvs.w   8(%a0),%d0
        mvs.w   (%a0),%d5
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        move.l  %d0,(%a3)+
        move.l  %d0,(%a3)+
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   .re_interpm
        bra.w   .re_carry
.re_interp1:
        PEND    8
        PBEG    9
.re_interp:
        move.l  %d2,%d0
        clr.w   %d0
        swap    %d0
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a0           | &buf[floor(pos)]
        mvz.w   %d2,%d1
        lsr.l   #3,%d1                    | 13-bit fraction
        mvs.w   8(%a0),%d0                | left b
        mvs.w   (%a0),%d5                 | left a
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   (%a0),%d0
        move.l  %d0,(%a3)+
        mvs.w   12(%a0),%d0               | right b
        mvs.w   4(%a0),%d5                | right a
        sub.l   %d5,%d0
        muls.l  %d1,%d0
        asl.l   #3,%d0
        add.l   4(%a0),%d0
        move.l  %d0,(%a3)+
        add.l   %d6,%d2
        subq.l  #1,%d7
        bpl.s   .re_interp
.re_carry:
        PEND    9
        PBEG    10

| Carry buf[k..total-1] and keep p in [0,1) relative to buf[k].
        move.l  %d2,%d0
        clr.w   %d0
        swap    %d0                       | k
        move.l  %a2,%d1
        subq.l  #1,%d1
        cmp.l   %d1,%d0
        bls.s   .re_k_ok
        move.l  %d1,%d0                   | capped fetch: hold at the end
.re_k_ok:
        andi.l  #0xffff,%d2
        lea     mu_ext_phase(%pc),%a0
        move.l  %d2,(%a0,%d4.l*4)
        move.l  %a2,%d1
        sub.l   %d0,%d1                   | frames carried (1 or 2)
        cmpi.l  #2,%d1
        bls.s   .re_carry_n
        moveq   #2,%d1
.re_carry_n:
        lea     mu_ext_carry(%pc),%a0
        move.l  %d1,(%a0,%d4.l*4)
        lsl.l   #3,%d0
        lea     (%a4,%d0.l),%a1           | &buf[k]
        move.l  %d4,%d0
        lsl.l   #4,%d0
        lea     mu_ext_hist(%pc),%a0
        adda.l  %d0,%a0
        move.l  (%a1)+,(%a0)+
        move.l  (%a1)+,(%a0)+
        move.l  (%a1)+,(%a0)+
        move.l  (%a1),(%a0)
        PEND    10
.re_out:
        cmpi.l  #PRIM_FLAT,%d4
        bcc.s   1f
        movem.l (%sp),%d2-%d7/%a2-%a4
        lea     36(%sp),%sp
        TEND    3
        rts
1:      movem.l (%sp),%d2-%d7/%a2-%a4     | the primary: inside its own timer (slot 1)
        lea     36(%sp),%sp
        rts

| R7: the primary of track d2 through the same resampler: d5 stereo frames to the track's buffer
| at r = its increment (d7, Q26) over the track's 1.0. Its state is the flat index 56 + track.
.render_prim:
        clr.b   mu_fused
        clr.b   mu_ism
        lea     -36(%sp),%sp
        movem.l %d2-%d7/%a2-%a4,(%sp)
        moveq   #PRIM_FLAT,%d4
        add.l   %d2,%d4
        movea.l 40(%a5),%a3
        bsr.w   .voice_a2
        tst.b   (%a2)
        beq.w   .re_idle                  | idle: the buffer cleared, as the stock render leaves it
        move.l  %d7,%d6
        moveq   #10,%d0
        lsr.l   %d0,%d6
        PBEG    2
        bra.w   .re_ratio_done

| a2 = the voice record of flat index d4 (an extension, or 56 + track: the stock primary).
| Clobbers d0/d1.
.voice_a2:
        move.l  %d4,%d0
        lea     mu_extra_voices(%pc),%a2
        cmpi.l  #PRIM_FLAT,%d0
        bcs.s   1f
        subi.l  #PRIM_FLAT,%d0
        lea     (VOICES).l,%a2
1:      move.l  #VOICE_SIZE,%d1
        mulu.l  %d1,%d0
        adda.l  %d0,%a2
        rts

| MULTI (233). mu_div16: d0 = d0 * 65536 / d1 (both >> 8, then the integer part and two 8-bit
| fraction digits, as .render_ext's); d1 >> 8 == 0 gives 1.0. Keeps every other register.
mu_div16:
        lea     -12(%sp),%sp
        movem.l %d1-%d3,(%sp)
        lsr.l   #8,%d0                    | a
        lsr.l   #8,%d1                    | b
        bne.s   1f
        move.l  #0x10000,%d0
        bra.s   2f
1:      move.l  %d0,%d3
        divu.l  %d1,%d3                   | q
        move.l  %d3,%d2
        swap    %d2
        clr.w   %d2                       | q << 16
        mulu.l  %d1,%d3
        sub.l   %d3,%d0                   | rem
        lsl.l   #8,%d0
        move.l  %d0,%d3
        divu.l  %d1,%d3
        move.l  %d3,-(%sp)
        lsl.l   #8,%d3
        add.l   %d3,%d2
        move.l  (%sp)+,%d3
        mulu.l  %d1,%d3
        sub.l   %d3,%d0
        lsl.l   #8,%d0
        divu.l  %d1,%d0
        add.l   %d2,%d0
2:      movem.l (%sp),%d1-%d3
        lea     12(%sp),%sp
        rts

| mu_mul16: d0 = d0 * d1 >> 16, both Q16 ratios below 256.0, in 32-bit products:
| R*qh + Rh*ql + (Rl*ql >> 16). Keeps every other register.
mu_mul16:
        lea     -12(%sp),%sp
        movem.l %d1-%d3,(%sp)
        move.l  %d1,%d2
        clr.w   %d2
        swap    %d2                       | qh
        andi.l  #0xffff,%d1               | ql
        move.l  %d0,%d3
        mulu.l  %d2,%d3                   | R * qh
        move.l  %d0,%d2
        clr.w   %d2
        swap    %d2                       | Rh
        mulu.l  %d1,%d2                   | Rh * ql
        add.l   %d2,%d3
        andi.l  #0xffff,%d0               | Rl
        mulu.l  %d1,%d0                   | Rl * ql (< 2^32)
        clr.w   %d0
        swap    %d0
        add.l   %d3,%d0
        movem.l (%sp),%d1-%d3
        lea     12(%sp),%sp
        rts
| ZL / ZN: the render's debug blocks (subsection 1) and probe bodies (2) go here, between the render code and the rest.
        .subsection 3

| Detour at 0x40007978. d0 contains the track number. Selector zero rebuilds
| the exact stock pointer; 1..3 select that track's extension record.
voice_pointer:
        move.l  mu_voice_selector(%pc),%d1
        tst.l   %d1
        beq.s   .stock_pointer
        subq.l  #1,%d1
        move.l  %d1,%a2                   | selector - 1
        move.l  %d0,%d1
        lsl.l   #3,%d0
        sub.l   %d1,%d0                   | track * 7
        move.l  %a2,%d1
        add.l   %d1,%d0
        move.l  #VOICE_SIZE,%d1
        mulu.l  %d1,%d0
        lea     mu_extra_voices(%pc),%a2
        adda.l  %d0,%a2
        jmp     (CONTINUE_POINTER).l
.stock_pointer:
        move.l  #VOICE_SIZE,%d1            | displaced instruction
        mulu.l  %d1,%d0
        movea.l %d0,%a2
        adda.l  #VOICES,%a2
        jmp     (CONTINUE_POINTER).l

| Detour at 0x400334d8.  Stock's formatter table ends at PICKUP; return the
| runtime string for raw type 5 and replay stock's six displaced bytes for
| every existing value.
mu_machine_name:
        move.l  4(%sp),%d0
        cmpi.l  #POLY_TYPE,%d0
        beq.s   .pmn_poly
        cmpi.l  #1,%d0
        bne.s   .pmn_stock
        move.l  mu_ui_machine(%pc),%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   .pmn_stock
.pmn_poly:
        jsr     mf_mname                  | W10: MULTI and the set's four letters (mf.c)
        movea.l %d0,%a0
        rts
.pmn_stock:
        move.l  %d2,-(%sp)
        move.l  8(%sp),%d1
        jmp     (CONTINUE_NAME).l
.mu_machine_name:
        .asciz  "MULTI"
        .balign 2

| ---- VOICE LINK TEST (T7, a test build's own; nothing reads it but a host over USB) ----
| Does a block of eight voices' samples reach a DSP on every frame? Stock's transfer chain (the eDMA
| interrupt 0x40004840, seven steps a frame, the state at 0x46104d3e) gets two steps of the same form
| before its step 4 while vx_on is set: a READ of vx_len*2 words from the core's X memory at vx_off
| (host command 0x89, eDMA channel 1, as step 0), compared with what was sent the frame before, then
| a WRITE of the next block there (host command 0x88, channel 0, as steps 1-6). X:0x180-0x1ff is
| outside both banks; stock effects may use it as scratch. The buffers are DMA'd, so the CPU touches them through
| the uncached alias only and they own whole cache lines. vx_on 0: the three hooks replay stock and
| keep the chain's timing (DMA timer 3 counts, 47,891 a frame).
        .equ    VX_DTCN3, 0xfc07c00c
        .equ    VX_UNC,   0x08000000
        .equ    VX_CS,    0xfc0a400c
        .equ    VX_HICR,  0x20000000
        .equ    VX_HCVR,  0x20000004
        .equ    VX_HTX,   0x2000001c
        .equ    VX_CINT,  0xfc04401c
        .equ    VX_SSRT,  0xfc04401e
        .global vx_on, vx_core, vx_len, vx_off, vx_ph, vx_rd, vx_cw, vx_cr, vx_f, vx_ok, vx_bad, vx_badf, vx_badgot
        .global vx_t0, vx_t4, vx_t4max, vx_tmine, vx_tminemax, vx_tend, vx_tendmax, vx_tendsum, vx_nend
        .global vx_rbuf, vx_wbuf, vx_s0, vx_s4, vx_end
        .balign 4
vx_t0:      .long 0                     | the chain's step 0 began (raw count)
vx_t4:      .long 0                     | step 4's entry, from step 0
vx_t4max:   .long 0
vx_tmine:   .long 0                     | the two added steps, start to end
vx_tminemax: .long 0
vx_tend:    .long 0                     | the chain's last step's start, from step 0
vx_tendmax: .long 0
vx_tendsum: .long 0
vx_nend:    .long 0                     | chains finished
vx_f:       .long 0                     | blocks written
vx_ok:      .long 0, 0, 0, 0            | reads equal to the block written 1, 2, 3, 4 frames before
vx_bad:     .long 0                     | reads equal to none of them
vx_badf:    .long 0                     | vx_f at the last bad read
vx_badgot:  .zero 16                    | its first eight words
vx_off:     .word 0x0800                | the host's address word: y:$800 with VOICE LINK's commands (Y:0x795-0xfff is
                                        | free on both cores); with stock's 0x88 / 0x89 an X address, and the banks
                                        | X:0x2000-0x5fff are full of stock's tables and state (T7 used X:0x180)
vx_on:      .byte 0
vx_core:    .byte 1                     | chip select: 1 = the core of tracks 1-4, 0 = of tracks 5-8
vx_len:     .byte 64                    | bytes a minor loop: the block is vx_len*2 words (128)
vx_ph:      .byte 0
vx_rd:      .byte 1                     | 1: the read step runs (the test); 0: the write alone
vx_cw:      .byte 0x92                  | the write's host command: 0x92 = VOICE LINK's vl_in (Y); 0x88 = stock's (X)
vx_cr:      .byte 0x93                  | the read's: 0x93 = vl_out (Y); 0x89 = stock's (X)
        .balign 16
        .zero   16
vx_rbuf:    .zero 512
vx_wbuf:    .zero 512
vl_buf:     .zero 1408                  | the voice block's two buffers, 704 bytes each (uncached alias only)
        .zero   16
        .global vl_dsp, vl_pol, vl_mixed, vl_meta, vl_buf, vl_stage, vl_sent, vl_packs, vl_zero, mu_vdst
mu_vdst:    .long 0                     | where an extension's gain and mix write
vl_cur:     .long 0                     | this call's buffer
vl_m:       .long 0                     | and its vl_meta record
vl_slotp:   .long 0                     | the slot being written (filtered voices)
vl_slotn:   .long 0                     | and its number
vl_foffl:   .long 0                     | the frames written before this call
vl_sent:    .long 0                     | blocks sent with a track's voices
vl_packs:   .long 0                     | voices packed
vl_meta:    .zero 16
vl_stage:   .zero 128                   | one voice's 16 frames, zero between voices
vl_dsp:     .byte 1                     | 1 (U5: the default): a MULTI track of tracks 1-4 whose MULTIFILTER has an edge
                                        | on has its voices' filter and gain on the DSP; 0: all on the ColdFire
vl_pol:     .byte 0                     | not used (the DSP picks the half)
vl_mixed:   .byte 0                     | 1: with the filter open the extensions are mixed on the DSP (stage 2; it
                                        | costs 0.6 % of a frame a voice more than the ColdFire's mix: off)
vl_act:     .byte 0                     | this call: 0 the ColdFire mixes, 1 mixed voices for the DSP, 2 filtered voices
vl_ph:      .byte 0                     | the primary went to its slot
vl_pend:    .byte 0
vl_zero:    .byte 0                     | empty headers sent in a row (2: both halves hold one)
        .balign 4

vx_s0:                                  | step 0's entry (0x40004862)
        move.l  (VX_DTCN3).l,%d1
        move.l  %d1,%d0
        sub.l   vx_t0,%d0               | W3: the gap from the frame before's step 0
        move.l  %d1,vx_t0
        clr.b   dl_irq6                 | W1: step 5's transfer has not completed in this frame yet (dl_site)
        cmpi.l  #40000,%d0              | W3: how late this frame is (mu_debt, timer 3 counts): the gaps over a
        bcs.s   8f                      | frame's 47,891 summed, never below 0, less 8 a frame (the audio clock and
                                        | the timer are two crystals); a gap that is no frame's clears it
        cmpi.l  #56000,%d0
        bhi.s   8f
        subi.l  #47899,%d0
        add.l   mu_debt,%d0
        bpl.s   9f
8:      moveq   #0,%d0
9:      move.l  %d0,mu_debt
        cmp.l   mu_debtmax,%d0
        bls.s   7f
        move.l  %d0,mu_debtmax
7:
        moveq   #7,%d1                  | displaced
        move.b  %d1,(VX_CINT).l         | displaced
        jmp     (0x4000486a).l

| ---- W1: the stock DELAY's frame routine leaves out the tracks whose DELAY is silent ----
| Stock's routine (0x400031a0, called in the chain's step 5; docs/firmware/COLDFIRE_DELAY.md) reads,
| filters, mixes and writes back a 4-second ring for each of the eight tracks every frame, whatever the
| track's FX2 is and wherever its SEND stands: about 40 us of the frame interrupt. (A new project has
| DELAY on every track's FX2, SEND 0.) A track RESTS when
|   - its ring is silent all round: its last dl_n iterations wrote nothing over 256 of 2^31 to it
|     (dl_end counts them; 11,025 writes go round a ring), and
|   - the iteration just run had SEND's gain 0 at both ends and the direct gain where it was, and
|   - what those follow from has not changed since: the FX2 id, and for DELAY the SEND knob and
|     SETUP's DIR and the two freeze switches (dl_sig; FB, VOL and the filter multiply a silent tap).
| A resting track's iteration is left out by dl_top: its block is scaled by the direct gain exactly as
| stock's sum does with a silent tap, nothing is read from or written to its ring, its position and
| its record stand. When SEND comes up the signature differs and stock's iteration runs again, from
| the same record. The routine's first loop (delay times, read addresses) runs as stock.
| The iterations are a pipeline: each starts the ring read of the next track into the scratch buffer
| 0x800000e8 names, then swaps that pointer. A left-out iteration does both for a next track that
| runs and neither for one that rests (the same test, on the same frame's values).
| dl_skip 0: stock, all eight tracks (dl_end still counts).
        .global dl_top, dl_end, dl_site, dl_s6, dl_skip, dl_n, dl_quiet, dl_ok, dl_sv, dl_skips, dl_irq6, dl_late6
dl_sig:                                 | a0 the track's setup bytes, a1 its knobs, a2 its source byte -> d0 d1; clobbers d2
        moveq   #0,%d1
        mvz.b   7(%a0),%d0              | the FX2 id
        moveq   #8,%d2
        cmp.l   %d0,%d2
        beq.s   1f
        swap    %d0
        lsl.l   #8,%d0
        rts
1:      mvs.b   (%a2),%d0
        moveq   #7,%d2
        cmp.l   %d0,%d2
        bne.s   2f
        move.l  #0x88000000,%d0         | stock treats it as no DELAY
        rts
2:      mvz.b   2(%a0),%d0              | DIR
        ori.l   #0x0800,%d0
        lsl.l   #8,%d0
        mvz.b   4(%a0),%d2
        or.l    %d2,%d0
        lsl.l   #8,%d0
        mvz.b   5(%a0),%d2
        or.l    %d2,%d0
        mvz.w   10(%a1),%d1             | SEND
        rts
dl_rest:                                | d6 a track, d0 d1 its signature -> d0 1 when it rests; clobbers a0 d2
        tst.b   dl_skip
        beq.s   9f
        lea     dl_ok,%a0
        tst.b   (%a0,%d6.l)
        beq.s   9f
        move.l  %d6,%d2
        lsl.l   #3,%d2
        lea     dl_sv,%a0
        adda.l  %d2,%a0
        cmp.l   (%a0),%d0
        bne.s   9f
        cmp.l   4(%a0),%d1
        bne.s   9f
        moveq   #1,%d0
        rts
9:      moveq   #0,%d0
        rts
dl_top:                                 | the per-track loop's top (0x4000342e); every register is dead here
        movea.l 76(%sp),%a0
        movea.l 72(%sp),%a1
        movea.l 108(%sp),%a2
        bsr.s   dl_sig
        move.l  112(%sp),%d6
        bsr.s   dl_rest
        tst.l   %d0
        bne.s   .dl_out
        movea.l 72(%sp),%a0             | displaced
        mvz.w   2(%a0),%d0              | displaced
        jmp     (0x40003436).l
.dl_out:
        addq.l  #1,dl_skips
        movea.l 80(%sp),%a0
        move.l  4(%a0),%d3              | the direct gain it rests at
        movea.l 96(%sp),%a1             | the track's block
        moveq   #16,%d2
1:      move.l  (%a1),%d0
        .word   0xa003,0x0810           | mac.l %d3,%d0,%acc2 (stock's own forms: the same rounding)
        move.l  4(%a1),%d0
        .word   0xa083,0x0810           | mac.l %d3,%d0,%acc3
        .word   0xa5c1                  | movclr.l %acc2,%d1
        move.l  %d1,(%a1)+
        .word   0xa7c1                  | movclr.l %acc3,%d1
        move.l  %d1,(%a1)+
        subq.l  #1,%d2
        bne.s   1b
        moveq   #7,%d0
        cmp.l   %d6,%d0
        beq.w   .dl_adv                 | the last track starts no read
        movea.l 76(%sp),%a0             | the next track: does its iteration run?
        addq.l  #8,%a0
        movea.l 72(%sp),%a1
        lea     12(%a1),%a1
        movea.l 108(%sp),%a2
        addq.l  #1,%a2
        bsr.w   dl_sig
        addq.l  #1,%d6
        bsr.w   dl_rest
        tst.l   %d0
        bne.w   .dl_adv                 | it rests too: no read
1:      move.w  (0xfc04507e).l,%d0      | the read before this one is done
        tst.b   %d0
        bge.s   1b
        movea.l 80(%sp),%a0             | this track's record; the next one's read addresses at +116, +120
        move.l  116(%a0),%d0
        moveq   #-16,%d1
        and.l   %d0,%d1
        move.l  %d1,(0xfc045040).l
        movea.l (0x800000e8).l,%a1
        moveq   #15,%d1
        and.l   %d1,%d0
        move.l  %a1,%d2
        sub.l   %d0,%d2
        move.l  %d2,(0xfc045050).l
        move.l  120(%a0),%d0
        moveq   #-16,%d1
        and.l   %d0,%d1
        move.l  %d1,(0xfc045060).l
        lea     160(%a1),%a1
        moveq   #15,%d1
        and.l   %d1,%d0
        suba.l  %d0,%a1
        move.l  %a1,(0xfc045070).l
        clr.w   %d2
        move.w  %d2,(0xfc04507e).l
        move.w  %d2,(0xfc04505e).l
        move.w  #801,%d3
        move.w  %d3,(0xfc04505e).l
        move.l  (0x800000e8).l,%d0      | the scratch pointer swapped, as the stock iteration does after its read
        move.l  (0x40003626).l,%d1      | by stock's own immediate
        eor.l   %d1,%d0
        move.l  %d0,(0x800000e8).l
.dl_adv:
        movea.l (0x80006180).l,%a0      | the filter's record pointer, a track on
        lea     68(%a0),%a0
        move.l  %a0,(0x80006180).l
        jmp     (0x400037e0).l          | the loop's bookkeeping

dl_end:                                 | after the mix (0x4000377a): the 32 longs for the ring are in the scratch buffer
        move.l  112(%sp),%d6
        movea.l (0x800000e8).l,%a0
        moveq   #0,%d1
        move.l  #256,%d2
        moveq   #32,%d3
1:      move.l  (%a0)+,%d0
        add.l   %d2,%d0
        or.l    %d0,%d1
        subq.l  #1,%d3
        bne.s   1b
        lea     dl_quiet,%a1
        andi.l  #0xfffffe00,%d1
        beq.s   2f
        clr.w   (%a1,%d6.l*2)           | sound into the ring
        bra.s   .dl_no
2:      mvz.w   (%a1,%d6.l*2),%d0
        mvz.w   dl_n,%d3
        cmp.l   %d3,%d0
        bcc.s   3f
        addq.l  #1,%d0
        move.w  %d0,(%a1,%d6.l*2)
        bra.s   .dl_no
3:      movea.l 80(%sp),%a0             | silent all round: does the track rest?
        tst.l   12(%a0)                 | SEND's gain, now
        bne.s   .dl_no
        tst.l   60(%sp)                 | and at the frame's start
        bne.s   .dl_no
        move.l  4(%a0),%d0              | the direct gain, now and at the frame's start
        cmp.l   56(%sp),%d0
        bne.s   .dl_no
        movea.l 76(%sp),%a0
        movea.l 72(%sp),%a1
        movea.l 108(%sp),%a2
        bsr.w   dl_sig
        move.l  %d6,%d2
        lsl.l   #3,%d2
        lea     dl_sv,%a0
        adda.l  %d2,%a0
        move.l  %d0,(%a0)
        move.l  %d1,4(%a0)
        lea     dl_ok,%a0
        moveq   #1,%d0
        move.b  %d0,(%a0,%d6.l)
        bra.s   .dl_e
.dl_no: lea     dl_ok,%a0
        clr.b   (%a0,%d6.l)
.dl_e:  tst.l   112(%sp)                | displaced: the first track has no ring write to wait for
        beq.s   4f
        jmp     (0x40003780).l
4:      jmp     (0x4000378a).l

| Stock starts the chain's last step from the code after the routine, and only when step 5's transfer
| (15 us) is done by then; the transfer's own interrupt (state 6, 0x40004b36) starts it only with
| 0x46104d3a over 2, which nothing sets before the last step. With 40 us in the routine that never
| mattered. A routine back inside 15 us would leave the chain in state 6 for good. So after the
| routine, with interrupts off: 0x46104d3a = 3; transfer not done, or done with its interrupt still to
| come (dl_irq6 0: state 6 has not been entered this frame) -> out, and that interrupt starts the last
| step; done and its interrupt taken while the routine ran -> the last step now, as stock.
dl_site:                                | 0x40004b12: jsr 0x400031a0 / move.w #0x2700,%sr
        jsr     (0x400031a0).l
        move.w  #0x2700,%sr
        tst.b   dl_skip
        bne.s   1f
        jmp     (0x40004b1a).l          | stock's own test
1:      moveq   #3,%d0
        move.l  %d0,(0x46104d3a).l
        move.w  (0xfc04501e).l,%d0
        tst.b   %d0
        bge.s   2f
        tst.b   dl_irq6
        beq.s   2f
        jmp     (0x40004b44).l
2:      addq.l  #1,dl_late6
        jmp     (0x40004bc8).l
dl_s6:                                  | state 6's entry (0x40004b36): step 5's transfer has completed
        moveq   #1,%d0
        move.b  %d0,dl_irq6
        move.l  (0x46104d3a).l,%d0      | displaced
        moveq   #2,%d1                  | displaced
        jmp     (0x40004b3e).l
        .balign 4
dl_skips:   .long 0                     | iterations left out
dl_late6:   .long 0                     | frames whose last step was started by step 5's interrupt
dl_sv:      .fill 16,4,0                | a track's signature when it came to rest
dl_quiet:   .fill 8,2,0                 | a track's silent ring writes in a row, up to dl_n
dl_n:       .word 11264                 | silent writes before a ring counts as silent all round (11,025 go round it)
dl_ok:      .fill 8,1,0                 | 1: the track rests while its signature stands
dl_skip:    .byte 1                     | 1: resting tracks are left out; 0 (over USB): stock, all eight tracks
dl_irq6:    .byte 0
        .balign 4

vx_end:                                 | the chain's last step starts: 512 words to core 0 (0x40004b44; USB owns 0x40004bc0)
        move.l  (VX_DTCN3).l,%d0
        sub.l   vx_t0,%d0
        move.l  %d0,vx_tend
        cmp.l   vx_tendmax,%d0
        bls.s   1f
        move.l  %d0,vx_tendmax
1:      add.l   %d0,vx_tendsum
        addq.l  #1,vx_nend
        clr.b   %d0                     | displaced
        move.b  %d0,(VX_CS).l           | displaced
        jmp     (0x40004b4c).l

vx_s4:                                  | step 4's entry (0x40004a38); d0/d1/a0/a1 are the handler's
        moveq   #0,%d0
        move.b  vx_ph,%d0
        beq.s   .vx_p0
        subq.l  #1,%d0
        beq.w   .vx_p1
        | phase 2: the write is done
        clr.b   %d0
        move.b  %d0,vx_ph
        move.l  (VX_DTCN3).l,%d0
        sub.l   vx_t0,%d0
        sub.l   vx_t4,%d0
        move.l  %d0,vx_tmine
        cmp.l   vx_tminemax,%d0
        bls.s   .vx_stock
        move.l  %d0,vx_tminemax
.vx_stock:
        moveq   #1,%d0                  | displaced
        move.b  %d0,(VX_CS).l           | displaced
        jmp     (0x40004a40).l
.vx_p0:
        move.l  (VX_DTCN3).l,%d0
        sub.l   vx_t0,%d0
        move.l  %d0,vx_t4
        cmp.l   vx_t4max,%d0
        bls.s   1f
        move.l  %d0,vx_t4max
1:      tst.b   vx_on
        beq.w   .vl_send
        tst.b   vx_rd
        beq.w   .vx_wr
        | the read, in step 0's order
        move.b  vx_core,%d0
        move.b  %d0,(VX_CS).l
        move.w  #0x81,%d0
        move.w  %d0,(VX_HICR).l
        moveq   #2,%d0
        move.w  %d0,(0xfc04503e).l
        move.w  vx_off,%d0
        move.w  %d0,(VX_HTX).l
        moveq   #0,%d0
        move.b  vx_len,%d0
        move.l  %d0,(0xfc045028).l      | channel 1's bytes a minor loop (the frame interrupt sets 128 again)
        add.l   %d0,%d0
        subq.l  #1,%d0
        move.w  %d0,(VX_HTX).l
        moveq   #0,%d0
        move.b  vx_cr,%d0
        move.w  %d0,(VX_HCVR).l
        move.l  #(vx_rbuf+VX_UNC),%d0
        move.l  %d0,(0xfc045030).l
        move.w  #0x8204,%d0
        move.w  %d0,(0xfc045034).l
        move.w  %d0,(0xfc04503c).l
        moveq   #1,%d0
        move.b  %d0,(VX_SSRT).l
        move.b  %d0,vx_ph
        jmp     (0x40004bc8).l
| The voice block (T9), every frame the test is off: the buffer built last frame goes to the DSP by
| VOICE LINK's vl_in, which puts it in the half of y:$800 / y:$900 its next frame reads. A buffer no
| MULTI track built is sent as an empty header, two frames in a row (one a half: at power-up both
| halves hold one before vl_mix can read anything else there for long), then nothing is sent at all.
.vl_send:
        move.l  (0x800000e4).l,%d0      | the buffer built last frame
        lea     (vl_buf+VX_UNC).l,%a1
        lea     vl_meta,%a0
        tst.l   %d0
        beq.s   1f
        lea     704(%a1),%a1
        addq.l  #8,%a0
1:      tst.b   1(%a0)
        beq.s   .vl_none
        move.l  (0x46104d00).l,%d1      | built in the frame before this one?
        subq.l  #1,%d1
        andi.l  #7,%d1
        mvz.b   (%a0),%d0
        cmp.l   %d0,%d1
        bne.s   .vl_none
        tst.b   4(%a0)                  | nothing written: as no block
        beq.s   .vl_none
        clr.b   1(%a0)                  | sent
        mvz.b   2(%a0),%d0
        addq.l  #1,%d0                  | mixed voices: 64 bytes the header, 64 a voice up to the highest
        tst.b   5(%a0)
        beq.s   2f
        move.l  %d0,%d1                 | filtered voices: 16 bytes the header, 80 a slot up to the highest,
        lsl.l   #6,%d0                  | in 64-byte loops
        lsl.l   #4,%d1
        add.l   %d1,%d0
        addi.l  #16+63,%d0
        lsr.l   #6,%d0
2:      movea.l %d0,%a0
        clr.b   vl_zero
        addq.l  #1,vl_sent
        bra.s   .vl_go
.vl_none:
        clr.b   1(%a0)
        moveq   #0,%d0
        move.b  vl_zero,%d0
        cmpi.l  #2,%d0
        bcc.w   .vx_stock               | both halves hold an empty header already
        addq.l  #1,%d0
        move.b  %d0,vl_zero
        clr.l   (%a1)                   | an empty header
        moveq   #1,%d0
        movea.l %d0,%a0                 | one loop
.vl_go:                                 | a0 64-byte loops, a1 the buffer
        move.l  %a1,(0xfc045000).l      | the source
        moveq   #1,%d0
        move.b  %d0,(VX_CS).l           | the core of tracks 1-4
        moveq   #64,%d0
        move.l  %d0,(0xfc045008).l
        move.w  #0x81,%d0
        move.w  %d0,(VX_HICR).l
        move.w  #0x800,%d1              | the address word: vl_in takes it and picks the half itself
        move.w  %d1,(VX_HTX).l
        move.l  %a0,%d0
        lsl.l   #5,%d0
        subq.l  #1,%d0                  | words - 1
        move.w  %d0,(VX_HTX).l
        move.w  #0x92,%d0               | VOICE LINK's vl_in
        move.w  %d0,(VX_HCVR).l
        move.l  %a0,%d0
        addi.l  #0x8000,%d0             | linked to itself, a minor loop a slot
        move.w  %d0,(0xfc045014).l
        move.w  %d0,(0xfc04501c).l
        clr.b   %d1
        move.b  %d1,(VX_SSRT).l
        moveq   #2,%d0
        move.b  %d0,vx_ph
        jmp     (0x40004bc8).l
.vx_p1:
        moveq   #1,%d0
        move.b  %d0,(VX_CINT).l         | channel 1's interrupt, as step 1 clears it
.vx_wr:
        lea     -16(%sp),%sp
        movem.l %d2-%d5,(%sp)
        moveq   #0,%d5
        move.b  vx_len,%d5
        add.l   %d5,%d5                 | words in the block
        tst.b   vx_rd
        beq.w   .vx_fill
        | compare: which earlier block is this?
        lea     (vx_rbuf+VX_UNC).l,%a0
        moveq   #0,%d2
        move.w  (%a0),%d2               | the first word read
        move.l  vx_f,%d3
        move.l  #263,%d0
        mulu.l  %d0,%d3
        addq.l  #1,%d3                  | word 0 of block vx_f
        moveq   #0,%d4                  | lag - 1
.vx_lag:
        sub.l   #263,%d3
        move.l  %d3,%d0
        and.l   #0xffff,%d0
        cmp.l   %d0,%d2
        beq.s   .vx_all
        addq.l  #1,%d4
        cmp.l   #4,%d4
        bne.s   .vx_lag
        bra.s   .vx_isbad
.vx_all:                                | every word of it
        move.l  %d5,%d1
        move.l  %d3,%d0
.vx_cmp:
        moveq   #0,%d2
        move.w  (%a0)+,%d2
        and.l   #0xffff,%d0
        cmp.l   %d0,%d2
        bne.s   .vx_isbad
        add.l   #17,%d0
        subq.l  #1,%d1
        bne.s   .vx_cmp
        lea     vx_ok,%a1
        addq.l  #1,(%a1,%d4.l*4)
        bra.s   .vx_fill
.vx_isbad:
        addq.l  #1,vx_bad
        move.l  vx_f,%d0
        move.l  %d0,vx_badf
        lea     (vx_rbuf+VX_UNC).l,%a0
        lea     vx_badgot,%a1
        move.l  (%a0)+,(%a1)+
        move.l  (%a0)+,(%a1)+
        move.l  (%a0)+,(%a1)+
        move.l  (%a0)+,(%a1)+
.vx_fill:                               | block vx_f: word i = vx_f*263 + 17 i + 1
        lea     (vx_wbuf+VX_UNC).l,%a0
        move.l  vx_f,%d0
        move.l  #263,%d1
        mulu.l  %d1,%d0
        addq.l  #1,%d0
        move.l  %d5,%d1
.vx_fl:
        move.w  %d0,(%a0)+
        add.l   #17,%d0
        subq.l  #1,%d1
        bne.s   .vx_fl
        addq.l  #1,vx_f
        movem.l (%sp),%d2-%d5
        lea     16(%sp),%sp
        | the write, in step 4's order
        move.b  vx_core,%d0
        move.b  %d0,(VX_CS).l
        moveq   #0,%d1
        move.b  vx_len,%d1
        move.l  %d1,(0xfc045008).l
        move.l  #(vx_wbuf+VX_UNC),%d0
        move.l  %d0,(0xfc045000).l
        move.w  #0x81,%d0
        move.w  %d0,(VX_HICR).l
        move.w  vx_off,%d0
        move.w  %d0,(VX_HTX).l
        add.l   %d1,%d1
        subq.l  #1,%d1
        move.w  %d1,(VX_HTX).l
        moveq   #0,%d0
        move.b  vx_cw,%d0
        move.w  %d0,(VX_HCVR).l
        move.w  #0x8004,%d0
        move.w  %d0,(0xfc045014).l
        move.w  %d0,(0xfc04501c).l
        clr.b   %d1
        move.b  %d1,(VX_SSRT).l
        moveq   #2,%d0
        move.b  %d0,vx_ph
        jmp     (0x40004bc8).l
        .balign 2

| SRC SETUP normally points a5 at a stock five-entry table.  Repoint that LEA
| to this six-entry clone and widen the inline upper bound from 4 to 5.  This
| avoids running custom code inside the selector's fragile redraw loop.
        .balign 4
mu_src_names:
        .long   0x400b3eac
        .long   0x400b3e98
        .long   0x400b7c67
        .long   0x400b5413
        .long   0x400b7a63
        .long   .mu_machine_name

| Stock audio chromatic mode toggles only octave 0/1.  For POLY the same
| buttons walk 0..POLY_OCTAVE_MAX.  Not further: the chromatic LED routine
| writes two 8-entry stack arrays at 2*octave and 2*octave+1 (0x4004d47e),
| so octave 4 smashed its stack and hung the UI (measured under octemu,
| 22 Sep 2026, images <= 92 walked 0..10); and above octave 2 the keys pass
| the +24-semitone fetch cap and only repeat the top octave.  Other machine
| types retain the exact stock XOR toggle.
        .equ    POLY_OCTAVE_MAX, 2
mu_octave_button:
        move.l  %d0,-(%sp)
        mvz.b   (0x100b14cc).l,%d0
        bsr.w   mu_is_track
        tst.l   %d0
        beq.s   .pob_stock
        move.l  (0x460d16fc).l,%d0
        cmpi.l  #52,%d2                  | down button
        bne.s   .pob_up
        subq.l  #1,%d0
        bpl.s   .pob_store
        moveq   #POLY_OCTAVE_MAX,%d0
        bra.s   .pob_store
.pob_up:
        addq.l  #1,%d0
        cmpi.l  #POLY_OCTAVE_MAX,%d0
        bls.s   .pob_store
        moveq   #0,%d0
.pob_store:
        move.l  %d0,(0x460d16fc).l
        move.l  (%sp)+,%d0
        jmp     (CONTINUE_OCTAVE_BUTTON).l
.pob_stock:
        move.l  (%sp)+,%d0
        moveq   #1,%d2
        eor.l   %d2,(0x460d16fc).l
        jmp     (CONTINUE_OCTAVE_BUTTON).l

| The stock sample chooser uses the machine-selector value itself as its
| STATIC/FLEX discriminator.  Raw POLY (5) therefore falls through to the
| invalid-machine path and draws "Error".  Keep type 5 in the Part, but use
| FLEX (1) in this transient selector only while the sample pane is active.
| mu_ui_machine remembers which machine value LEFT must restore.
mu_sample_ui_init:
        .word   0x7190                    | displaced mvz.b (a0),d0
        clr.l   mu_ui_machine
        cmpi.l  #POLY_TYPE,%d0
        bne.s   .psui_pane
        move.l  %d0,mu_ui_machine
        moveq   #1,%d0
        move.l  %d0,(SAMPLE_UI_MACHINE).l
.psui_pane:
        moveq   #1,%d2
        cmp.l   %d0,%d2
        scs     %d0
        mvs.b   %d0,%d0
        addq.l  #1,%d0
        move.l  %d0,(SAMPLE_UI_PANE).l
        jmp     (CONTINUE_SAMPLE_UI_INIT).l

mu_sample_ui_left:
        move.l  %d0,-(%sp)
        move.l  mu_ui_machine(%pc),%d0
        beq.s   .psul_clear
        move.l  %d0,(SAMPLE_UI_MACHINE).l
        clr.l   mu_ui_machine
.psul_clear:
        move.l  (%sp)+,%d0
        clr.l   (SAMPLE_UI_PANE).l
        jmp     (CONTINUE_SAMPLE_UI_LEFT).l

mu_sample_ui_right:
        move.l  (SAMPLE_UI_MACHINE).l,%d0
        moveq   #1,%d3
        clr.l   mu_ui_machine
        cmpi.l  #POLY_TYPE,%d0
        bne.s   .psur_done
        move.l  %d0,mu_ui_machine
        move.l  %d3,%d0
        move.l  %d0,(SAMPLE_UI_MACHINE).l
.psur_done:
        jmp     (CONTINUE_SAMPLE_UI_RIGHT).l

| SRC SETUP (double-click SRC, FUNC+SRC) is a second copy of the machine/slot
| chooser, with its own state: the machine list object at 0x460d5c28 whose
| cursor is SRC_CURSOR, the pane flag at 0x460d1a48, and the STATIC/FLEX slot
| lists at 0x460d5c3c/0x460d5c50.  Every read of the cursor that picks the
| STATIC or FLEX behaviour tests 0 and 1 only, so on raw POLY (5) RIGHT did
| nothing, the redraw closed the slot pane (cursor > 2), the Part's slot byte
| was indexed at track*5+5 (the next track's STATIC slot), and the slot lookup
| 0x40031d18 returned NULL.  These reads see FLEX instead.  The cursor itself
| stays 5, so the two commit sites (0x4005a616 machine pane YES, 0x4005a850
| slot pane YES) still write POLY into the Part.  Each stub replaces one
| six-byte `move.l SRC_CURSOR,Dn` and ends with `tst.l Dn`, so the flags the
| stock code branches on are those of the value it now holds.
        .macro  SRC_CURSOR_AS_FLEX reg, cont
        move.l  (SRC_CURSOR).l,\reg
        cmpi.l  #POLY_TYPE,\reg
        bne.s   1f
        moveq   #1,\reg
1:      tst.l   \reg
        jmp     (\cont).l
        .endm

mu_src_cursor_scroll:                     | 0x4003a4b4: which slot list turns
        SRC_CURSOR_AS_FLEX %d2, 0x4003a4ba
mu_src_cursor_draw:                       | 0x4003c8c4: pane kept, list drawn
        SRC_CURSOR_AS_FLEX %d6, 0x4003c8ca
mu_src_cursor_record:                     | 0x4003d016: machine/slot load record
        SRC_CURSOR_AS_FLEX %d1, 0x4003d01c
mu_src_cursor_updown_old:                 | 0x4003d07c: slot list UP/DOWN moves
        SRC_CURSOR_AS_FLEX %d3, 0x4003d082
mu_src_cursor_updown_new:                 | 0x4003d0fa: Part slot byte index
        SRC_CURSOR_AS_FLEX %d1, 0x4003d100
mu_src_cursor_right:                      | 0x4003d1da: RIGHT opens the slot pane
        SRC_CURSOR_AS_FLEX %d1, 0x4003d1e0
mu_src_cursor_commit_list:                | 0x4005a67c: list shown after YES
        SRC_CURSOR_AS_FLEX %d0, 0x4005a682
mu_src_cursor_slot_yes:                   | 0x4005a766: slot pane YES
        SRC_CURSOR_AS_FLEX %d4, 0x4005a76c

| 0x4005a806 pushes the cursor as the machine argument of the slot lookup
| 0x40031d18, which answers only 0 (STATIC) and 1/4 (FLEX pool).
mu_src_cursor_slot_lookup:
        subq.l  #4,%sp
        move.l  %d0,-(%sp)
        move.l  (SRC_CURSOR).l,%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   1f
        moveq   #1,%d0
1:      move.l  %d0,4(%sp)
        move.l  (%sp)+,%d0
        jmp     (0x4005a80c).l

| ---------------------------------------------------------------------------
| Keys.  A POLY track keeps the set of keys the player holds (panel keys and
| MIDI notes, up to HOLD_SLOTS), queues presses that arrive while stock's
| one-command mailbox is busy, and addresses each release to the voices the
| key owns.  Every change runs with interrupts masked, stock's own idiom
| (0x40006844): the frame ISR drains the queue and promotes the armed key,
| and the MIDI task (priority 6) can preempt the UI task (3) mid-update.
        .equ    HOLD_SLOTS, 8
        .equ    CMD_TRIGGER, 29           | stock's chromatic trigger, 0x1d
        .equ    CMD_RELEASE, 0x40
        .equ    QUEUE_KEYS, 8             | keys a track's queue holds
        .equ    NOTE_OUT, 0x4003f3a8      | AUDIO NOTE OUT: (track, note, velocity)
        .equ    NOTE_OUT_BASE, 72         | stock sends a key as MIDI note key + 72
        .equ    NOTE_CONFIG, 0x8000004c   | bit 0 INT (play the track), bit 1 EXT
        .equ    NOTE_OUT_HOLD, 0x46c7dd26 | stock sends no press note while set
        .equ    STOCK_HELD, 0x460d171d    | stock's held panel key per track, key + 1

| Detour at 0x4004fb94, the panel chromatic key handler (track, key, edge).
| Stock owns one held key per track and one pending command, so a second
| press released the first and two presses in one frame collapsed into one.
| POLY presses and releases each key on its own.  STATIC and FLEX replay the
| exact displaced prologue.
mu_chromatic_key:
        lea     -16(%sp),%sp
        movem.l %d2-%d4/%a2,(%sp)
        move.l  24(%sp),%d1              | chromatic key 0..135
        cmpi.l  #PANEL_KEYS-1,%d1
        bhi.w   .pck_stock
        move.l  20(%sp),%d0              | track
        bsr.w   mu_is_track
        tst.l   %d0
        beq.w   .pck_stock

        move.l  28(%sp),%d0              | edge: 1 press, 0 release
        beq.s   .pck_release
        cmpi.l  #1,%d0
        bne.w   .pck_stock
        pea     1.w                      | MULTI: the multisample map, here in the UI task
        move.l  24(%sp),-(%sp)           | track
        jsr     mu_prep
        addq.l  #8,%sp
        moveq   #127,%d2
        mvs.b   (NOTE_CONFIG).l,%d0
        btst    #0,%d0
        beq.s   .pck_note_out            | INT off: stock plays nothing, sends only
        move.l  20(%sp),%d0
        move.l  24(%sp),%d1
        bsr.w   mu_press_key
        tst.l   (NOTE_OUT_HOLD).l
        bne.s   .pck_done
        bra.s   .pck_note_out
.pck_release:
        move.l  20(%sp),%d0
        move.l  24(%sp),%d1
        bsr.w   mu_release_key
        moveq   #0,%d2
.pck_note_out:
        move.l  %d2,-(%sp)               | velocity
        move.l  28(%sp),%d0              | key
        addi.l  #NOTE_OUT_BASE,%d0
        move.l  %d0,-(%sp)
        move.l  28(%sp),-(%sp)           | track
        jsr     (NOTE_OUT).l
        lea     12(%sp),%sp
.pck_done:
        moveq   #0,%d0
        movem.l (%sp),%d2-%d4/%a2
        lea     16(%sp),%sp
        rts
.pck_stock:
        movem.l (%sp),%d2-%d4/%a2
        lea     16(%sp),%sp
        lea     -16(%sp),%sp              | replay displaced prologue
        movem.l %d2-%d4/%a2,(%sp)
        jmp     (CONTINUE_CHROMATIC_KEY).l

| Detour at 0x4000e746, MIDI chromatic note-on (notes 72..96), once per
| listening track d2; a3 = the message's note.  Stock writes its trigger and
| PTCH lock straight into the one-command mailbox, so the notes of a chord
| that reach the MIDI task within one frame collapsed into one, and its
| note-off matched only the last note.  POLY presses the note like a panel
| key (owner MIDI_KEY + note) and rejoins stock for the held-note byte, the
| gate bit and the recorder event.
mu_midi_note_on:
        move.l  %d2,%d0
        bsr.w   mu_is_track            | d1/a0 scratch
        tst.l   %d0
        beq.s   .pmon_stock
        lea     -8(%sp),%sp              | MULTI: the multisample map, in the MIDI task
        movem.l %a0-%a1,(%sp)
        clr.l   -(%sp)
        move.l  %d2,-(%sp)
        jsr     mu_prep
        addq.l  #8,%sp
        movem.l (%sp),%a0-%a1
        lea     8(%sp),%sp
        mvz.b   (%a3),%d1
        addi.l  #MIDI_KEY,%d1
        move.l  %d2,%d0
        bsr.w   mu_press_key
        jmp     (MIDI_ON_HELD).l
.pmon_stock:
        moveq   #CMD_TRIGGER,%d1          | displaced
        move.l  %d1,(%a5,%d2.l*4)
        mvs.b   (%a3),%d0
        jmp     (CONTINUE_MIDI_ON).l

| Detour at 0x4000dfd4, MIDI chromatic note-off, once per listening track d2;
| a0 = the track's held-note byte (0x400d64c2 + t), a3 = the note, d3 =
| 1 << track.  Stock releases the track only when the note is its one held
| note.  POLY stops the voices this note owns; the gate bit clears (and
| stock's release posts) only when the track holds no key.
mu_midi_note_off:
        move.l  %a0,-(%sp)
        move.l  %d2,%d0
        bsr.w   mu_is_track            | d1/a0 scratch
        movea.l (%sp)+,%a0
        tst.l   %d0
        beq.s   .pmof_stock
        mvz.b   (%a3),%d1
        cmp.b   (%a0),%d1
        bne.s   .pmof_release
        moveq   #-1,%d0
        move.b  %d0,(%a0)                | stock's held-note byte, as stock
.pmof_release:
        addi.l  #MIDI_KEY,%d1
        move.l  %d2,%d0
        move.l  %a0,-(%sp)
        bsr.w   mu_release_key
        movea.l (%sp)+,%a0
        tst.l   %d0
        beq.s   .pmof_next
        move.l  %d3,%d0
        not.l   %d0
        move.b  (MIDI_GATES).l,%d1
        and.l   %d1,%d0
        move.b  %d0,(MIDI_GATES).l
.pmof_next:
        jmp     (MIDI_OFF_NEXT).l
.pmof_stock:
        mvs.b   (%a0),%d1                | displaced compare
        mvs.b   (%a3),%d0
        cmp.l   %d1,%d0
        bne.s   .pmof_next
        jmp     (MIDI_OFF_MATCH).l

| Detour at 0x400437b6: stock's "drop the live-held key" of a chromatic track
| (0x40043728, called by the UI on track and mode changes) looks only at its
| one held-key byte, which POLY never sets, so keys held across a track
| change left their voices ringing.  Release every PANEL key held on a POLY
| track instead; MIDI notes stay held, as stock leaves them.  d3 = track;
| d2/a2/a3 are the function's own and restored by its exit.
mu_release_held:
        move.l  %d3,%d0
        bsr.w   mu_is_track
        tst.l   %d0
        beq.s   .prh_stock
        moveq   #0,%d2
.prh_slot:
        move.l  %d3,%d0
        lsl.l   #3,%d0
        lea     mu_held(%pc),%a2
        adda.l  %d0,%a2
        mvz.b   (%a2,%d2.l),%d1
        cmpi.l  #PANEL_KEYS,%d1
        bcc.s   .prh_next                | empty, or a MIDI note
        move.l  %d1,%a3
        move.l  %d3,%d0
        bsr.w   mu_release_key
        clr.l   -(%sp)                   | note off, as stock's release does
        move.l  %a3,%d0
        addi.l  #NOTE_OUT_BASE,%d0
        move.l  %d0,-(%sp)
        move.l  %d3,-(%sp)
        jsr     (NOTE_OUT).l
        lea     12(%sp),%sp
.prh_next:
        addq.l  #1,%d2
        cmpi.l  #HOLD_SLOTS,%d2
        bcs.s   .prh_slot
        jmp     (0x400438d2).l           | the function's exit
.prh_stock:
        lea     (STOCK_HELD).l,%a0       | displaced
        jmp     (0x400437bc).l

| d0 = track, d1 = owner key.  Adds the key to the held set and presses it:
| straight into stock's mailbox when that is empty, else queued behind it (up
| to three, one per frame after it).  Clobbers d0/d1.
mu_press_key:
        lea     -24(%sp),%sp
        movem.l %d2-%d5/%a0-%a1,(%sp)
| S3: is the track's sample a single cycle (mf_is_sc), asked here in the task that plays the key and
| kept in mu_sc for mu_call, which holds LOOP on from it. mu_config_tstr sets LOOP when stock walks
| the track's settings, and on a unit the first note after power-up came before that: the cycle
| played once and stopped, a tick (Zach's unit, 27 Nov 2026: the first voice's record with loop 0,
| ended at frame 352 of 337; the second note's with loop 1).
        move.l  %d1,-(%sp)
        move.l  %d0,-(%sp)
        jsr     mf_is_sc
        move.l  %d0,%d2
        move.l  (%sp)+,%d0
        move.l  (%sp)+,%d1
        cmpi.l  #7,%d0
        bhi.s   1f
        lea     mu_sc(%pc),%a0
        move.b  %d2,(%a0,%d0.l)
1:
        move.w  %sr,%d5
        move.w  #0x2700,%sr
        move.l  %d0,%d4
        move.l  %d1,%d3
        bsr.w   .hold_add
        lea     mu_relpend(%pc),%a0      | a key again: no release owed (222)
        clr.b   (%a0,%d4.l)
        lea     (PENDING_COMMANDS).l,%a0
| A release alone still in the mailbox (the last key let go this very moment) and a key pressed now:
| legato, the release is withdrawn and the key armed. Taken first, it ended the new key before it
| sounded: CHORDS' last-pressed keys let one chord go and press the next together (OctaZach 218).
        moveq   #CMD_RELEASE,%d0
        cmp.l   (%a0,%d4.l*4),%d0
        bne.s   1f
        clr.l   (%a0,%d4.l*4)
1:      tst.l   (%a0,%d4.l*4)
        bne.s   .ppk_queue
| W4: paced (mu_pace 1), every key goes through the queue: mu_pace_in arms it at the next frame's consumer,
| which takes it in that same frame (no later than a key armed here was taken), and only if THAT frame
| was entered on time. W3 armed a key here when the frame before was on time: on Zach's unit MIDI's keys
| come a frame or more apart, so they never queued, a note started in the late frame after another's,
| and entries reached 81-86 us late with eight voices and chords (the stall then at about 100).
        tst.b   mu_pace
        beq.s   .ppk_arm
.ppk_queue:
        lea     mu_chord_count(%pc),%a0
        mvz.b   (%a0,%d4.l),%d2
        cmpi.l  #QUEUE_KEYS,%d2
        bcc.s   .ppk_done                | queue full: the press is dropped
        move.l  %d4,%d0
        lsl.l   #3,%d0
                                         | W4: track * 8 (the queue holds eight keys)
        add.l   %d2,%d0
        lea     mu_chord_notes(%pc),%a1
        move.b  %d3,(%a1,%d0.l)
        addq.l  #1,%d2
        move.b  %d2,(%a0,%d4.l)
        bra.s   .ppk_done
.ppk_arm:
        bsr.w   .arm_key
.ppk_done:
        move.w  %d5,%sr
        movem.l (%sp),%d2-%d5/%a0-%a1
        lea     24(%sp),%sp
        rts

| d0 = track, d1 = owner key.  Releases the key: a press still queued never
| plays, a press armed but not yet taken is withdrawn, every voice the key
| owns stops, and the key leaves the held set.  When that was the track's
| last held key, posts stock's release (bit 6): it ends the live-played state
| that keeps the sequencer off the track (0x4000b52a) and releases the AMP
| envelope -- without it a POLY track never played the sequencer again after
| a chromatic note (octemu, 22 Sep 2026).  Returns d0 = 1 in that case.
mu_release_key:
        lea     -32(%sp),%sp
        movem.l %d2-%d6/%a0-%a2,(%sp)
        move.w  %sr,%d5
        move.w  #0x2700,%sr
        move.l  %d0,%d4
        move.l  %d1,%d3

        lea     mu_chord_count(%pc),%a2
        mvz.b   (%a2,%d4.l),%d2
        move.l  %d4,%d0
        lsl.l   #3,%d0
                                         | W4: track * 8 (the queue holds eight keys)
        lea     mu_chord_notes(%pc),%a1
        adda.l  %d0,%a1                  | this track's queue
        moveq   #0,%d0                   | read
        moveq   #0,%d1                   | write
.prk_queue:
        cmp.l   %d2,%d0
        bcc.s   .prk_queued
        move.b  (%a1,%d0.l),%d6
        cmp.b   %d6,%d3
        beq.s   .prk_queue_next          | dropped
        move.b  %d6,(%a1,%d1.l)
        addq.l  #1,%d1
.prk_queue_next:
        addq.l  #1,%d0
        bra.s   .prk_queue
.prk_queued:
        move.b  %d1,(%a2,%d4.l)

| Armed and still in the mailbox: withdraw it, as stock's note-off does by
| overwriting the command (0x4000dfde).  The next queued press then takes
| the mailbox here, since no consumer will run to re-arm it.
        lea     mu_armed_key(%pc),%a0
        cmp.b   (%a0,%d4.l),%d3
        bne.s   .prk_voices
        lea     (PENDING_COMMANDS).l,%a1
        moveq   #CMD_TRIGGER,%d0
        cmp.l   (%a1,%d4.l*4),%d0
        bne.s   .prk_voices              | mixed with a release: it plays
        clr.l   (%a1,%d4.l*4)
        moveq   #-1,%d1
        move.b  %d1,(%a0,%d4.l)
        lea     mu_armed_shift(%pc),%a0
        clr.b   (%a0,%d4.l)
        move.l  %d4,%d0
        lsl.l   #5,%d0
        lea     (LIVE_LOCKS).l,%a0
        move.b  %d1,(%a0,%d0.l)          | no PTCH lock, as the consumer leaves it
        move.b  %d1,31(%a0,%d0.l)        | nor a slot lock
        move.b  %d1,1(%a0,%d0.l)         | Y0: nor a layer
        tst.b   (%a2,%d4.l)
        beq.s   .prk_voices
        move.l  %d3,%d6
        bsr.w   .queue_pop
        bsr.w   .arm_key
        move.l  %d6,%d3

.prk_voices:
        move.l  %d4,%d0
        move.l  %d3,%d1
        bsr.w   mu_release_note
        bsr.w   .hold_find
        tst.l   %d0
        bmi.s   .prk_busy                | was not held
        moveq   #-1,%d1
        move.b  %d1,(%a0,%d0.l)
        moveq   #0,%d0
.prk_any:
        cmp.b   (%a0,%d0.l),%d1
        bne.s   .prk_busy
        addq.l  #1,%d0
        cmpi.l  #HOLD_SLOTS,%d0
        bcs.s   .prk_any
| MULTI ADSR (222): the release waits until every voice of the track has ended (mu_call posts it),
| so the AMP release of the last notes is heard.
        lea     mu_relpend(%pc),%a0
        moveq   #1,%d0
        move.b  %d0,(%a0,%d4.l)
        bra.s   .prk_out
.prk_busy:
        moveq   #0,%d0
.prk_out:
        move.w  %d5,%sr
        movem.l (%sp),%d2-%d6/%a0-%a2
        lea     32(%sp),%sp
        rts

| Track d4, owner d3: adds the key to the track's held set (a full set still
| plays the key, it is only not shown).  Clobbers d0/d1/a0.
.hold_add:
        bsr.s   .hold_find
        tst.l   %d0
        bpl.s   .ha_done                 | already held
        moveq   #-1,%d1
        moveq   #0,%d0
.ha_free:
        cmp.b   (%a0,%d0.l),%d1
        beq.s   .ha_store
        addq.l  #1,%d0
        cmpi.l  #HOLD_SLOTS,%d0
        bcs.s   .ha_free
        rts
.ha_store:
        move.b  %d3,(%a0,%d0.l)
.ha_done:
        rts

| a0 = track d4's held set; d0 = the slot holding owner d3, or -1.
.hold_find:
        move.l  %d4,%d0
        lsl.l   #3,%d0
        lea     mu_held(%pc),%a0
        adda.l  %d0,%a0
        moveq   #0,%d0
.hf_loop:
        cmp.b   (%a0,%d0.l),%d3
        beq.s   .hf_done
        addq.l  #1,%d0
        cmpi.l  #HOLD_SLOTS,%d0
        bcs.s   .hf_loop
        moveq   #-1,%d0
.hf_done:
        rts

| Track d4 (queue non-empty): pops the oldest queued owner into d3.
| Clobbers d0-d2/a0-a1.
.queue_pop:
        lea     mu_chord_count(%pc),%a0
        mvz.b   (%a0,%d4.l),%d2
        move.l  %d4,%d0
        lsl.l   #3,%d0
                                         | W4: track * 8 (the queue holds eight keys)
        lea     mu_chord_notes(%pc),%a1
        adda.l  %d0,%a1
        mvz.b   (%a1),%d3
        moveq   #QUEUE_KEYS-2,%d0
1:      move.b  1(%a1),%d1
        move.b  %d1,(%a1)+
        subq.l  #1,%d0
        bpl.s   1b
        subq.l  #1,%d2
        move.b  %d2,(%a0,%d4.l)
        rts

| Track d4, owner d3: arms the key and its octave shift first, then the PTCH
| lock, then stock's trigger command.  The consumer promotes the armed pair
| when it takes the command, so the command is the last write (a frame
| between them would otherwise take a command whose owner is not written
| yet).  Clobbers d0-d2/a0.
.arm_key:
        move.l  %d3,-(%sp)
        move.l  %d3,%d1
        bsr.w   .pck_encode              | d3 = pitch byte, d2 = octave shift
| 245: a single cycle (mf.c mf_sc) answers its own octave shift and PTCH byte over the whole keyboard.
| MULTI: a track whose sample is named with a note plays the multisample: mu_ms
| (mu.c) answers the nearest note's slot, its PTCH byte and, past 12 semitones from the file, an octave shift (V1).
| ZP: one call, mf.c mf_ak: a MIDI key's answer worked out at its press, or else mf_sc then mu_ms here.
        lea     -16(%sp),%sp
        movem.l %d1-%d3/%a1,(%sp)
        move.l  %d1,-(%sp)               | owner
        move.l  %d4,-(%sp)               | track
        jsr     mf_ak
        addq.l  #8,%sp
        movem.l (%sp),%d1-%d3/%a1
        lea     16(%sp),%sp
        btst    #17,%d0
        beq.s   7f
        move.l  %d0,%d3
        andi.l  #0xff,%d3                | the PTCH byte
        move.l  %d0,%d2
        lsr.l   #8,%d2
        extb.l  %d2                      | the octave shift
        moveq   #-1,%d0                  | no slot lock
        bra.s   .ak_slot
7:
        btst    #16,%d0
        beq.s   .ak_plain
        move.l  %d0,%d3
        andi.l  #0xff,%d3
        move.l  %d0,%d2                  | V1: the note's octave shift (mu_ms's top byte, signed): a note more
        asr.l   #8,%d2                   | than 12 semitones from its file plays, the whole keyboard over
        asr.l   #8,%d2
        asr.l   #8,%d2
        lsr.l   #8,%d0
        bra.s   .ak_slot
.ak_plain:
        moveq   #-1,%d0
.ak_slot:
        move.b  %d0,mu_armslot
        lea     mu_armed_key(%pc),%a0
        move.b  %d1,(%a0,%d4.l)
        lea     mu_armed_shift(%pc),%a0
        move.b  %d2,(%a0,%d4.l)
| 243: the note's PTCH lock carries the track's PTCH knob too (Part, PLAYBACK page 1, FLEX's block):
| before, a note played its own pitch whatever PTCH read, and the knob only bent notes already
| sounding (233) -- the value and the pitch disagreed (Zach, 21 Nov 2026).
        movea.l (BANK_PTR).l,%a0
        moveq   #0,%d1
        move.b  (PART_INDEX).l,%d1
        move.l  #PART_STRIDE,%d2
        mulu.l  %d2,%d1
        adda.l  %d1,%a0
        move.l  %d4,%d1
        moveq   #30,%d2
        mulu.l  %d2,%d1
        adda.l  %d1,%a0
        adda.l  #0x8edb0,%a0              | PTCH: +0x8edaa + 30 t + 6 (FLEX)
        moveq   #0,%d1
        move.b  (%a0),%d1
        subi.l  #64,%d1
        add.l   %d1,%d3
        bpl.s   1f
        moveq   #0,%d3
1:      moveq   #127,%d1
        cmp.l   %d1,%d3
        ble.s   2f
        move.l  %d1,%d3
2:      move.l  %d4,%d0
        lsl.l   #5,%d0
        lea     (LIVE_LOCKS).l,%a0
        move.b  %d3,(%a0,%d0.l)
        move.b  mu_armslot,%d1
        cmpi.b  #-1,%d1
        beq.s   .ak_noslot
        move.b  %d1,31(%a0,%d0.l)        | the multisample's slot lock
.ak_noslot:
        move.l  %d0,-(%sp)                | ZB: before MIDI ROUTING's locks (mflt.c mu_ak_t[2])
        move.l  (0xfc07c00c).l,%d0
        move.l  %d0,mu_ak_t+8
        move.l  (%sp)+,%d0
        lea     -8(%sp),%sp               | MIDI ROUTING's audio-step locks for the note (OctaZach 214): ZS, mf.c
        movem.l %d4/%a1,(%sp)             | mf_rl: the step found at a MIDI key's press, or else rt_locks' walk
        move.l  %d4,-(%sp)                | here (nothing without MIDI ROUTING in the build)
        jsr     mf_rl
        addq.l  #4,%sp
        movem.l (%sp),%d4/%a1
        lea     8(%sp),%sp
.ak_nolocks:
        move.l  %d0,-(%sp)                | ZB: after them, before mw_strt (mu_ak_t[3])
        move.l  (0xfc07c00c).l,%d0
        move.l  %d0,mu_ak_t+12
        move.l  (%sp)+,%d0
| Y0: MULTIWAV, the note's layer: a STRT lock, 2 x the slice (mf.c mw_strt; 0xff on a track not layered).
| After MIDI ROUTING's step locks, so the layer is what the voice plays.
        move.l  %a1,-(%sp)
        mvs.b   mu_armslot,%d1
        move.l  %d1,-(%sp)               | the note's file (-1: the track's own)
        move.l  8(%sp),-(%sp)            | the owner, as .arm_key kept it
        move.l  %d4,-(%sp)               | track
        jsr     mw_strt
        lea     12(%sp),%sp
        movea.l (%sp)+,%a1
        cmpi.l  #0xff,%d0
        beq.s   1f
        move.l  %d4,%d1
        lsl.l   #5,%d1
        lea     (LIVE_LOCKS).l,%a0
        move.b  %d0,1(%a0,%d1.l)         | STRT
1:
        lea     (PENDING_COMMANDS).l,%a0
        moveq   #CMD_TRIGGER,%d0
        move.l  %d0,(%a0,%d4.l*4)
        move.l  (%sp)+,%d3
        rts

| Owner d1 -> d3 = stock's PTCH lock byte, d2 = octave shift; d0 clobbered.
| A panel key k plays pitch k mod 12 of octave k/12 - 1 (the shift reaches
| the increment in mu_increment_shift); a MIDI note n takes stock's own
| MIDI lock, 5n - 100, and no shift.
.pck_encode:
        cmpi.l  #PANEL_KEYS,%d1
        bcs.s   .pcke_panel
        move.l  %d1,%d3
        subi.l  #MIDI_KEY,%d3
        move.l  %d3,%d0
        lsl.l   #2,%d3
        add.l   %d0,%d3
        subi.l  #100,%d3
        moveq   #0,%d2
        rts
.pcke_panel:
        move.l  %d1,%d0
        moveq   #-1,%d2
.pcke_octave:
        cmpi.l  #12,%d0
        bcs.s   .pcke_pitch
        subi.l  #12,%d0
        addq.l  #1,%d2
        bra.s   .pcke_octave
.pcke_pitch:
        addi.l  #12,%d0
        move.l  %d0,%d3
        lsl.l   #2,%d3
        add.l   %d0,%d3
        addq.l  #4,%d3
        rts

| Detour at 0x400449f0 in the keyboard draw (0x40044920).  Its audio branch
| boxes each track's held key from the eight bytes at STOCK_HELD (key + 1,
| 0 = none), which POLY never sets: a POLY chord drew no box at all (octemu,
| 25 Sep 2026).  The loop walks mu_kbd instead, HOLD_SLOTS entries per
| track: stock's byte for any other machine, every held key for POLY (a MIDI
| note n as key n - 72, the key stock's own note-out gives it).
mu_kbd_fill:
        lea     -24(%sp),%sp
        movem.l %d0-%d3/%a0-%a1,(%sp)
        lea     mu_kbd(%pc),%a1
        moveq   #0,%d2
.pkf_track:
        move.l  %d2,%d0
        bsr.w   mu_is_track            | d1/a0 scratch
        tst.l   %d0
        bne.s   .pkf_poly
        lea     (STOCK_HELD).l,%a0
        move.b  (%a0,%d2.l),(%a1)+
        moveq   #HOLD_SLOTS-2,%d0
.pkf_zero:
        clr.b   (%a1)+
        subq.l  #1,%d0
        bpl.s   .pkf_zero
        bra.s   .pkf_next
.pkf_poly:
        move.l  %d2,%d0
        lsl.l   #3,%d0
        lea     mu_held(%pc),%a0
        adda.l  %d0,%a0
        moveq   #HOLD_SLOTS-1,%d3
.pkf_key:
        mvz.b   (%a0)+,%d0
        cmpi.l  #PANEL_KEYS,%d0
        bcs.s   .pkf_value
        cmpi.l  #0xff,%d0
        beq.s   .pkf_none
        subi.l  #MIDI_KEY+NOTE_OUT_BASE,%d0
.pkf_value:
        addq.l  #1,%d0
        bra.s   .pkf_store
.pkf_none:
        moveq   #0,%d0
.pkf_store:
        move.b  %d0,(%a1)+
        subq.l  #1,%d3
        bpl.s   .pkf_key
.pkf_next:
        addq.l  #1,%d2
        moveq   #8,%d0
        cmp.l   %d0,%d2
        bcs.s   .pkf_track
        movem.l (%sp),%d0-%d3/%a0-%a1
        lea     24(%sp),%sp
        lea     mu_kbd(%pc),%a2
        jmp     (0x400449f6).l

| Detour at 0x40044b5c: the draw loop's step and end test, over mu_kbd.
mu_kbd_next:
        addq.l  #1,%a2
        cmpa.l  #mu_kbd_end,%a2
        bne.s   1f
        jmp     (0x40044b68).l
1:      jmp     (0x40044abc).l
| d0=track, d1=owner key. Stop every matching primary or extension record.
| This replaces the stock single-held-note release only for POLY; the same
| key may legitimately own more than one stolen slot.
mu_release_note:
        lea     -20(%sp),%sp
        movem.l %d2-%d3/%a0-%a2,(%sp)
        move.l  %d0,%d2
        move.l  %d1,%d3

| MULTI ADSR (222): a voice let go releases (mu_env_release); mu_call ends it when its envelope does.
| The voice gives up its key here, so a new press of that key takes a new voice.
        lea     mu_primary_note(%pc),%a0
        cmp.b   (%a0,%d2.l),%d3
        bne.s   .prn_extra
        st      %d0
        move.b  %d0,(%a0,%d2.l)          | the voice no longer owns the key
        clr.l   -(%sp)
        move.l  %d2,-(%sp)
        jsr     mu_env_release
        addq.l  #8,%sp
.prn_extra:
        move.l  %d2,%d0
        lsl.l   #3,%d0
        sub.l   %d2,%d0                  | first flat extension index
        movea.l %d0,%a2
        moveq   #0,%d0
.prn_loop:
        lea     mu_extra_note(%pc),%a0
        move.l  %a2,%d1
        add.l   %d0,%d1
        cmp.b   (%a0,%d1.l),%d3
        bne.s   .prn_next
        movea.l %d3,%a1
        moveq   #-1,%d3
        move.b  %d3,(%a0,%d1.l)          | the voice no longer owns the key
        move.l  %a1,%d3
        move.l  %d0,-(%sp)
        addq.l  #1,%d0
        move.l  %d0,-(%sp)
        move.l  %d2,-(%sp)
        jsr     mu_env_release
        addq.l  #8,%sp
        move.l  (%sp)+,%d0
.prn_next:
        addq.l  #1,%d0
        cmpi.l  #EXTRA_PER_TRACK,%d0
        bcs.s   .prn_loop
        movem.l (%sp),%d2-%d3/%a0-%a2
        lea     20(%sp),%sp
        rts

| ---- W3: note starts are paced ----
| A note's start costs its frame about 95 us more than an ordinary one (on Zach's unit, eight voices:
| 26-30 % of a frame against the 19 % a frame has to spare), so the frame after is entered about 35 us
| late, and notes in frames one after another (a chord's keys, a strum) each add their overrun: late
| enough and the DSP's frame exchange stops (the freeze). So a note starts only in a frame entered on
| time: mu_pace_in, at the consumer's first look at a track's mailbox (0x4000b540, every track, every
| frame), arms the track's oldest waiting key when the mailbox is empty and mu_debt (vx_s0) is under
| mu_pace_lim; the consumer takes it in the same frame. A key that has waited PACE_MAX frames goes
| whatever the frames do. mu_pace 0: a queued key a frame, armed after the consumer (mu_chord_dequeue),
| as before W3.
        .equ    PACE_MAX, 24               | 8.7 ms
        .global mu_pace_in
mu_pace_in:
        lea     -40(%sp),%sp
        movem.l %d0-%d6/%a0-%a2,(%sp)
        tst.b   mu_pace
        beq.w   9f
        move.l  40+114(%sp),%d4           | the consumer's track
        cmpi.l  #7,%d4
        bhi.w   9f
        lea     mu_chord_count(%pc),%a0
        tst.b   (%a0,%d4.l)
        beq.w   9f
        lea     (PENDING_COMMANDS).l,%a0
        tst.l   (%a0,%d4.l*4)
        bne.w   9f                        | a command is in the mailbox: after it
        lea     mu_wait_n(%pc),%a0
        mvz.b   (%a0,%d4.l),%d0
        cmpi.l  #PACE_MAX,%d0
        bcc.w   6f
| W5: a voice for the note. With the primary sounding the new note moves it to an extension; with all
| seven sounding it overwrote the quietest one, at whatever level that had: a step in the mix. The
| ColdFire's mix carries that step off (mu_dc_apply), but with the voices on the DSP there is nothing
| of them in its buffer: a click a note once eight ring (Zach, W3: "clickier"; his release was long and
| the unit counted a voice cut at every note). So the quietest is put into a fast fade here (12 chunks
| from full) and the key waits until an extension is free.
        tst.b   mu_steal
        beq.w   .pi_voice_ok
        move.l  %d4,%d0
        move.l  #VOICE_SIZE,%d1
        mulu.l  %d1,%d0
        lea     (VOICES).l,%a1
        tst.b   (%a1,%d0.l)
        beq.w   .pi_voice_ok              | the primary is free: no voice moves
        move.l  %d4,%d0
        lsl.l   #3,%d0
        sub.l   %d4,%d0                   | 7 t
        mulu.l  %d1,%d0
        lea     mu_extra_voices,%a1
        adda.l  %d0,%a1
        moveq   #EXTRA_PER_TRACK-1,%d0
1:      tst.b   (%a1)
        beq.s   .pi_voice_ok              | a free extension
        lea     VOICE_SIZE(%a1),%a1
        subq.l  #1,%d0
        bpl.s   1b
        move.l  %d4,%d2
        lsl.l   #3,%d2
        addq.l  #1,%d2                    | the extensions' envelopes: t * 8 + 1 ..
        lea     mu_env_st,%a1
        lea     mu_env_fast,%a2
        move.l  %d2,%d6
        moveq   #EXTRA_PER_TRACK-1,%d0
2:      moveq   #2,%d3
        cmp.b   (%a2,%d6.l),%d3
        beq.s   .pi_wait                  | one is fading for a note already
        addq.l  #1,%d6
        subq.l  #1,%d0
        bpl.s   2b
        lea     mu_env_lvl,%a2            | the quietest: one in its release before any held one
        moveq   #-1,%d5
        move.l  %d2,%d6
        moveq   #EXTRA_PER_TRACK-1,%d0
3:      move.l  (%a2,%d2.l*4),%d1
        moveq   #4,%d3
        cmp.b   (%a1,%d2.l),%d3
        beq.s   4f
        addi.l  #0x40000,%d1
4:      cmp.l   %d5,%d1
        bcc.s   5f
        move.l  %d1,%d5
        move.l  %d2,%d6
5:      addq.l  #1,%d2
        subq.l  #1,%d0
        bpl.s   3b
        moveq   #4,%d0
        move.b  %d0,(%a1,%d6.l)           | into its release
        lea     mu_env_fast,%a2
        moveq   #2,%d0
        move.b  %d0,(%a2,%d6.l)           | the steal's fade (the envelope's step, .Lmu_181)
        addq.l  #1,mu_steals
.pi_wait:
        lea     mu_wait_n(%pc),%a0
        mvz.b   (%a0,%d4.l),%d0
        addq.l  #1,%d0
        move.b  %d0,(%a0,%d4.l)
        addq.l  #1,mu_stealw
        bra.s   9f
.pi_voice_ok:
        move.l  %d4,-(%sp)                | Z4: room in a note's frame for MULTI's chunk (mflt.c mflt_room)
        jsr     mflt_room
        addq.l  #4,%sp
        lea     mu_wait_n(%pc),%a0
        mvz.b   (%a0,%d4.l),%d1
        tst.l   %d0
        bne.s   1f
        addq.l  #1,%d1                    | no room yet: a voice fades, the key waits a frame more
        move.b  %d1,(%a0,%d4.l)
        bra.w   9f
1:      mvz.b   (%a0,%d4.l),%d0
        move.l  mu_debt,%d1
        cmp.l   mu_pace_lim,%d1
        bcs.s   7f
        addq.l  #1,%d0                    | late: it waits a frame more
        move.b  %d0,(%a0,%d4.l)
        addq.l  #1,mu_paced
        bra.s   9f
6:      addq.l  #1,mu_pace_out
7:      move.l  (0xfc07c00c).l,%d0        | Z8: the arm's time (mflt.c mu_ak_t)
        move.l  %d0,mu_ak_t
        lea     mu_wait_n(%pc),%a0
        clr.b   (%a0,%d4.l)
        bsr.w   .queue_pop
        bsr.w   .arm_key
        move.l  (0xfc07c00c).l,%d0
        move.l  %d0,mu_ak_t+4
9:      movem.l (%sp),%d0-%d6/%a0-%a2
        lea     40(%sp),%sp
        lea     (PENDING_COMMANDS).l,%a0  | displaced
        jmp     (0x4000b546).l
        .balign 4
        .global mu_pace, mu_pace_lim, mu_debt, mu_debtmax, mu_paced, mu_pace_out, mu_steal, mu_steals, mu_stealw
mu_debt:     .long 0                    | how late this frame is, timer 3 counts (132 a microsecond)
mu_debtmax:  .long 0
mu_pace_lim: .long 1320                 | 10 us: this late or later, a key waits (0: always, a test)
mu_paced:    .long 0                    | frames a key waited
mu_pace_out: .long 0                    | keys armed after PACE_MAX frames of waiting
mu_steals:   .long 0                    | W5: voices faded for a waiting note
mu_stealw:   .long 0                    | frames a key waited for its voice
mu_wait_n:   .zero 8                    | per track: frames its oldest queued key has waited
mu_pace:     .byte 1
mu_steal:    .byte 1                    | 1: a note waits for the voice it takes to fade (needs mu_pace)
        .balign 4

| Called where the frame consumer has finished copying and clearing the live
| lock block.  Re-arm one queued key for the following frame, then replay
| the displaced clear/LEA sequence.  Spreading a chord over adjacent 16-sample
| frames prevents the stock one-command mailbox from collapsing its presses.
| A press (or the re-arm below) leaves its key and octave shift ARMED; the
| consumer taking that track's command promotes them to the pending pair
| the trigger consumes.  One stage was not enough: this hook runs between
| the consumer copying a command and the trigger it causes (measured order:
| here -> initializer -> recompute -> render), so re-arming the next queued
| key overwrote the key of the note about to start -- it played the right
| pitch under the wrong key and octave, and the chord's last voice owned no
| key and never released (octemu, 22 Sep 2026).  d4 = track (stock's).
mu_chord_dequeue:
        lea     -24(%sp),%sp
        movem.l %d0-%d3/%a0-%a1,(%sp)
        move.l  (%a0,%d4.l*4),%d3         | the command being consumed
        clr.l   (%a0,%d4.l*4)             | displaced pending-command clear
        move.l  %d4,%d0
        bsr.w   mu_is_track
        tst.l   %d0
        beq.w   .pcd_done
        tst.l   %d3
        beq.s   .pcd_promoted
        lea     mu_armed_key(%pc),%a0
        move.b  (%a0,%d4.l),%d0
        moveq   #-1,%d1
        move.b  %d1,(%a0,%d4.l)
        lea     mu_pending_key(%pc),%a0
        move.b  %d0,(%a0,%d4.l)
        lea     mu_armed_shift(%pc),%a0
        move.b  (%a0,%d4.l),%d0
        clr.b   (%a0,%d4.l)
        lea     mu_pending_shift(%pc),%a0
        move.b  %d0,(%a0,%d4.l)
.pcd_promoted:
        tst.b   mu_pace                   | W3: paced, the next queued key is armed at the next frame's
        bne.s   .pcd_done                 | consumer, when that frame is on time (mu_pace_in)
        lea     mu_chord_count(%pc),%a0
        tst.b   (%a0,%d4.l)
        beq.s   .pcd_done
        bsr.w   .queue_pop                | d3 = the oldest queued key
        bsr.w   .arm_key
.pcd_done:
        movem.l (%sp),%d0-%d3/%a0-%a1
        lea     24(%sp),%sp
        lea     0x46c802a6.l,%a0          | displaced instruction
        jmp     (CONTINUE_CHORD_DEQUEUE).l
| Explicit initialization is intentional: this runtime is copied from the
| loader image and is not a zeroed BSS.
        .balign 4
mu_voice_selector:
        .long   0
mu_ui_machine:
        .long   0
mu_chord_count:
        .zero   8
mu_chord_notes:
        .zero   8*QUEUE_KEYS            | W4: eight keys a track (paced, the first key of a chord queues too)
mu_pending_key:
        .fill   8,1,0xff                    | 0xff = no pending chromatic key
mu_pending_shift:
        .zero   8
mu_armed_key:
        .fill   8,1,0xff                    | set by a press, promoted by the consumer
mu_armed_shift:
        .zero   8
mu_primary_note:
        .fill   8,1,0xff
mu_extra_note:
        .fill   56,1,0xff
mu_primary_shift:
        .zero   8
mu_extra_shift:
        .zero   56
mu_next:
        .zero   8
mu_held:
        .fill   8*HOLD_SLOTS,1,0xff         | keys held per track, 0xff = none
mu_kbd:
        .zero   8*HOLD_SLOTS                | the keyboard draw's boxes, key + 1
mu_kbd_end:
mu_relpend:
        .zero   8                           | a release owed once the track's voices end (222)
        .balign 4
mu_extra_increment:
        .zero   224                         | 56 saved Q26 increments
mu_ext_ratio:
        .zero   224                         | 56 ratios to the primary's increment, Q16 (233)
mu_ref:
        .zero   32                          | per track: the primary's increment the ratios refer to (233)
mu_handoff:
        .zero   8                           | per track: a new note since the last render (233)
        .balign 4
mu_ext_phase:
        .zero   256                         | 56 resampler phases, Q16 in [0,1), then the 8 primaries' (R7)
mu_ext_carry:
        .zero   256                         | 64 carried-frame counts (0..2)
mu_ext_hist:
        .zero   1024                        | 64 * two carried stereo frames
mu_fetch:
        .zero   (FETCH_FRAMES+2)*8          | one extension's raw source frames
mu_extra_voices:
        .zero   9408                        | 8 tracks * 7 * 168 bytes
mu_scratch:
        .zero   512                         | 64 frames * 2 * 4 bytes
        .global mu_fast, mu_slow
mu_fast:
        .long   0
mu_armslot:
        .byte   0xff
        .balign 4
mu_prim_inc:
        .long   0,0,0,0,0,0,0,0
mu_prim_ok:
        .byte   0,0,0,0,0,0,0,0
mu_slow:
        .long   0
| R2: the reader. mu_reader 0 = every fetch through the stock render (the port's comparison).
        .global mu_reader, mu_rd_own, mu_rd_stock, mu_rd_sig, mu_rd_stable
mu_rd_own:
        .long   0                           | fetches the reader served
mu_rd_stock:
        .long   0                           | ... and the stock render
mu_rd_sig:
        .fill   128,4,0xffffffff            | per extension, then per primary: the settings its last stock render read
mu_rd_stable:
        .zero   64                          | ... and whether that render left the record as it was
        .global mu_unity, mu_true_inc
mu_true_inc:
        .long   UNITY_INC,UNITY_INC,UNITY_INC,UNITY_INC,UNITY_INC,UNITY_INC,UNITY_INC,UNITY_INC
mu_finc:
        .long   0
mu_unity:
        .byte   1                           | R7: 0 = the track at its newest note's rate (the port's comparison)
        .global mu_ramp, mu_g0
mu_ramp:
        .byte   1                           | S0: 0 = one gain a chunk (the port's comparison)
        .balign 4
mu_g0:
        .long   0                           | the gain this voice's chunk starts from, Q16
mu_fdg:
        .long   0                           | the ramp's step
        .global mu_pcache
mu_pcache:
        .byte   1                           | S1: 0 = stock's map routine for every fetch (the port's comparison)
        .global mu_wrap, mu_wrap_end, mu_wrapped, mu_pf_bad76, mu_pf_wraps, mu_sc
mu_sc:
        .zero   8                           | S3: 1 = the track's sample is a single cycle (mu_press_key)
        .global mu_mono, mu_monoc
mu_mono:
        .byte   1                           | S5: 0 = the stereo loops for a mono sample too
mu_monoq:
        .byte   0
mu_ism:
        .byte   0
        .balign 4
mu_monoc:
        .long   0                           | chunks through the mono loops
        .global mu_first, mu_tpl_hits, mu_tpl_miss, mu_pf_tpln, mu_pf_badtpl
mu_first:
        .byte   1                           | S3: 0 = a stock render for every new note's record
mu_pf_tpl:
        .byte   0
        .balign 4
mu_tpl_hits:
        .long   0
mu_tpl_miss:
        .long   0
mu_pf_tpln:
        .long   0
mu_pf_badtpl:
        .long   0
mu_pf_fresh:
        .zero   168
        .global mu_dbg, mu_dbg_n, mu_dbg_rec
mu_dbg:
        .byte   0
        .balign 4
mu_dbg_n:
        .long   0
mu_dbg_at:
        .long   0
        .global mu_dbg_lr, mu_dbg_lr1
mu_dbg_lr:
        .long   0
mu_dbg_lr1:
        .zero   20
mu_wrap:
        .byte   1                           | S3: 0 = a stock render at every loop wrap
mu_wrap_end:
        .byte   1                           | S3: a fetch ending on the loop's last frame leaves the position at its start
mu_wrapped:
        .byte   0
        .balign 4
mu_pf_bad76:
        .long   0
mu_pf_wraps:
        .long   0
        .balign 4
mu_pc:
        .zero   1024                        | 64 * (position, address, frames left in the run, sample slot)
mu_pcw:
        .zero   1024                        | S6: 64 * the same for the loop's start (.fd_map)
        .global mu_wcache, mu_wc_hits, mu_map_n, mu_touch
mu_wc_hits:
        .long   0                           | wraps served from mu_pcw
mu_map_n:
        .long   0                           | calls of stock's map routine
mu_wcache:
        .byte   1                           | S6: 0 = stock's map routine at every wrap
        .global mu_pidx, mu_pcs1
mu_pidx:
        .byte   0                           | S9: the current Part's index, read once a frame (mu_dsp_hook)
mu_pcs1:
        .byte   1                           | S9: 0 = MULTI reads 0x100b14cf wherever it needs the Part
        .global mu_pfirst
mu_pfirst:
        .byte   1                           | S8: 0 = the primary's gain before its filter (the old order)
mu_touch:
        .byte   0                           | S6: 1 = the record's lines read twice and timed (probes 11, 12)
        .balign 4
        .global mu_rd_trust
mu_rd_trust:
        .byte   1                           | R9: the reader takes a record after ONE stock render of it, not
                                            | after one that left it unchanged: a new record's second render and
                                            | the render after a loop wrap were stock's (two in every frame of a
                                            | chord's notes arriving a frame apart). Each fetch still passes the
                                            | reader's own checks; mu_reader 2 compares them all with stock's.
                                            | 0 = wait for the unchanged render (R2..R8)
mu_reader:
        .byte   1
        .global mu_fuse
mu_fuse:
        .byte   1                           | R3: 0 = interpolate to mu_scratch, then mix (the port's comparison)
mu_fused:
        .byte   0                           | this extension's chunk went straight into the mix
        .balign 4
mu_fgain:
        .long   0
        .global mu_pf_n, mu_pf_xf, mu_pf_bad, mu_pf_badpos
mu_pf_n:
        .long   0                           | proof: fetches compared
mu_pf_xf:
        .long   0                           | ... words differing by stock's crossfade rounding
mu_pf_bad:
        .long   0                           | ... words differing otherwise
mu_pf_badpos:
        .long   0                           | ... positions differing after the fetch
        .global mu_pf_first
mu_pf_first:
        .zero   24
mu_pf_rec:
        .zero   168
mu_pf_buf:
        .zero   512
| objcopy omits trailing all-zero bytes. Keep all state inside the image.
mu_runtime_end_marker:
        .long   0x504f4c59                  | "POLY"

| MULTI (241): the bank loader (0x4008c3c6) sets every track's XVOL to 127 after reading the Part's
| page-1 values: XVOL is not kept by stock. On a MULTI track that byte is REL (222), so a saved REL
| came back 127 (Zach, 21 Nov 2026). Here a MULTI track keeps the file's value; fp = the Part.
        .global mu_xvol_load
mu_xvol_load:
        moveq   #0,%d0
        lea     293(%fp),%a0              | XVOL, track 0 (+0x11a + 11)
1:      moveq   #POLY_TYPE,%d2
        cmp.b   34(%fp,%d0.l),%d2         | the machine byte (+0x22 + t)
        beq.s   2f
        move.b  #127,(%a0)
2:      addq.l  #1,%d0
        lea     24(%a0),%a0
        moveq   #8,%d2
        cmp.l   %d0,%d2
        bne.s   1b
        jmp     (0x4008c3dc).l

| And the Part check after a load (0x40002d1c: d5 the track, 100(sp) the Part, a0 the Part + 24 t)
| sets an XVOL other than 127 to 127: a MULTI track keeps it (241).
        .global mu_xvol_check
mu_xvol_check:
        mvs.b   293(%a0),%d0              | displaced
        moveq   #127,%d1                  | displaced
        cmp.l   %d0,%d1
        beq.s   9f
        move.l  %a1,-(%sp)
        movea.l 104(%sp),%a1              | the Part (100(sp) before the push)
        moveq   #POLY_TYPE,%d1
        cmp.b   34(%a1,%d5.l),%d1
        movea.l (%sp)+,%a1                | (flags kept)
        beq.s   9f
        jmp     (0x40002d26).l            | stock: 127, counted
9:      jmp     (0x40002d2e).l


| W6: the Part check clamps each FX1 value to its slot's range in the effect's descriptor: the main
| page's six, then SETUP's (0x400028c0: the least at +130, then the count at +178; d5 the track, a4
| the SETUP bytes, 100(sp) the Part). FILTER's SETUP slots are switches: HP, LP, ENV and HOLD two-way,
| Q four-way, DIST 0..127. On a MULTI track FILTER is MULTIFILTER and the bytes are its own (A the ENV
| switch, three-way; B HPQ and C LPQ, 0..127): a project came back with A, B, C and D cut to 1 at
| most, so a saved HPQ or LPQ over 1 was lost at every load (since 258) and the switch's third
| position read back as its second. A MULTI track's FILTER keeps its SETUP bytes as the file has them.
        .global mu_fxset_check
mu_fxset_check:
        movea.l 100(%sp),%a1              | the Part (a1 and d1 are the displaced pair's)
        moveq   #POLY_TYPE,%d1
        cmp.b   34(%a1,%d5.l),%d1         | the machine byte
        bne.s   8f
        moveq   #4,%d1                    | FX1 FILTER
        cmp.b   (%a1,%d5.l),%d1
        bne.s   8f
        jmp     (0x400028f4).l            | past SETUP's two clamps
8:      movea.l 64(%sp),%a1               | displaced
        move.l  130(%a1),%d1              | displaced
        jmp     (0x400028c8).l

| MULTI (243): the PLAYBACK pages' values live in FLEX's block of the Part (+0x8edaa + 30 t + 6 m,
| m = 1), as the engine reads them (mu_config_type, 214). The UI's sites read the machine byte and
| indexed m = 5 -- the next track's STATIC block (T8: T1's LFO page): a MULTI track's PTCH turned
| one byte and played another (Zach, 21 Nov 2026). Each site here reads the byte as stock does and
| answers FLEX for MULTI. Track copy (0x40026370), which copies the byte itself, is left stock.
        .macro  MU_MACH name, an, dn, read, back
        .global \name
\name:
        adda.l  #0x8eda2,%\an
        \read   (%\an),%\dn
        cmpi.b  #POLY_TYPE,%\dn
        bne.s   1f
        move.b  #1,%\dn
1:      jmp     (\back).l
        .endm
        MU_MACH mu_mach_4003b546, a0, d2, move.b, 0x4003b54e
        MU_MACH mu_mach_4003ecfc, a0, d1, mvs.b, 0x4003ed04
        MU_MACH mu_mach_4003ef84, a0, d1, mvs.b, 0x4003ef8c
        MU_MACH mu_mach_4005073a, a0, d1, mvs.b, 0x40050742
        MU_MACH mu_mach_40050d08, a0, d1, mvs.b, 0x40050d10
        MU_MACH mu_mach_400532b6, a0, d1, mvs.b, 0x400532be
        MU_MACH mu_mach_40053886, a0, d1, mvs.b, 0x4005388e
        MU_MACH mu_mach_40053f3e, a0, d1, mvs.b, 0x40053f46
        MU_MACH mu_mach_40053f96, a0, d1, mvs.b, 0x40053f9e
        MU_MACH mu_mach_4005405c, a4, d1, mvs.b, 0x40054064
        MU_MACH mu_mach_4005483c, a0, d1, mvs.b, 0x40054844
        MU_MACH mu_mach_40054894, a0, d1, mvs.b, 0x4005489c
        MU_MACH mu_mach_40054962, a4, d1, mvs.b, 0x4005496a
        MU_MACH mu_mach_40054d5c, a0, d4, move.b, 0x40054d64
        MU_MACH mu_mach_40055096, a0, d6, move.b, 0x4005509e
        MU_MACH mu_mach_4005a990, a0, d0, mvs.b, 0x4005a998
        MU_MACH mu_mach_4005ba84, a0, d2, mvs.b, 0x4005ba8c
        MU_MACH mu_mach_4005ccda, a0, d2, mvs.b, 0x4005cce2
        MU_MACH mu_mach_4005cdd6, a0, d2, mvs.b, 0x4005cdde
        MU_MACH mu_mach_4006fdda, a0, d1, mvs.b, 0x4006fde2
        .global mu_mach_draw
mu_mach_draw:                             | the page draw's value index (0x4004e4d6)
        mvs.b   %d6,%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   1f
        moveq   #1,%d0
1:      move.l  %d0,%d2
        lsl.l   #3,%d2
        jmp     (0x4004e4dc).l

| 248: the Part apply (0x40009184, 0x40001f7c, 0x4000993a) copies the PLAYBACK pages into the
| live lanes by machine * 6 too: on MULTI it copied machine 5's block (the next track's STATIC
| values, 243's old home) -- a project load, a preset or a set's DEFAULT left RATE at an old +32
| (an octave down) until the knob was turned (Zach, 22 Nov 2026). FLEX's block for MULTI.
        .global mu_apply_a, mu_apply_b, mu_apply_c
mu_apply_a:
        move.l  %d7,%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   1f
        moveq   #1,%d0
1:      move.l  %d0,%d1
        add.l   %d0,%d0
        jmp     (0x4000918a).l
mu_apply_b:
        move.l  %d7,%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   1f
        moveq   #1,%d0
1:      move.l  %d0,%d1
        add.l   %d0,%d0
        jmp     (0x40001f82).l
mu_apply_c:
        move.l  84(%sp),%d0
        cmpi.l  #POLY_TYPE,%d0
        bne.s   1f
        moveq   #1,%d0
1:      move.l  %d0,%d1
        add.l   %d0,%d0
        jmp     (0x40009944).l

| MULTI (214): stock's lock restore at a trig (0x4000c458) and the step handler's PLAYBACK lock
| defaults (0x4009d7fe, 0x4009d862) read the Part's PLAYBACK values at machine * 6: type 5 read the
| next track's. MULTI is FLEX there.
        .global mu_restore_type, mu_step_type_a, mu_step_type_b
mu_restore_type:
        .word   0x7330,0x1800             | displaced mvs.b (a0,d1.l),d1
        cmpi.l  #POLY_TYPE,%d1
        bne.s   1f
        moveq   #1,%d1
1:      movea.l %d1,%a5                   | displaced
        jmp     (0x4000c45e).l
mu_step_type_a:
        .word   0x7510                    | displaced mvs.b (a0),d2
        cmpi.l  #POLY_TYPE,%d2
        bne.s   1f
        moveq   #1,%d2
1:      move.l  %d7,%d1                   | displaced
        add.l   %d1,%d1                   | displaced
        jmp     (0x4009d804).l
mu_step_type_b:
        .word   0x7510
        cmpi.l  #POLY_TYPE,%d2
        bne.s   1f
        moveq   #1,%d2
1:      move.l  %d7,%d1
        add.l   %d1,%d1
        jmp     (0x4009d868).l

| V1: mu_prep_n(track, force), mu.c's mu_prep_n by hand: mu_prep with force 1 when the count of FLEX
| slots holding a file is not the one the track's map was last checked against. A MIDI note's map was
| rebuilt only when the track's own slot or file changed, so a note that arrived while the project was
| still loading its files at power-up (an arpeggiator already running into the unit) built the map from
| the files loaded so far, and the keys of the ones that came after stayed on their neighbours' files,
| past the 12 semitones a file reached: a key range missing until the set was loaded again (Zach's unit,
| 28 Nov 2026). 128 byte reads a note, in the note's task. C ABI: d0/d1/a0 scratch.
        .globl  mu_prep_n
mu_prep_n:
        lea     (0x100b14f0).l,%a0        | FLEX slot 0's settings record: its path's first byte
        moveq   #0,%d1
        moveq   #127,%d0
1:      tst.b   (%a0)
        beq.s   2f
        addq.l  #1,%d1
2:      lea     0x448(%a0),%a0
        subq.l  #1,%d0
        bpl.s   1b
        move.l  4(%sp),%d0                | the track
        cmpi.l  #7,%d0
        bhi.s   9f
        lea     mu_nfile,%a0
        adda.l  %d0,%a0
        mvz.b   (%a0),%d0
        cmp.l   %d0,%d1
        beq.s   9f
        move.b  %d1,(%a0)
        moveq   #1,%d0
        move.l  %d0,8(%sp)                | force
9:      jmp     mu_prep

| ---- mu.c, m68k-linux-gnu-gcc -mcpu=54455 -O2 -fomit-frame-pointer (labels prefixed, sections joined)
#NO_APP
	.align	2
mu_name:
	lea (-40,%sp),%sp
	movem.l #15612,(%sp)
	move.l 44(%sp),%d2
	move.l #1096,%d0
	muls.l %d0,%d2
	move.l %d2,%a0
	add.l #269161712,%a0
	add.l #269161967,%d2
	move.l %a0,%a1
.Lmu_2:
	move.b (%a0),%d0
	move.l %a0,%d1
	addq.l #1,%d1
	tst.b %d0
	jeq .Lmu_6
	move.b (%a0),%d0
	moveq #47,%d3
	mvs.b %d0,%d0
	cmp.l %d0,%d3
	jeq .Lmu_47
	move.l %d1,%a0
	cmp.l %d1,%d2
	jne .Lmu_2
.Lmu_6:
	clr.l %d1
.Lmu_4:
	lea (%a1,%d1.l),%a0
	move.b (%a0),%d0
	jeq .Lmu_8
	move.b (%a0),%d0
	moveq #46,%d2
	mvs.b %d0,%d0
	cmp.l %d0,%d2
	jeq .Lmu_8
	addq.l #1,%d1
	moveq #64,%d7
	cmp.l %d1,%d7
	jne .Lmu_4
.Lmu_7:
	move.w #-1,%a5
	move.l %a1,%d6
	moveq #2,%d5
	moveq #1,%d3
	sub.l %a0,%a0
	subq.l #1,%d6
	lea (mu_pc0),%a3
.Lmu_24:
	lea (%a1,%a0.l),%a2
	moveq #6,%d7
	move.b (%a2),%d4
	move.l %d4,%d2
	add.l #-65,%d2
	mvz.b %d2,%d2
	cmp.l %d2,%d7
	jcs .Lmu_48
	tst.l %a0
	jeq .Lmu_49
	lea (%a0,%d6.l),%a2
	moveq #64,%d0
	move.b (%a2),%d7
	move.l %d3,%d2
	mvs.b %d7,%d7
	cmp.l %d7,%d0
	jge .Lmu_15
	move.b (%a2),%d7
	moveq #90,%d0
	mvs.b %d7,%d7
	cmp.l %d7,%d0
	jge .Lmu_11
.Lmu_15:
	move.b (%a2),%d7
	moveq #96,%d0
	mvs.b %d7,%d7
	cmp.l %d7,%d0
	jge .Lmu_16
	move.b (%a2),%d7
	moveq #122,%d0
	mvs.b %d7,%d7
	cmp.l %d7,%d0
	jge .Lmu_11
.Lmu_16:
	cmp.l %d1,%d3
	jge .Lmu_13
	mvs.b %d4,%d4
	move.l %d3,%a2
	move.l %d3,%a4
	mvs.b -65(%a3,%d4.l),%d7
.Lmu_14:
	add.l %a1,%a2
	move.b (%a2),%d4
	moveq #35,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jeq .Lmu_17
	move.b (%a2),%d4
	moveq #115,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jeq .Lmu_17
	move.b (%a2),%d4
	moveq #83,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jeq .Lmu_17
	move.b (%a2),%d4
	moveq #98,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jeq .Lmu_50
	move.b (%a2),%d4
	moveq #45,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jeq .Lmu_51
.Lmu_25:
	sub.l %a4,%a4
.Lmu_21:
	move.b (%a2),%d4
	moveq #47,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jge .Lmu_11
	move.b (%a2),%d4
	moveq #57,%d0
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jlt .Lmu_11
	move.b (%a2),%d4
	mvs.b %d4,%d4
	move.l %d4,%a2
	tst.l %a4
	jne .Lmu_22
	add.l #-48,%d4
.Lmu_23:
	addq.l #1,%d4
	moveq #12,%d0
	muls.l %d0,%d4
	add.l %d7,%d4
	cmp.l #128,%d4
	jcc .Lmu_11
	move.l 52(%sp),%a2
	move.l %d4,%a5
	move.l %a0,(%a2)
.Lmu_11:
	addq.l #1,%a0
	addq.l #1,%d3
	addq.l #1,%d5
	cmp.l %d1,%d2
	jlt .Lmu_24
.Lmu_13:
	move.l %a5,%d0
	movem.l (%sp),#15612
	move.l 48(%sp),%a0
	move.l %a1,(%a0)
	lea (40,%sp),%sp
	rts
.Lmu_47:
	lea (1,%a0),%a1
	move.l %a1,%d1
	move.l %d1,%a0
	cmp.l %d1,%d2
	jne .Lmu_2
	jra .Lmu_6
.Lmu_50:
	subq.l #1,%d7
	move.l %d5,%a4
.Lmu_19:
	cmp.l %d5,%d1
	jle .Lmu_11
	lea (%a1,%d5.l),%a2
	moveq #45,%d0
	move.b (%a2),%d4
	mvs.b %d4,%d4
	cmp.l %d4,%d0
	jne .Lmu_25
.Lmu_51:
	addq.l #1,%a4
	cmp.l %a4,%d1
	jle .Lmu_11
	lea (%a1,%a4.l),%a2
	move.w #1,%a4
	jra .Lmu_21
.Lmu_48:
	move.l %d3,%d2
	addq.l #1,%a0
	addq.l #1,%d3
	addq.l #1,%d5
	cmp.l %d1,%d2
	jlt .Lmu_24
	jra .Lmu_13
.Lmu_17:
	addq.l #1,%d7
	move.l %d5,%a4
	jra .Lmu_19
.Lmu_49:
	moveq #1,%d0
	cmp.l %d1,%d0
	jeq .Lmu_13
	mvs.b %d4,%d4
	move.w #1,%a2
	move.w #1,%a4
	move.l %d3,%d2
	mvs.b -65(%a3,%d4.l),%d7
	jra .Lmu_14
.Lmu_8:
	tst.l %d1
	jne .Lmu_7
	move.w #-1,%a5
	move.l 48(%sp),%a0
	move.l %a5,%d0
	movem.l (%sp),#15612
	move.l %a1,(%a0)
	lea (40,%sp),%sp
	rts
.Lmu_22:
	moveq #48,%d4
	sub.l %a2,%d4
	jra .Lmu_23
	.align	2
mu_same:
	link.w %fp,#-16
	move.l %a2,-(%sp)
	move.l %d2,-(%sp)
	pea -8(%fp)
	pea -16(%fp)
	lea mu_name,%a2
	move.l 8(%fp),-(%sp)
	jsr (%a2)
	lea (12,%sp),%sp
	tst.l %d0
	jlt .Lmu_53
	pea -4(%fp)
	pea -12(%fp)
	move.l 12(%fp),-(%sp)
	jsr (%a2)
	lea (12,%sp),%sp
	tst.l %d0
	jlt .Lmu_53
	move.l -8(%fp),%d2
	cmp.l -4(%fp),%d2
	jne .Lmu_53
	tst.l %d2
	jle .Lmu_56
	move.l -12(%fp),%a1
	move.l -16(%fp),%a0
	add.l %a0,%d2
.Lmu_55:
	move.b (%a0),%d1
	move.b (%a1),%d0
	addq.l #1,%a0
	addq.l #1,%a1
	mvs.b %d1,%d1
	mvs.b %d0,%d0
	cmp.l %d1,%d0
	jne .Lmu_53
	cmp.l %a0,%d2
	jne .Lmu_55
.Lmu_56:
	move.l -24(%fp),%d2
	moveq #1,%d0
	move.l -20(%fp),%a2
	unlk %fp
	rts
.Lmu_53:
	move.l -24(%fp),%d2
	clr.l %d0
	move.l -20(%fp),%a2
	unlk %fp
	rts
	.align	2
dec:
	lea (-12,%sp),%sp
	move.l 20(%sp),%d0
	movem.l #28,(%sp)
	move.l 16(%sp),%a0
	tst.l %d0
	jlt .Lmu_68
	moveq #99,%d1
	cmp.l %d0,%d1
	jge .Lmu_62
.Lmu_69:
	move.l %d0,%d1
	moveq #100,%d3
	divs.l %d3,%d1
	add.l #48,%d1
	move.b %d1,(%a0)+
.Lmu_63:
	moveq #10,%d3
	move.l %d0,%d1
	divs.l %d3,%d1
	move.l %d1,%d2
	rems.l %d3,%d4:%d2
	moveq #10,%d2
	move.l %d4,%d1
	add.l #48,%d1
	move.b %d1,(%a0)+
	rems.l %d2,%d1:%d0
	add.l #48,%d1
	move.b %d1,(%a0)+
	movem.l (%sp),#28
	move.l %a0,%d0
	lea (12,%sp),%sp
	rts
.Lmu_68:
	move.b #45,(%a0)+
	neg.l %d0
	moveq #99,%d1
	cmp.l %d0,%d1
	jlt .Lmu_69
.Lmu_62:
	moveq #9,%d4
	cmp.l %d0,%d4
	jlt .Lmu_63
	moveq #10,%d2
	rems.l %d2,%d1:%d0
	add.l #48,%d1
	move.b %d1,(%a0)+
	movem.l (%sp),#28
	move.l %a0,%d0
	lea (12,%sp),%sp
	rts
	.align	2
	.globl	mu_prep
mu_prep:
	lea (-184,%sp),%sp
	moveq #7,%d0
	movem.l #31996,(%sp)
	move.l 188(%sp),%d3
	move.l 192(%sp),%d1
	cmp.l %d3,%d0
	jcs .Lmu_70
	move.l 1187521622,%a0
	moveq #3,%d4
	move.b 269161679,%d2
	move.l %d3,%d0
	add.l #585803,%a0
	lsl.l #2,%d0
	and.l %d4,%d2
	move.l #6322,%d4
	add.l %d3,%d0
	muls.l %d4,%d2
	add.l %d2,%a0
	add.l %d0,%a0
	move.b (%a0),47(%sp)
	mvz.b 47(%sp),%d0
	move.l %d0,%a4
	tst.b 47(%sp)
	jlt .Lmu_117
	move.l %d0,%d2
	move.l #1096,%d0
	muls.l %d0,%d2
	add.l #269161712,%d2
	tst.l %d1
	jeq .Lmu_110
	moveq #24,%d0
	muls.l %d3,%d0
	lea mu_cs,%a3
.Lmu_74:
	move.l %d0,%a1
	clr.l %d0
	addq.l #1,mu_preps
	add.l #mu_cname,%a1
.Lmu_77:
	move.l %d2,%a0
	add.l %d0,%a0
	move.b (%a0),%d1
	move.b %d1,(%a1,%d0.l)
	addq.l #1,%d0
	move.b (%a0),%d1
	jeq .Lmu_76
	moveq #24,%d1
	cmp.l %d0,%d1
	jne .Lmu_77
.Lmu_76:
	move.l %sp,%d5
	add.l #52,%d5
	move.l %d5,-(%sp)
	move.l %sp,%d4
	add.l #52,%d4
	move.l %d4,-(%sp)
	move.l %a4,-(%sp)
	lea (59,%sp),%a0
	move.b (%a0),(%a3,%d3.l)
	lea mu_name,%a2
	jsr (%a2)
	lea (12,%sp),%sp
	lea mu_cms,%a0
	move.l %d0,%a5
	not.l %d0
	add.l %d0,%d0
	subx.l %d0,%d0
	neg.l %d0
	move.b %d0,(%a0,%d3.l)
	tst.l %a5
	jlt .Lmu_70
	move.w %a5,%d0
	lea mu_croot,%a0
	move.l %a4,%d6
	move.l %d6,%d2
	lea mu_same,%a3
	subq.l #1,%d2
	move.b %d0,(%a0,%d3.l)
	tst.l %d6
	jeq .Lmu_81
.Lmu_78:
	move.l %a4,-(%sp)
	move.l %d2,-(%sp)
	jsr (%a3)
	addq.l #8,%sp
	tst.l %d0
	jeq .Lmu_81
	move.l %d2,%d6
	move.l %d6,%d2
	subq.l #1,%d2
	tst.l %d6
	jne .Lmu_78
.Lmu_81:
	move.l %a4,%d7
	moveq #127,%d1
	move.l %d7,%d2
	addq.l #1,%d2
	lea mu_same,%a3
	cmp.l %d7,%d1
	jeq .Lmu_83
.Lmu_82:
	move.l %a4,-(%sp)
	move.l %d2,-(%sp)
	jsr (%a3)
	addq.l #8,%sp
	tst.l %d0
	jeq .Lmu_118
	move.l %d2,%d7
	moveq #127,%d1
	move.l %d7,%d2
	addq.l #1,%d2
	cmp.l %d7,%d1
	jne .Lmu_82
.Lmu_83:
	lea 56(%sp,%d6.l),%a3
	move.l %d6,%d2
.Lmu_87:
	move.l %d5,-(%sp)
	move.l %d4,-(%sp)
	move.l %d2,-(%sp)
	jsr (%a2)
	lea (12,%sp),%sp
	move.l %d2,%d1			| Y4 (hand-edited; mu.c carries the same): a file that did not load (its slot's
	mulu.w #44,%d1			| state, FSTATE + 8, not 0: a load error, out of RAM) gets note -100, so its
	add.l #0x46c922cc,%d1		| notes play the nearest file that did. Before, they stayed on its empty slot,
	move.l %d1,%a0			| silent (Zach's unit, 1 Dec 2026: F# G G# with G3-G6 unloaded)
	tst.l (%a0)
	jeq 1f
	moveq #-100,%d0
1:	move.l %d2,%d1
	addq.l #1,%d2
	move.b %d0,(%a3)+
	cmp.l %d7,%d1
	jne .Lmu_87
.Lmu_84:
	lsl.l #7,%d3
	lea 57(%sp,%d7.l),%a2
	move.l %sp,%d5
	sub.l %a1,%a1
	add.l #56,%d5
	move.l %d3,%a6
	move.l %d3,%a3
	add.l #mu_mslot,%a6
	add.l #mu_mptch,%a3
.Lmu_86:
	cmp.l %d6,%d7
	jcs .Lmu_96
	move.l %d5,%a0
	move.l %a5,%d4
	add.l %d6,%a0
	move.l %a4,%d2
	move.l #1000,%d3
.Lmu_91:
	mvs.b (%a0)+,%d1
	move.l %a1,%d0
	sub.l %d1,%d0
	jmi .Lmu_119
.Lmu_89:
	cmp.l %d0,%d3
	jle .Lmu_90
	move.l %a0,%d2
	sub.l %d5,%d2
	subq.l #1,%d2
	move.l %d1,%d4
	move.l %d0,%d3
.Lmu_90:
	cmp.l %a0,%a2
	jne .Lmu_91
.Lmu_88:
	move.l %a1,%d0
	sub.l %d4,%d0
	move.b %d2,(%a6,%a1.l)
| V1 (hand-edited; mu.c carries the same): past 12 semitones from the nearest file the whole octaves go
| to the voice's octave shift (mu_moct, signed) and the rest, within 12, stays the PTCH byte
	moveq #0,%d1
1:	moveq #12,%d4
	cmp.l %d0,%d4
	jge 2f
	sub.l %d4,%d0
	addq.l #1,%d1
	jra 1b
2:	moveq #-12,%d4
	cmp.l %d0,%d4
	jle 3f
	sub.l %d4,%d0
	subq.l #1,%d1
	jra 2b
3:	lea (mu_moct-mu_mptch)(%a3),%a0
	move.b %d1,(%a0,%a1.l)
.Lmu_93:
	muls.w #5,%d0
	add.l #64,%d0
	move.b %d0,(%a3,%a1.l)
	addq.l #1,%a1
	cmp.l #128,%a1
	jne .Lmu_86
.Lmu_70:
	movem.l (%sp),#31996
	lea (184,%sp),%sp
	rts
.Lmu_117:
	st %d1
	clr.b %d4
	lea mu_cs,%a0
	move.b %d1,(%a0,%d3.l)
	lea mu_cms,%a0
	move.b %d4,(%a0,%d3.l)
	movem.l (%sp),#31996
	lea (184,%sp),%sp
	rts
.Lmu_119:
	move.l %d1,%d0
	sub.l %a1,%d0
	jra .Lmu_89
.Lmu_92:
	moveq #12,%d1
	cmp.l %d0,%d1
	jge .Lmu_93
	moveq #12,%d0
	muls.w #5,%d0
	add.l #64,%d0
	move.b %d0,(%a3,%a1.l)
	addq.l #1,%a1
	cmp.l #128,%a1
	jne .Lmu_86
	jra .Lmu_70
.Lmu_96:
	move.b 47(%sp),%d2
	move.l %a5,%d4
	jra .Lmu_88
.Lmu_110:
	lea mu_cs,%a3
	mvz.b (%a3,%d3.l),%d0
	cmp.l %d0,%a4
	jeq .Lmu_111
	moveq #24,%d0
	muls.l %d3,%d0
	addq.l #1,mu_preps
	move.l %d0,%a1
	clr.l %d0
	add.l #mu_cname,%a1
	jra .Lmu_77
.Lmu_111:
	moveq #24,%d0
	muls.l %d3,%d0
	move.l %d0,%a1
	add.l #mu_cname,%a1
.Lmu_75:
	move.l %d2,%a0
	add.l %d1,%a0
	move.b (%a0),%d4
	mvs.b (%a1,%d1.l),%d5
	addq.l #1,%d1
	mvs.b %d4,%d4
	cmp.l %d5,%d4
	jne .Lmu_74
	move.b (%a0),%d4
	jeq .Lmu_70
	moveq #24,%d4
	cmp.l %d1,%d4
	jne .Lmu_75
	movem.l (%sp),#31996
	lea (184,%sp),%sp
	rts
.Lmu_118:
	cmp.l %d7,%d6
	jhi .Lmu_84
	lea 56(%sp,%d6.l),%a3
	move.l %d6,%d2
	jra .Lmu_87
	.align	2
	.globl	mu_ms
mu_ms:
	lea (-12,%sp),%sp
	moveq #7,%d1
	move.l 16(%sp),%d0
	movem.l #28,(%sp)
	cmp.l %d0,%d1
	jcs .Lmu_123
	move.l 1187521622,%a0
	moveq #3,%d4
	move.b 269161679,%d2
	move.l %d0,%d1
	add.l #585803,%a0
	lsl.l #2,%d1
	lea mu_cs,%a1
	mvz.b (%a1,%d0.l),%d3
	and.l %d4,%d2
	move.l #6322,%d4
	add.l %d0,%d1
	muls.l %d4,%d2
	clr.b %d4
	add.l %d2,%a0
	st %d2
	add.l %d1,%a0
	move.b (%a0),%d1
	lea (23,%sp),%a0
	move.b (%a0),mu_dk
	move.b %d4,mu_do
	move.b %d2,mu_ds
	mvz.b %d1,%d2
	move.b %d1,mu_dt
	cmp.l %d3,%d2
	jne .Lmu_123
	lea mu_cms,%a0
	tst.b (%a0,%d0.l)
	jeq .Lmu_123
	lea mu_croot,%a0
	move.b (%a0,%d0.l),%d1
	move.l 20(%sp),%a0
	addq.l #1,mu_ms_calls
	cmp.l #135,%a0
	jhi .Lmu_124
	mvz.b %d1,%d1
	lea -12(%a0,%d1.l),%a1
	cmp.l #128,%a1
	jlt .Lmu_126
.Lmu_130:
	move.w #127,%a1
.Lmu_127:
	lsl.l #7,%d0
	moveq #5,%d4
	move.l %d0,%a0
	add.l #mu_mptch,%a0
	mvz.b (%a0,%a1.l),%d2
	move.l %d0,%a0
	add.l #mu_mslot,%a0
	move.b (%a0,%a1.l),%d3
	move.l %d2,%d1
	add.l #-64,%d1
	divs.l %d4,%d1
	move.b %d3,mu_ds
	mvz.b %d3,%d0
	lsl.l #8,%d0
	move.b %d1,mu_do
	or.l %d2,%d0
	bset #16,%d0
	lea (mu_moct-mu_mslot)(%a0),%a0	| V1: the octave shift, the answer's top byte
	mvz.b (%a0,%a1.l),%d1
	lsl.l #8,%d1
	lsl.l #8,%d1
	lsl.l #8,%d1
	or.l %d1,%d0
.Lmu_120:
	movem.l (%sp),#28
	lea (12,%sp),%sp
	rts
.Lmu_123:
	movem.l (%sp),#28
	clr.l %d0
	lea (12,%sp),%sp
	rts
.Lmu_124:
	move.l 20(%sp),%a1
	lea (-128,%a1),%a1
	cmp.l #128,%a1
	jge .Lmu_130
.Lmu_126:
	tst.l %a1
	jge .Lmu_127
	lsl.l #7,%d0
	sub.l %a1,%a1
	moveq #5,%d4
	move.l %d0,%a0
	add.l #mu_mptch,%a0
	mvz.b (%a0,%a1.l),%d2
	move.l %d0,%a0
	add.l #mu_mslot,%a0
	move.b (%a0,%a1.l),%d3
	move.l %d2,%d1
	add.l #-64,%d1
	divs.l %d4,%d1
	move.b %d3,mu_ds
	mvz.b %d3,%d0
	lsl.l #8,%d0
	move.b %d1,mu_do
	or.l %d2,%d0
	bset #16,%d0
	lea (mu_moct-mu_mslot)(%a0),%a0
	mvz.b (%a0,%a1.l),%d1
	lsl.l #8,%d1
	lsl.l #8,%d1
	lsl.l #8,%d1
	or.l %d1,%d0
	jra .Lmu_120
	.align	2
	.globl	mu_note
mu_note:
	move.l %d3,-(%sp)
	moveq #7,%d0
	move.l %d2,-(%sp)
	move.l 12(%sp),%d3
	cmp.l %d3,%d0
	jcs .Lmu_136
	move.l 16(%sp),%d0
	moveq #118,%d1
	subq.l #8,%d0
	cmp.l %d0,%d1
	jcs .Lmu_136
	move.l 16(%sp),%d2
	add.l #128,%d2
	tst.l 20(%sp)
	jeq .Lmu_139
	clr.l -(%sp)
	move.l %d3,-(%sp)
	jsr mu_prep_n				| V1 (hand-edited; mu.c carries the same)
	move.l %d2,-(%sp)
	move.l %d3,-(%sp)
	jsr mu_press
	lea (16,%sp),%sp
	moveq #1,%d0
.Lmu_131:
	move.l (%sp)+,%d2
	move.l (%sp)+,%d3
	rts
.Lmu_136:
	move.l (%sp)+,%d2
	clr.l %d0
	move.l (%sp)+,%d3
	rts
.Lmu_139:
	move.l %d2,-(%sp)
	move.l %d3,-(%sp)
	jsr mu_release
	addq.l #8,%sp
	moveq #1,%d0
	jra .Lmu_131
	.align	2
	.globl	mu_is_ms
mu_is_ms:
	move.l %d2,-(%sp)
	moveq #7,%d0
	move.l 8(%sp),%d2
	cmp.l %d2,%d0
	jcc .Lmu_145
	move.l (%sp)+,%d2
	clr.l %d0
	rts
.Lmu_145:
	clr.l -(%sp)
	move.l %d2,-(%sp)
	jsr mu_prep_n				| V1 (hand-edited; mu.c carries the same)
	addq.l #8,%sp
	lea mu_cms,%a0
	mvz.b (%a0,%d2.l),%d0
	jne 1f
	move.l %d2,-(%sp)		| 245: a single cycle takes MIDI notes as their own pitch too
	jsr mf_is_sc			| (MIDI ROUTING's rt_mnote: no +24)
	addq.l #4,%sp
1:	move.l (%sp)+,%d2
	rts
.Lmu_C0:
	.string	"MULTI"
	.align	2
	.globl	mu_dbgname
mu_dbgname:
	lea (-12,%sp),%sp
	movem.l #1036,(%sp)
	mvz.b mu_dk,%d3
	cmp.l #255,%d3
	jeq .Lmu_153
	move.b -2147483648,%d0
	moveq #7,%d1
	move.l #1176,%d2
	and.l %d1,%d0
	move.w %d0,%d1
	muls.l %d2,%d0
	move.l %d0,%a0
	add.l #mu_extra_voices+1176,%d0
	add.l #mu_extra_voices,%a0
	mulu.w #168,%d1
	move.l %d1,%a1
	add.l #-2147464744,%a1
	move.b (%a1),%d2
	sne %d2
	mvs.b %d2,%d2
	neg.l %d2
.Lmu_149:
	tst.b (%a0)
	jeq .Lmu_148
	addq.l #1,%d2
.Lmu_148:
	lea (168,%a0),%a0
	cmp.l %a0,%d0
	jne .Lmu_149
	moveq #75,%d0
	move.l %d3,-(%sp)
	pea mu_dbuf+1
	lea dec,%a2
	move.b %d0,mu_dbuf
	jsr (%a2)
	mvz.b mu_ds,%d0
	addq.l #8,%sp
	cmp.l #255,%d0
	jeq .Lmu_157
	move.b #83,(%a0)+
	mvz.b mu_ds,%d0
	move.l %d0,%a1
	pea 1(%a1)
	move.l %a0,-(%sp)
	jsr (%a2)
	move.b mu_do,%d0
	addq.l #8,%sp
	tst.b %d0
	jlt .Lmu_152
	move.b #43,(%a0)+
	move.b mu_do,%d0
.Lmu_152:
	mvs.b %d0,%d0
	move.l %d0,-(%sp)
	move.l %a0,-(%sp)
	jsr (%a2)
	addq.l #8,%sp
	move.b #86,(%a0)+
	move.l %d2,-(%sp)
	move.l %a0,-(%sp)
	jsr (%a2)
	addq.l #8,%sp
	clr.b (%a0)
	lea mu_dbuf,%a0
.Lmu_146:
	movem.l (%sp),#1036
	move.l %a0,%d0
	lea (12,%sp),%sp
	rts
.Lmu_157:
	move.b #84,(%a0)+
	mvz.b mu_dt,%d0
	move.l %d0,%a1
	pea 1(%a1)
	move.l %a0,-(%sp)
	jsr (%a2)
	addq.l #8,%sp
	move.b #86,(%a0)+
	move.l %d2,-(%sp)
	move.l %a0,-(%sp)
	jsr (%a2)
	addq.l #8,%sp
	clr.b (%a0)
	lea mu_dbuf,%a0
	jra .Lmu_146
.Lmu_153:
	movem.l (%sp),#1036
	lea .Lmu_C0,%a0
	move.l %a0,%d0
	lea (12,%sp),%sp
	rts
	.align	2
	.globl	mu_env_press
mu_env_press:
	lea (-28,%sp),%sp
	moveq #6,%d0
	move.l 32(%sp),%d1
	move.l 40(%sp),%a0
	movem.l #31756,(%sp)
	lsl.l #3,%d1
	move.l 36(%sp),%d2
	cmp.l %a0,%d0
	jcc .Lmu_171
	lea mu_env_lvl,%a1
	lea mu_env_st,%a4
	lea mu_env_note,%a3
	lea mu_env_fast,%a2
.Lmu_159:
	cmp.l #255,%d2
	jeq .Lmu_160
	move.l %d1,%a0
	move.l %d1,%a5
	move.l %d1,%a6
	add.l #mu_env_st+1,%a0
	add.l #mu_env_note,%a5
	add.l #mu_env_fast,%a6
	moveq #1,%d0
.Lmu_162:
	tst.b (%a0)+
	jeq .Lmu_161
	mvz.b (%a5,%d0.l),%d3
	cmp.l %d3,%d2
	jeq .Lmu_174
.Lmu_161:
	addq.l #1,%d0
	moveq #8,%d3
	cmp.l %d0,%d3
	jne .Lmu_162
.Lmu_160:
	moveq #1,%d0
	clr.b %d3
	move.b %d2,(%a3,%d1.l)
	clr.l (%a1,%d1.l*4)
	move.b %d0,(%a4,%d1.l)
	move.b %d3,(%a2,%d1.l)
	movem.l (%sp),#31756
	lea (28,%sp),%sp
	rts
.Lmu_174:
	moveq #1,%d3
	move.b %d3,(%a6,%d0.l)
	moveq #4,%d3
	addq.l #1,%d0
	move.b %d3,-1(%a0)
	moveq #8,%d3
	cmp.l %d0,%d3
	jne .Lmu_162
	jra .Lmu_160
.Lmu_171:
	lea 1(%a0,%d1.l),%a0
	lea mu_env_st,%a4
	lea (%a4,%d1.l),%a5
	lea mu_env_note,%a3
	lea mu_env_fast,%a2
	lea mu_env_lvl,%a1
	move.b (%a5),(%a4,%a0.l)
	lea (%a3,%d1.l),%a5
	move.b (%a5),(%a3,%a0.l)
	lea (%a2,%d1.l),%a5
	move.b (%a5),(%a2,%a0.l)
	lea (%a1,%d1.l*4),%a5
	move.l (%a5),(%a1,%a0.l*4)
	jra .Lmu_159
	.align	2
	.globl	mu_env_release
mu_env_release:
	move.l 4(%sp),%d0
	lea mu_env_st,%a0
	lsl.l #3,%d0
	add.l 8(%sp),%d0
	tst.b (%a0,%d0.l)
	jeq .Lmu_175
	moveq #4,%d1
	move.b %d1,(%a0,%d0.l)
.Lmu_175:
	rts
	.align	2
	.globl	mu_env_step
mu_env_step:
	lea (-28,%sp),%sp
	move.l 32(%sp),%d1
	movem.l #3196,(%sp)
	moveq #72,%d4
	moveq #127,%d2
	muls.l %d1,%d4
	moveq #127,%d5
	lsl.l #3,%d1
	lea mu_env_st,%a2
	lea mu_env_lvl,%a1
	move.l %d4,%a0
	add.l #-2147481571,%a0		| 253: SUS lane 13 (B)
	move.b (%a0),%d0
	add.l 36(%sp),%d1
	mvz.b (%a2,%d1.l),%d3
	and.l %d2,%d0
	swap %d0
	clr.w %d0
	move.l %d0,%d2
	divu.l %d5,%d2
	moveq #3,%d5
	move.l %d2,%d0
	cmp.l %d3,%d5
	jeq .Lmu_187
	move.l (%a1,%d1.l*4),%d5
	moveq #3,%d6
	cmp.l %d3,%d6
	jcs .Lmu_181
	moveq #1,%d6
	cmp.l %d3,%d6
	jeq .Lmu_182
	subq.l #2,%d3
	tst.l %d3
	jne .Lmu_184
	move.l %d4,%a3
	add.l #-2147481572,%a3		| 253: DEC lane 12 (A)
	mvz.b (%a3),%d3
	lea (-12,%sp),%sp		| ZQ (hand-edited; mu.c carries the same): the step is mf.c's mf_dec_step
	movem.l %d0-%d1/%a1,(%sp)	| (x, level, SUS, DEC), a share of the level over SUS, not mu_step's fixed one
	move.l %d3,-(%sp)
	move.l %d0,-(%sp)
	move.l %d5,-(%sp)
	move.l %d1,-(%sp)
	jsr mf_dec_step
	lea (16,%sp),%sp
	move.l %d0,%a0
	movem.l (%sp),%d0-%d1/%a1
	lea (12,%sp),%sp
.Lmu_188:
	add.l %a0,%d2
	cmp.l %d2,%d5
	jhi .Lmu_189
	lea mu_env_note,%a0
	mvz.b (%a0,%d1.l),%d2
	cmp.l #255,%d2
	jeq .Lmu_206
	moveq #3,%d2
	move.b %d2,(%a2,%d1.l)
.Lmu_187:
	movem.l (%sp),#3196
	move.l %d0,(%a1,%d1.l*4)
	lea (28,%sp),%sp
	rts
.Lmu_181:
	subq.l #4,%d3
	tst.l %d3
	jne .Lmu_184
	lea mu_env_fast,%a0
	move.l #1638,%d2		| a key pressed again: its old copy fades over ~40 chunks (~15 ms), not 5 (~2 ms) -- 236
	tst.b (%a0,%d1.l)
	jeq .Lmu_relknob
	moveq #2,%d0			| W5: 2 = the voice a waiting note takes (mu_pace_in): 12 chunks from full (4.4 ms)
	cmp.b (%a0,%d1.l),%d0
	jne .Lmu_gsoft
	move.l #5461,%d2
	jra .Lmu_191
.Lmu_gsoft:
	moveq #3,%d0			| X9: 3 = a release tail the soft guard shortens (mflt_begin): 138 chunks from full
	cmp.b (%a0,%d1.l),%d0		| (50 ms); X8's 40 chunks (15 ms) ticked at 6-9 cuts a second (Zach, 1 Dec 2026)
	jne .Lmu_191
	move.l #475,%d2
	jra .Lmu_191
.Lmu_relknob:
	move.l %d4,%a0
	add.l #-2147481570,%a0		| 253: REL lane 14 (C)
	move.b (%a0),%d0
	moveq #127,%d3
	moveq #1,%d2
	swap %d2
	and.l %d3,%d0
	move.l #125,%d6			| REL 0..127 reads as 2..127: 0 and 1 always clicked (Zach, 237)
	mulu.l %d6,%d0
	divu.l %d3,%d0
	addq.l #2,%d0
	muls.l %d0,%d0
	move.l #8268,%d4
	move.l #10000,%d6
	muls.l %d4,%d0
	divu.l %d6,%d0
	moveq #1,%d2
	swap %d2
	addq.l #3,%d0
	divu.l %d0,%d2
	addq.l #1,%d2
.Lmu_191:
	cmp.l %d2,%d5
	jhi .Lmu_192
	clr.b %d0
	move.b %d0,(%a2,%d1.l)
.Lmu_184:
	movem.l (%sp),#3196
	clr.l %d0
	move.l %d0,(%a1,%d1.l*4)
	lea (28,%sp),%sp
	rts
.Lmu_182:
	move.l %d4,%a0
	add.l #-2147481567,%a0		| 253: ATK lane 17 (the LEVEL knob), stored 127 - ATK: the slot's
	move.b (%a0),%d2		| default 127 (stock XVOL's) is ATK 0
	moveq #127,%d3
	moveq #1,%d0
	swap %d0
	and.l %d3,%d2
	eor.l %d3,%d2
	tst.l %d2
	jeq .Lmu_186
	muls.l %d2,%d2
	move.l #8268,%d4
	move.l #10000,%d6
	muls.l %d4,%d2
	divu.l %d6,%d2
	moveq #1,%d0
	swap %d0
	addq.l #3,%d2
	divu.l %d2,%d0
	addq.l #1,%d0
.Lmu_186:
	add.l %d5,%d0
	cmp.l #65536,%d0
	jcs .Lmu_187
	moveq #2,%d0
	move.b %d0,(%a2,%d1.l)
	moveq #1,%d0
	swap %d0
	movem.l (%sp),#3196
	move.l %d0,(%a1,%d1.l*4)
	lea (28,%sp),%sp
	rts
.Lmu_189:
	move.l %d5,%d0
	sub.l %a0,%d0
	movem.l (%sp),#3196
	move.l %d0,(%a1,%d1.l*4)
	lea (28,%sp),%sp
	rts
.Lmu_192:
	move.l %d5,%d0
	sub.l %d2,%d0
	movem.l (%sp),#3196
	move.l %d0,(%a1,%d1.l*4)
	lea (28,%sp),%sp
	rts
.Lmu_206:
	moveq #4,%d2
	move.b %d2,(%a2,%d1.l)
	jra .Lmu_187
	.align	2
	.globl	mu_env_off
mu_env_off:
	move.l 4(%sp),%d0
	move.l 8(%sp),%a1
	lsl.l #3,%d0
	move.l %d0,%a0
	add.l #mu_env_st,%a0
	tst.b (%a0,%a1.l)
	seq %d0
	mvs.b %d0,%d0
	neg.l %d0
	rts
	.align	2
	.globl	mu_amp_ui
mu_amp_ui:
	lea (-32,%sp),%sp
	movem.l #7292,(%sp)
	move.b 269161676,%d2
	move.l 1187521622,%d0
	move.b 269161679,%d1
	move.l -2147483630,%a0
	tst.l %a0
	jne .Lmu_219
	moveq #3,%d3
	and.l %d3,%d1
	moveq #7,%d3
	and.l %d3,%d2
	move.l %d0,%a0
	move.l #6322,%d0
	add.l #585122,%a0
	muls.l %d0,%d1
	moveq #5,%d0
	add.l %d2,%a0
	add.l %d1,%a0
	move.b (%a0),%d3
	eor.l %d0,%d3
	tst.b %d3
	seq %d3
	neg.l %d3
	mvz.b %d3,%d3
	move.l %d3,%d0
.Lmu_210:
	mvz.b mu_amp_shown,%d1
	cmp.l %d1,%d0
	jeq .Lmu_209
	move.b %d3,mu_amp_shown
	lea fmt_at,%a4
	clr.l %d4
	lea fmt_stock,%a2
	lea lab_at,%a3
.Lmu_216:
	move.l %d4,%d1
	tst.l %d3
	jeq .Lmu_212
	add.l #lab_multi,%d1
	move.l (%a3)+,%d2
	sub.l %d1,%d2
	move.l %d1,%a0
	addq.l #6,%d1
.Lmu_214:
	lea (%a0,%d2.l),%a1
	move.b (%a0)+,%d0
	move.b %d0,(%a1)
	cmp.l %d1,%a0
	jne .Lmu_214
	tst.l %d3
	jne .Lmu_220
	moveq #24,%d0
	addq.l #4,%a2
	move.l -4(%a2),%d1
	move.l %d1,%d6
	lsr.l %d0,%d6
	move.l (%a4)+,%d0
	move.l %d1,%d5
	move.l %d0,%a0
	move.l %d1,%d2
	clr.w %d5
	swap %d5
	move.b %d6,(%a0)+
	lsr.l #8,%d2
	move.l %d0,%a1
	addq.l #3,%d0
	addq.l #2,%a1
	addq.l #6,%d4
	move.b %d5,(%a0)
	move.l %d0,%a0
	moveq #24,%d0			| 253: four slots (A, B, C, F)
	move.b %d2,(%a1)
	move.b %d1,(%a0)
	cmp.l %d4,%d0
	jne .Lmu_216
.Lmu_225:
	tst.l %d3
	jeq .Lmu_217
	moveq #1,%d3			| 253: p5 (F) not drawn, inert: ATK is on LEVEL
	moveq #64,%d0
	clr.b %d2
	clr.b %d1
	move.b %d3,1074608919
	moveq #3,%d3
	move.b %d0,1074608838
	moveq #40,%d0
	move.b %d3,1074608839
	moveq #20,%d3
	move.b %d0,1074608840
	clr.b %d0
	move.b %d3,1074608841
	clr.b %d3
	move.b %d3,1074608790
	move.b %d2,1074608791
	move.b %d1,1074608792
	move.b %d0,1074608793
.Lmu_209:
	movem.l (%sp),#7292
	lea (32,%sp),%sp
	rts
.Lmu_220:
	clr.b %d6
	move.l (%a4)+,%d0
	move.l %d0,%a0
	clr.b %d5
	clr.b %d2
	clr.b %d1
	move.l %d0,%a1
	addq.l #3,%d0
	addq.l #2,%a1
	addq.l #4,%a2
	addq.l #6,%d4
	move.b %d6,(%a0)+
	move.b %d5,(%a0)
	move.l %d0,%a0
	moveq #24,%d0			| 253: four slots (A, B, C, F)
	move.b %d2,(%a1)
	move.b %d1,(%a0)
	cmp.l %d4,%d0
	jne .Lmu_216
	jra .Lmu_225
.Lmu_212:
	add.l #lab_stock,%d1
	move.l (%a3)+,%d2
	sub.l %d1,%d2
	move.l %d1,%a0
	addq.l #6,%d1
	jra .Lmu_214
.Lmu_219:
	clr.l %d0
	clr.l %d3
	jra .Lmu_210
.Lmu_217:
	moveq #-127,%d0
	moveq #64,%d3
	moveq #4,%d2
	moveq #117,%d1
	move.b %d0,1074608919
	moveq #3,%d0
	move.b %d3,1074608838
	moveq #43,%d3
	move.b %d0,1074608839
	moveq #-92,%d0
	move.b %d3,1074608840
	moveq #64,%d3
	move.b %d0,1074608841
	moveq #-8,%d0
	move.b %d3,1074608790
	move.b %d2,1074608791
	move.b %d1,1074608792
	move.b %d0,1074608793
	jra .Lmu_209
	.align	2
	.globl	mu_dsp_amp
mu_dsp_amp:
	move.l %d2,-(%sp)
	moveq #3,%d2
	move.l 1187521622,%a1
	move.b mu_pidx,%d0
	move.l 8(%sp),%d1
	move.l %d1,%a0
	add.l #-2147482864,%d1
	add.l #-2147483376,%a0
	and.l %d2,%d0
	move.l #6322,%d2
	muls.l %d2,%d0
	add.l %d0,%a1
	add.l #585122,%a1
.Lmu_228:
	move.b (%a1),%d0
	addq.l #1,%a1
	mvz.b %d0,%d0
	subq.l #5,%d0
	tst.l %d0
	jne .Lmu_227
	move.w #32512,%d0
	clr.w (%a0)
	move.w %d0,2(%a0)
	move.w %d0,4(%a0)
	move.w %d0,10(%a0)
.Lmu_227:
	lea (64,%a0),%a0
	cmp.l %a0,%d1
	jne .Lmu_228
	move.l (%sp)+,%d2
	rts
	.align	2
	.globl	mu_env_pre
mu_env_pre:
	lea (-12,%sp),%sp
	movem.l #28,(%sp)
	move.l 16(%sp),%d3
	move.l #168,%d0
	move.l %d3,%d2
	lsl.l #3,%d2
	muls.l %d3,%d0
	move.l %d0,%a0
	add.l #-2147464744,%a0
	move.b (%a0),%d0
	jeq .Lmu_233
	lea mu_env_st,%a0
	tst.b (%a0,%d2.l)
	jne .Lmu_239
	move.l %d3,-(%sp)
	jsr 1073768480
	addq.l #4,%sp
.Lmu_233:
	move.l #1176,%d1
	clr.l %d4
	muls.l %d3,%d1
	move.l %d2,%a1
	moveq #1,%d0
	add.l #mu_env_st,%a1
	lea mu_extra_voices,%a0
.Lmu_237:
	move.b (%a0,%d1.l),%d2
	jeq .Lmu_236
	tst.b (%a1,%d0.l)
	jne .Lmu_240
	clr.b %d2
	move.b %d2,(%a0,%d1.l)
.Lmu_236:
	addq.l #1,%d0
	add.l #168,%d1
	moveq #8,%d2
	cmp.l %d0,%d2
	jne .Lmu_237
.Lmu_251:
	tst.l %d4
	jeq .Lmu_250
.Lmu_232:
	movem.l (%sp),#28
	lea (12,%sp),%sp
	rts
.Lmu_250:
	lea mu_relpend,%a0
	tst.b (%a0,%d3.l)
	jeq .Lmu_232
	clr.b %d1
	move.l %d3,%d0
	add.l #296878293,%d0
	lsl.l #2,%d0
	moveq #64,%d2
	move.b %d1,(%a0,%d3.l)
	move.l %d0,%a0
	move.l (%a0),%d0
	or.l %d2,%d0
	movem.l (%sp),#28
	move.l %d0,(%a0)
	lea (12,%sp),%sp
	rts
.Lmu_239:
	move.l #1176,%d1
	moveq #1,%d4
	move.l %d2,%a1
	moveq #1,%d0
	muls.l %d3,%d1
	add.l #mu_env_st,%a1
	lea mu_extra_voices,%a0
	jra .Lmu_237
.Lmu_240:
	moveq #1,%d4
	addq.l #1,%d0
	add.l #168,%d1
	moveq #8,%d2
	cmp.l %d0,%d2
	jne .Lmu_237
	jra .Lmu_251
mu_pc0:
	.string	"\t\013"
	.ascii	"\002\004\005\007"
	.globl	mu_amp_shown
mu_amp_shown:
	.fill	1,1,0
	.align	2
fmt_stock:
	.long	0			| 253: slot 0 (ATK's: the default)
	.long	1073984464
	.long	1073984520
	.long	1073984644
	.align	2
fmt_at:
	.long	1074608722		| 253: slot 0
	.long	1074608726
	.long	1074608730
	.long	1074608742
	.align	2
lab_at:
	.long	1074608542		| 253: slot 0
	.long	1074608548
	.long	1074608554
	.long	1074608572
lab_stock:
	.string	"ATK"
	.fill	2,1,0
	.string	"HOLD"
	.fill	1,1,0
	.string	"REL"
	.fill	2,1,0
	.string	"XVOL"
	.fill	1,1,0
lab_multi:			| 253: A DEC, B SUS, C REL, F blank (ATK on LEVEL)
	.string	"DEC"
	.fill	2,1,0
	.string	"SUS"
	.fill	2,1,0
	.string	"REL"
	.fill	2,1,0
	.fill	6,1,0
	.globl	mu_env_fast
mu_env_fast:
	.fill	64,1,0
	.globl	mu_env_note
mu_env_note:
	.fill	64,1,0
	.globl	mu_env_st
mu_env_st:
	.fill	64,1,0
	.globl	mu_env_lvl
	.align	2
mu_env_lvl:
	.fill	256,1,0
	.balign 1
mu_dbuf:
	.fill 24,1,0
	.balign 1
mu_mptch:
	.fill 1024,1,0
	.balign 1
mu_mslot:
	.fill 1024,1,0
	.balign 1
mu_moct:
	.fill 1024,1,0
	.balign 1
mu_nfile:
	.fill 8,1,0
	.balign 1
mu_cname:
	.fill 192,1,0
	.balign 1
mu_croot:
	.fill 8,1,0
	.balign 1
mu_cms:
	.fill 8,1,0
mu_cs:
	.ascii	"\377\377\377\377\377\377\377\377"
	.globl	mu_do
mu_do:
	.fill	1,1,0
	.globl	mu_dt
mu_dt:
	.byte	-1
	.globl	mu_ds
mu_ds:
	.byte	-1
	.globl	mu_dk
mu_dk:
	.byte	-1
	.globl	mu_preps
	.align	2
mu_preps:
	.fill	4,1,0
	.globl	mu_ms_calls
	.align	2
mu_ms_calls:
	.fill	4,1,0
        .balign 4
mu_dbg_rec:
        .zero   12*344                      | 12 x {record before (168), frames, voice, record after (168)}
| objcopy omits trailing all-zero bytes: end on a nonzero word.
        .balign 4
        .long   0x4d554c54                  | "MULT"
