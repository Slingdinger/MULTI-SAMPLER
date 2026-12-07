# MULTI

A multisampler on one audio track: eight voices, each playing its own sample at its own pitch, with
no timestretch. Forked from repeat98's POLY MACHINE (four voices).

## Set up

1. Name each file with its note: `MELLO C2.wav`, `MELLO C#2.wav` ... (C3 = MIDI 48; `#`, `s` or `b`
   for sharps and flats). The note must not follow another letter (`MELLO C3`, `MELLO_C3`, `M-C3`
   work; `TONEC3` doesn't).
2. Put the files in their own folder on the card: `<Set>/AUDIO/MULTI/<set name>/`.
3. On the audio track: **FUNC + SRC**, the machine list's sixth row **MULTI**, **YES**.
4. On its PLAYBACK page push knob **E**, pick the set, **YES** (see [Sets and presets](#sets-and-presets)).

You can also load the files into FLEX slots in a row yourself and pick any of them as the track's
sample.

## Play

- **MIDI ROUTING:** route a MIDI track to it (NOTE SETUP, MODE **ALL** for one MULTI track; **LINK**
  fills one MULTI track's eight voices, then the next routed track).
- **CHROMATIC keys** on the track, at stock's pitches: trig 1 is an octave below the chosen file's
  note (at it after FUNC + RIGHT), and each key picks its nearest file.
- **MIDI IN** on the track's channel (AUDIO NOTE IN on): notes 72-96, stock's map. Through MIDI
  ROUTING's IN, the whole note range, with velocity and the sustain pedal (CC 64).

Each note plays the file with the nearest note among the slots around the track's sample that share
its name, pitched with a PTCH lock (at most 12 semitones from it). Past 12 semitones the whole
octaves go to the voice's octave shift and the rest to the lock, so every MIDI note 0-127 plays in
tune, up to the voice's speed limit (about four times the sample's rate): from two octaves above a
file a note drops an octave at a time. The map is built again whenever the count of FLEX slots
holding a file changes, so notes during a project's load at power-up don't leave a range on the
wrong files. A note that has its own file plays
it at its own speed, so the voice is copied straight into the mix (no interpolation): the cheaper
case, and the reason to sample every key. A track whose sample has no note in its name plays like
POLY: every voice its own pitch, the same sample.

**Pitch modulation** moves every voice that is sounding: an LFO on PTCH, or the PTCH knob turned
while notes ring, bends them all together, each keeping its interval to the others.

**Voices.** A new note takes a free voice. With none free the quietest one, a voice in its release
before a held one, fades in a few milliseconds and the note starts as it ends. VOICES on PERF sets
fewer than eight. Every voice plays at -12 dB however many sound, so a note keeps its level
when others start; the mix clips (never wraps) past full scale. A note that takes a sounding voice
doesn't click: the jump is faded out of the track's mix over about 3 ms.

Each voice is resampled at its own pitch and the track runs at 1.0, so a chord under a high note
costs each voice only its own ratio. A mono sample is interpolated, gained and mixed once (the
stereo loops would do it twice).

## The pages

A MULTI track keeps FLEX's pages, with the controls it has no use for left blank.

| Page | What a MULTI track shows |
|---|---|
| PLAYBACK | PTCH, STRT, RATE. **C is PERF**: push it for the [playing settings](#perf). **E is SET**: push it for the MULTI window. LEN, RTRG and RTIM are blank. |
| PLAYBACK SETUP | LOOP only (AUTO follows the file's own loop setting). SLIC, LEN, RATE, TSTR and TSNS are blank and held at their defaults (whole sample, pitch by PTCH, no timestretch). |
| AMP | The per-note envelope: **ATK** (the LEVEL knob), **DEC SUS REL** (A B C), **VOL BAL** (D E). F is blank. |
| AMP SETUP | Blank. |
| FX1 | With FILTER picked: [MULTIFILTER](#multifilter). |

### ADSR

Every note has its own envelope, set on the AMP page.

| Knob | What it does |
|---|---|
| LEVEL: ATK | Attack time: 0 instant, up to about 4.8 s. |
| A: DEC | How fast a held note fades from full down to SUS, at a steady rate in dB: 60 dB in 0.6 s at 32, 3 s at 64, 13 s at 100, 40 s at 127. 0 is no decay stage. DEC TRACK on [PERF](#perf) sets how far a note's pitch changes the rate. |
| B: SUS | The level a held note stays at (0-127). |
| C: REL | Release time after the key is let go (2-127). |

A held key sustains; letting go releases that note alone. A new note never restarts the others. The
same note pressed again ends its old voice in about 2 ms (no two copies of one note). A note with no key (a
sequencer trig straight on the track) releases when its decay ends. A track turned MULTI starts with
ATK 0, DEC 0, SUS 127, REL 2. On the AMP page the LEVEL knob is ATK; the track's level is LEVEL on
the other pages.

### MULTIFILTER

On a MULTI track whose FX1 is FILTER (the FX1 list reads **MULTIFILTER**), every voice has its own
filter and its own filter envelope. A new note starts its own sweep and leaves the held notes'
sweeps alone.

| Knob | Main page | SETUP page |
|---|---|---|
| LEVEL | ATK | |
| A | DEC | HP slope: 12 or 24 dB |
| B | SUS | LP slope: 12 or 24 dB |
| C | REL | KEYT: key tracking, 0-200 % around C4 (64 is about 100 %) |
| D | BASE: the highpass. Click D for HPQ. | HPQ: the highpass's resonance |
| E | WDTH: the lowpass sits at BASE + WDTH. Click E for LPQ. | LPQ: the lowpass's resonance |
| F | ENV: how far the envelope moves the band, either way (centre: none). | The ENV switch: BOTH, BASE or WDTH |

- The band runs from 20 Hz to 20 kHz. A side at its end of the range is skipped and costs nothing.
- A click on D or E (push and let go, no turn) swaps the knob to that side's resonance until it is
  clicked again; an arrow under the knob marks it.
- The ENV switch is what ENV moves: **BOTH** slides the whole band, **BASE** moves only the highpass
  edge (up to the lowpass edge at most), **WDTH** only the lowpass edge (down to the highpass edge at
  most). A preset carries it.
- How far a note's velocity opens the envelope is FILT VEL on [PERF](#perf).

- The filter is mono: a stereo sample is summed before it.
- **One filter for the track.** With ENV at its centre (64) and KEYT 0 every voice's filter is the
  same one, so the voices are mixed as with no filter and the track's mix is filtered once
  (`mflt_mix`): the filter costs one voice's whatever the voices, and it rings out after the last
  voice stops. ENV or KEYT off those values gives every voice its own filter again. `mu_onef` 0 keeps
  a filter a voice.
- **On the DSP (VOICE LINK).** On a MULTI track of tracks 1-4 with a filter a voice, every voice
  goes to a slot in the DSP's Y memory before its filter and gain (host command $12, payload B); the
  DSP filters each slot and adds it to the track's block before the amp stage (`vl_mix`). A voice's
  coefficients are sent only when they change. With the band fully open, or one filter for the track,
  the voices are mixed on the ColdFire as before. One such track a frame; tracks 5-8 filter on the ColdFire. `vl_dsp` (1 at
  power-up) turns it off.
- The values are saved with the Part, and a MULTI preset carries them.

Without FILTER on FX1 the track's effects are shared by its voices as usual. Their envelopes start
when a note starts with no other note of the track sounding; a note played over ringing notes
doesn't restart them. Play detached to hear an FX envelope on each note.

## Sets and presets

Keep each multisample in its own folder under the Set's audio pool: `AUDIO/MULTI/<name>/`, one file
a note (`.wav` or `.aif`). One `AUDIO/MULTI` serves every project in the Set.

Push **E** on a MULTI track's PLAYBACK page: the MULTI window, the whole screen.

**MULTI SETS** lists the sets, seven rows with a scroll bar; `>` marks the loaded one.

| Key | What it does |
|---|---|
| UP / DOWN (or any knob) | Move the cursor. |
| YES | Load the set: playback stops, the track's notes are cut, and the set's files load one at a time into a row of FLEX slots (the old set's row when the new one fits there, else the first row of free slots). A preset named **DEFAULT** in the set loads with it. |
| FUNC + YES, then YES | Clear every FLEX slot holding the set's files. NO keeps them. |
| RIGHT | The set's presets. |
| YES / RIGHT on a `NAME/` row | Open that folder of sets; LEFT goes back up. Up to 4 folders deep. |
| NO | Close. |

**A set's presets** are files in `AUDIO/MULTI/<set>/PRESETS/<name>.TXT`, so they move with the set
and load the same in any project. A preset is the track's whole sound but the samples: PLAYBACK,
LFO, AMP, FX1 and FX2, both pages of each, the FX types and the LFO design. `>` marks the preset
the track's values match (NO PRESET when none does).

| Key | What it does |
|---|---|
| YES | Load the preset (and the set, when another is loaded). It is written into the Part, so SAVE PROJECT keeps it. |
| FUNC + YES | Save the track's values: the name editor opens on the preset's name (or the next free PRESET n); YES writes it. |
| LEFT | Back to the sets. |
| NO | Close. |

Limits: 64 sets, 128 files a set, 48 presets a set, names up to 32 characters; FLEX slots 1-128 only.

## Single cycles

A MULTI track whose sample is 4096 frames or shorter plays it as a single cycle: it loops and every
note is pitched from the cycle's own frequency, 44100 / its length in frames (a 600-frame cycle is
73.5 Hz, D2). No note is needed in the file name. MIDI notes play their own pitch (C3 = 48); the
CHROMATIC keys play C3 at key 12.

Loading a set whose folder holds one single cycle makes its octave copies first:
`<set>/CYCLES/CYC <note>.wav`, one per octave from C0 to about C8, each in tune and low-passed for
its octave. The copies load as a multisample, so every note plays the nearest copy, at most 6
semitones off: no aliasing and no octave drop at the top of the keyboard. They are made again at
each load.

A single cycle loaded by hand (not through the MULTI window) has no copies: its notes stop rising
about 1.5 octaves above the cycle's own pitch.

## PERF

Push **C** on the PLAYBACK page: one list, seven rows at a time. The arrows move the cursor, LEVEL
turns the value. NO closes; SRC, AMP, LFO, FX1 or FX2 close it and open their page.

- The top bar, `T1 MULTI | FILE | VOICES: 8 | LAYERS`: UP from the first row puts the cursor on it;
  LEFT / RIGHT move along it.
- **FILE**, YES: the setups in `AUDIO/MULTI/PERF`. YES loads one, FUNC + YES saves the track's AMP VEL,
  FILT VEL, VEL CURVE, VOICES and KEYTRACK (the name editor); `>` marks the one the track matches.
- **VOICES** 1-8: how many voices the track sounds at once. Past it the quietest voice past its attack
  fades in about 2 ms, never the newest note.
- **LAYERS**, YES: the LAYERS table.
- **AMP VEL** 0-127: how far a note's velocity sets its level (127: velocity 64 plays at -6 dB).
- **FILT VEL** 0-127: how far it sets MULTIFILTER's ENV amount (127: a soft note barely opens it).
- **VEL CURVE**: LIN, SOFT, HARD, FIXED (127).
- **FIXED VEL** OFF or 1-127: every note and trig plays at this velocity.
- **KEYTRACK** 0-127: MULTIFILTER's KEYT, the same value.
- **LAYERS** to **INPUT**: the loaded set's layer settings (below).
- **DEC TRACK** 0-127, the last row: how far a note's pitch sets its DEC fade. 0: every note fades at
  DEC's rate. 127: a note an octave above middle C fades twice as fast, an octave below half as fast.
  About 95 follows a Rhodes. Saved with the Part; not in FILE's setups.
- **KEY LEVEL** OFF or 0.5-12 dB an octave: the keys above C3 play quieter by this much an octave
  above it (1.5: C4 -1.5 dB, C5 -3 dB). C3, the notes below it and the trigs are unchanged. LEVEL
  steps a half dB. Saved with the set (`KEY LEVEL 1.5` in `MULTIWAV.TXT`); `-` with no set loaded.

Velocity comes from a MIDI track's notes through MIDI ROUTING; the panel's keys and the trigs play
full. The values down to KEYTRACK are saved with the Part.

## MULTIWAV: velocity layers

A set can hold up to eight velocity layers a note, in one file a note: the layers end to end, softest
first, each a slice of the file's `.ot`.

- A set whose files have two or more slices plays as layers; a set without slices plays as before.
- Velocity (through VEL CURVE) against the splits picks the layer; by default the splits are even. The
  panel's keys and the trigs play TRIG LAYER, the top one by default.
- Each voice keeps its own layer: a held soft note stays soft when a loud one starts.
- A note held past its layer's end stops there, unless the slice has a loop point: then, with the
  track's LOOP on AUTO, it goes round from the loop point, inside its own layer.
- Keep layered sets in a folder named **MULTIWAVS**. Its first row, **MULTI PREFERENCES/**, opens PERF
  at the layer rows.
- `../tools/pack_multiwav.py` packs a set; `../tools/loop_layers.py` adds loop points to one.

| Row | What it does |
|---|---|
| LAYERS | 1-8. With BOUNDS SLICES, at most the files' slice count; with EQUAL, at most 4. |
| BOUNDS | SLICES: each file's own `.ot` slices. EQUAL: each file cut into LAYERS equal parts. |
| MODE | VELOCITY: the velocity picks the layer. CYCLE: each note plays the next layer (round robins). |
| VELOCITY SPLITS | The velocity each layer above the first starts at. LEFT / RIGHT pick one; past five splits the row shows one at a time. YES opens the LAYERS table. |
| TRIG LAYER | The layer the panel's keys and the trigs play. |
| INPUT | A readout: the last note's velocity (after VEL CURVE) and the layer it played. |

A change is saved to `<set>/MULTIWAV.TXT` (LAYERS, BOUNDS, MODE, VELOCITY SPLITS, TRIG LAYER, LEVELS,
ORDER, MUTED, KEY LEVEL) when the window closes, and the file loads with the set. A set's presets carry the layer
settings too.

**The LAYERS table** (YES on VELOCITY SPLITS or on the top bar's LAYERS): eight columns, one per
layer, rows **VEL** (the velocity the layer starts at), **LVL** (-12 to +12 dB) and **SET** (where it
comes from). A layer the set does not use is an X with empty cells. The title shows each incoming
note's velocity and lights the layer it played.

- **AUDITION**: the table opens with the cursor on the layer numbers. There every note plays the
  cursor's layer; LEFT / RIGHT step through the layers.
- **SET** names a layer of a set beside the loaded one: `A3` is set A's third layer. The sets in the
  same folder whose files cover the same notes get letters by name. A layer of the loaded set plays at
  once (`ORDER` keeps it); a layer of another set is heard once YES builds the mix. The sets beside
  the loaded one are read from the card when the cursor first reaches the SET row (the buttons wait
  meanwhile), and kept while the track holds that set.
- **Mute**: on the layer numbers LEVEL turned left mutes the cursor's layer (an X; VEL, LVL and SET
  kept), right brings it back. A muted layer's notes play the nearest layer not muted, the softer
  first; MODE CYCLE skips it; the last layer playing is not muted. Saved as `MUTED` in `MULTIWAV.TXT`.
- RIGHT past the last layer adds one, up to 8.
- **YES: BUILD** writes `<set> MIX` beside the sets and loads it, each layer with its source's loop
  point. The footer offers it only when the table differs from the loaded set (a layer from another
  set, or the order changed); YES otherwise says NOTHING TO BUILD. The screen shows BUILDING n/N a
  note. The sets' files must share one format (rate, bits, channels).
- A voice keeps its own velocity and layer: LVL turned while a note sounds glides its level there,
  without a click.

The PERF window and the SET row are due a redesign.

## CPU load

MULTI renders its voices on the Octatrack's main processor, in the same 363 µs audio frame as the
sequencer and the OS's own work. A sounding voice takes about 3 % of a frame; a note's start costs
several times that in its one frame.

- **Pacing.** Every key goes through a queue (eight keys a track) and is started in a frame that was
  entered on time, so a chord's keys don't pile their costs into one frame. A key waits 24 frames at
  most.
- **Room for a note.** With MULTI's last block over 32 % of a frame (25 % while VOICE LINK filters
  the voices one by one), the track's quietest releasing voice fades before a waiting key starts;
  with none releasing, the quietest past its attack.
- **A note that needs a sounding voice** waits for it: the quietest fades over 12 blocks and the key
  starts when a voice is free.
- **The late-frame guard.** A frame entered more than 60 µs late fades a releasing voice, the quietest
  of all MULTI tracks; more than 85 µs late, the quietest sounding voice past its attack too.
- **The soft limit.** Past about 44 % of a block in MULTI's own work (50 % while VOICE LINK carries a
  track's filter), releasing voices fade over 50 ms, the quietest first.
- A key's velocity layer and its pitch (the file and PTCH, or a single cycle's octave copy) are worked
  out when the key is pressed, in the MIDI task, and taken by the frame that starts the note.

What costs most: MULTIFILTER with ENV or KEYT on (a filter a voice), at 24 dB with both sides on, notes far from their file (they are
resampled), stereo samples, and long releases under fast playing.

## Limits

- FLEX only: the set lives in sample RAM (85.5 MB a project, shared; about 57 MB free for samples).
- POLY's FUNC + LEFT / RIGHT octave walk is left out (SCALE QUANTIZER owns that hook): stock's two
  octaves.
- Not with POLY MACHINE, OCTA303, SYNTH MACHINE or DRUMMER in the same build.
- The SET box and the AMP and MULTIFILTER pages are drawn through STEP VIEW's page hook: build
  MULTI with [STEP VIEW](https://github.com/Slingdinger/octatrack-step-view) in the same remix.
- Build it with [VOICE LINK](../voicelink) too: tracks 1-4's filtering goes there by default.

## Source

| File | What |
|---|---|
| `multi.s` | The machine: POLY MACHINE's hooks with seven more voices, the fast path, the mix, the sample reader; `mu.c` compiled and appended. |
| `mu.c` | The multisample: name parsing, the per-track note to slot / PTCH map (built outside the audio path), MIDI ROUTING's entry. |
| `mf.c`, `mf.s`, `mf_generate.py` | The MULTI window, the pages' drawing and knobs, sets, presets and loading. |
| `mflt.c`, `mflt.s`, `mflt_generate.py` | MULTIFILTER, the load guard and the VOICE LINK slots it writes. |
| `../voicelink/voicelink.asm` | VOICE LINK's DSP code: the block's receive, each slot's filter and gain, the mix into the track. |
| `manifest.py` | The octabam module declaration. |

`mf.c` and `mflt.c` are compiled into their `.s` by the `_generate.py` beside them. Edit the `.c`,
regenerate.
