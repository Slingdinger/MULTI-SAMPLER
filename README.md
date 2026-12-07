# MULTI-SAMPLER

A multisampler for the Octatrack MKI/MKII (OS 1.40C), built as two
[octabam](https://github.com/sambanks/octabam) modules:

- **[MULTI](multi/)** — a sixth machine beside STATIC, FLEX, THRU, NEIGHBOR and PICKUP. One audio
  track plays up to **eight voices**, each with its own sample, pitch, envelope and filter. A folder
  of files named by note (`CHOIR C3.wav`, `CHOIR C#3.wav` …) plays as one instrument: every note
  picks the file with the nearest note.
- **[MIDI ROUTING](midi-routing/)** — a routing map in a MIDI track's NOTE SETUP: which MIDI tracks
  play which audio tracks, saved with the project. It feeds MULTI (and plain FLEX / STATIC tracks).
- **[VOICE LINK](voicelink/)** — a small DSP module. On tracks 1-4 it takes MULTIFILTER's work off the
  main processor: the voices' filters and gains run on the DSP, so more voices fit.

> **Unofficial, and a work in progress.** A community project, not affiliated with or endorsed by
> Elektron. No Elektron code is in this repo: you build it into your own copy of the OS. It plays on
> its author's MKI and is still being tuned for CPU load; the newest changes are tested only in
> octabam's emulator. The PERF window and the LAYERS table's SET row are due a redesign and will
> change. See [Known issues](#known-issues). Back up your card first.

---

## Contents

- [Quick start](#quick-start)
- [How it plays](#how-it-plays)
- [The envelope: AMP](#the-envelope-amp)
- [The filter: MULTIFILTER](#the-filter-multifilter)
- [Sets and presets](#sets-and-presets)
- [MULTIWAV: velocity layers](#multiwav-velocity-layers)
- [Loops](#loops)
- [Playing settings: PERF](#playing-settings-perf)
- [Set requirements](#set-requirements)
- [CPU load](#cpu-load)
- [Known issues](#known-issues)
- [MIDI ROUTING](#midi-routing)
- [Adding it to your build](#adding-it-to-your-build)
- [History](#history)
- [Credits](#credits)

---

## Quick start

| Step | Where | What |
|---|---|---|
| 1 | Your computer | Name each file with its note: `CHOIR A#2.wav`. The note must stand on its own: `CHOIR C3`, `CHOIR_C3`, `CHOIR-C#3` work; `CHOIRC3` doesn't. C3 = MIDI 48. |
| 2 | Card | Put the files in their own folder: `<Set>/AUDIO/MULTI/<set name>/`. |
| 3 | Audio track, **FUNC + SRC** | Pick **MULTI**, YES. |
| 4 | Its PLAYBACK page | Push knob **E**, pick the set, YES. |
| 5 | MIDI track, **FUNC + SRC** | In NOTE SETUP's map, arrows to the audio track's row, **YES**. **D: MODE ALL** for one MULTI track. |
| 6 | Play | The MIDI track's trigs, CHROMATIC keys, an external keyboard on the MIDI track's CHAN — or the audio track's own CHROMATIC keys. |

![The machine list with MULTI](images/01-machine-list.png)

*PLAYBACK SETUP: MULTI is the sixth machine.*

![A MULTI track](images/02-playback-multi.png)

*A MULTI track's PLAYBACK page: `M` on its tab, PTCH, STRT and RATE, **PERF** on knob C and **SET** on
knob E. Push E for the sets, push C for the [playing settings](#playing-settings-perf).*

![The MULTI window](images/03-multi-sets.png)

*The MULTI window: the sets in `AUDIO/MULTI`. YES loads one into a row of FLEX slots.*

---

## How it plays

- **Eight voices a track.** A new note takes a free voice. With none free the quietest one fades
  in a few milliseconds and the note starts as it ends, a voice in its release before a held one, so
  a melody doesn't cut a held chord. VOICES on [PERF](#playing-settings-perf) sets fewer, down to 1.
- **Each voice its own file.** The note picks the nearest-note file of the set and plays it with a
  PTCH lock, at most ±12 semitones from that file.
- **The whole keyboard.** A note further than 12 semitones from every file plays the nearest file
  whole octaves up or down, then the rest by PTCH, so it stays in tune. A voice reads its sample at
  most about four times as fast, so from two octaves above a file the note drops an octave at a
  time: in tune, but low. Sample every octave or so to play the whole range.
- **Each voice its own speed.** A chord under a high note costs each voice only its own pitch.
- **Cheap when every key is sampled.** A note with its own file plays at its own speed, so the voice
  is copied straight into the mix. Notes between files are resampled.
- **Velocity.** Notes from a MIDI track carry their velocity: it can set a note's level, how far
  MULTIFILTER's envelope opens, and which [velocity layer](#multiwav-velocity-layers) plays
  ([PERF](#playing-settings-perf)). The panel's keys and the trigs play full.
- **Sustain pedal.** CC 64 on a routed MIDI track's channel holds its notes until the pedal is let up.
- **Loops.** A looped sample rings for as long as its key is held, and DEC fades it
  ([Loops](#loops)).
- **Mix:** every voice at -12 dB however many sound, so a note keeps its level as others join. The
  mix clips, never wraps, past full scale. A note that takes a sounding voice doesn't click.
- **Pitch modulation** (an LFO on PTCH, the PTCH knob) bends every sounding voice together.
- **After power-up.** The note map is built again as the set's files finish loading, so a note
  played while the project is still loading doesn't leave a key range on the wrong files.
- **Single cycles.** A sample of 4096 frames or less loops and is pitched from its own length, no
  note in its name needed. Loaded through the MULTI window it gets a band-limited copy for each
  octave, so it plays in tune over the whole keyboard without aliasing.
- **Stacking:** route a MIDI track to two MULTI tracks with MODE **LINK** and it fills one track's
  eight voices, then the next. A layer is another MULTI track with another set, ticked for the same
  MIDI track (MODE ALL).
- **Fewer controls.** A MULTI track has no slices, LEN, timestretch or retrig: those knobs are blank.
  PLAYBACK SETUP keeps LOOP; AMP SETUP is blank.

![PLAYBACK SETUP on a MULTI track](images/08-playback-setup.png)

*PLAYBACK SETUP on a MULTI track: LOOP only.*

Memory: the set loads once into FLEX RAM (85.5 MB a project, shared) however many voices or tracks
play it.

---

## The envelope: AMP

Every note has its own envelope. A held key sustains, letting go releases that note alone, and a new
note never restarts the others.

![The AMP page on a MULTI track](images/05-amp.png)

*A MULTI track's AMP page.*

| Knob | What it does |
|---|---|
| LEVEL: **ATK** | Attack time, 0 (instant) to about 4.8 s. On this page LEVEL is ATK; the track's level is LEVEL on the other pages. |
| A: **DEC** | How fast a held note fades down to SUS. The fade runs at a steady rate in dB, as a struck tine or string dies away: 60 dB in 0.6 s at 32, 3 s at 64, 13 s at 100, 40 s at 127. 0 is no decay stage. DEC TRACK on [PERF](#playing-settings-perf) makes high notes fade faster than low ones. |
| B: **SUS** | The level a held note stays at. |
| C: **REL** | Release time after the key is let go. |
| D: **VOL**, E: **BAL** | As stock. |
| F | Blank. |

A track turned MULTI starts with ATK 0, DEC 0, SUS 127, REL 2. For a looped piano or Rhodes set,
start from SUS 0 and DEC about 110: a held note then dies away over about 20 seconds. With DEC TRACK
about 95 the top notes die away sooner than the low ones, as the instrument's do.

---

## The filter: MULTIFILTER

Pick **FILTER** as a MULTI track's FX1 (the list calls it MULTIFILTER) and every voice gets its own
filter and filter envelope. A new note starts its own sweep and leaves the held notes' sweeps alone.

![MULTIFILTER](images/06-multifilter.png)

*FX1 on a MULTI track. The arrows under BASE and WDTH mean the knob can be clicked (pushed and let go
without a turn).*

| Knob | Main page | SETUP page |
|---|---|---|
| LEVEL | **ATK** of the filter envelope | |
| A | **DEC** | **HP** slope, 12 or 24 dB |
| B | **SUS** | **LP** slope, 12 or 24 dB |
| C | **REL** | **KEYT**: key tracking, 0-200 % around C4 (64 is about 100 %) |
| D | **BASE**: the highpass. Click D for HPQ. | **HPQ**: the highpass's resonance |
| E | **WDTH**: the lowpass sits at BASE + WDTH. Click E for LPQ. | **LPQ**: the lowpass's resonance |
| F | **ENV**: how far the envelope moves the band, up or down (centre: none). | **ENV** switch: what the envelope moves |

**Resonance on the main page.** Click D and the knob becomes **HPQ** until it is clicked again; E
the same for **LPQ**.

![D clicked: HPQ](images/06b-multifilter-hpq.png)

**What ENV moves** is the SETUP page's switch on F:

| Switch | The envelope moves |
|---|---|
| **BOTH** | Both edges: the whole band sweeps. |
| **BASE** | The highpass alone, up to the lowpass at most. |
| **WDTH** | The lowpass alone, down to the highpass at most. |

![MULTIFILTER's SETUP page](images/07-multifilter-setup.png)

*Its SETUP page: the slopes, KEYT, the two resonances and the ENV switch.*

- The band runs from 20 Hz to 20 kHz. A side at its end of the range is skipped and costs nothing.
- How far a note's velocity opens the envelope is FILT VEL on [PERF](#playing-settings-perf).
- The filter is mono: a stereo sample is summed before it.
- Its values are saved with the Part, and a MULTI preset carries them.
- **With ENV at its centre and KEYT 0 the track has one filter.** Every voice's filter would be the
  same one, so the voices are mixed first and the mix is filtered once: the filter costs the same for
  eight voices as for one. Turn ENV or KEYT and every voice has its own filter again.
- **On tracks 1-4 a filter per voice runs on the DSP** (VOICE LINK): each voice is sent there before
  its filter and gain, and the DSP filters and mixes them. That leaves the main processor free for more
  voices. With the filter fully open, or one filter for the track, nothing is sent. Tracks 5-8 filter
  on the main processor.

Details in [multi/README.md](multi/README.md#multifilter).

---

## Sets and presets

Push **E** on a MULTI track's PLAYBACK page for the MULTI window.

- **MULTI SETS** lists the folders in `AUDIO/MULTI`. **YES** loads one, **FUNC + YES** clears its
  slots, **RIGHT** shows its presets. A folder of sets reads `NAME/`; YES opens it.
- **A preset** (`<set>/PRESETS/<name>.TXT`) is the track's five pages, their SETUP pages, the FX
  types and the LFO design. **YES** loads it, **FUNC + YES** saves one. A preset named DEFAULT loads
  with its set.

![A set's presets](images/04-presets.png)

*A set's presets. `>` marks the one the track's values match.*

Presets live beside the samples, so they load the same in any project. The full key list is in
[multi/README.md](multi/README.md#sets-and-presets).

---

## MULTIWAV: velocity layers

**What it does**
- Up to 8 velocity layers per note, one file per note.
- The layers are slices in the file's `.ot`, softest first.
- MODE **VELOCITY**: how hard a note is played picks its layer.
- MODE **CYCLE**: each note plays the next layer (round robins).
- Each voice keeps its layer: a held soft note stays soft when a loud one starts.
- A note held past its layer's end stops there, unless the layer [loops](#loops).
- A set without slices plays as a plain MULTI set.

**Where**
- Layered sets go in `AUDIO/MULTI/MULTIWAVS/`.
- MULTI PREFERENCES is pinned at the top of that folder and every folder under it. It opens
  [PERF](#playing-settings-perf) at the set's layer rows.

![A MULTIWAVS folder](images/10-multiwavs-folder.png)

*A MULTIWAVS folder: MULTI PREFERENCES at the top, a layered set loaded.*

**Making a set**
- [`tools/pack_multiwav.py`](tools/pack_multiwav.py) packs one wav per note and velocity into one wav
  and one `.ot` per note, with a `MULTIWAV.TXT` of splits halfway between the recorded velocities.

---

## Loops

A looped set sustains like the instrument and takes less memory: each layer needs only its attack and
a second or two of tone.

- Each layer's slice carries its own loop point in the `.ot`. A held note plays its layer to the end,
  then goes round from the loop point, and stays in its own layer.
- Leave the track's **LOOP** on **AUTO** (PLAYBACK SETUP): it follows the file's own loop setting.
- The loop holds a steady level. AMP's **DEC** fades it as the instrument would: SUS 0 and DEC about
  110 for a Rhodes.
- [`tools/loop_layers.py`](tools/loop_layers.py) makes a looped set from a packed one. It cuts every
  layer to about 2 s, puts the loop where the wave repeats best, takes each frequency band's own decay
  out of the loop (so the tone doesn't pulse at the loop's rate) and crossfades the wrap. A 15-note, 8-layer Rhodes went from 46 MB to 20 MB.
  `--loud-seconds` loops the loud layers later, once a hard strike's bite has died down, and `--settle`
  gives their loop the smoother tone the note reaches a little later still.
- A plain (unlayered) file loops by its own LOOP setting, as on a FLEX track.

---

## Playing settings: PERF

Push **C** (PERF) on a MULTI track's PLAYBACK page: how the keyboard plays the track, and the loaded
set's layers. One list, seven rows at a time. The arrows move the cursor and **LEVEL** turns the
value. **NO** closes it; SRC, AMP, LFO, FX1 or FX2 close it and open their page.

![PERF](images/11-multi-window.png)

**The top bar.** UP from the first row puts the cursor on it; LEFT / RIGHT move along it.
- **FILE**, YES: setups kept as files in `AUDIO/MULTI/PERF`. YES loads one, FUNC + YES saves the
  track's AMP VEL, FILT VEL, VEL CURVE, VOICES and KEYTRACK.
- **VOICES** 1-8: how many voices the track sounds at once. 1 is monophonic.
- **LAYERS**, YES: the LAYERS table.

**Playing**
- **AMP VEL** 0-127: how far a note's velocity sets its level.
- **FILT VEL** 0-127: how far it sets MULTIFILTER's ENV amount.
- **VEL CURVE**: LIN as played, SOFT (light playing reaches loud sooner), HARD (dig in), FIXED (127).
- **FIXED VEL** OFF or 1-127: every note and trig plays at this velocity. On a layered set it solos
  the layer that velocity picks.
- **KEYTRACK** 0-127: MULTIFILTER's KEYT, the same value.

These are saved with the Part.

**The set's layers**
- **LAYERS**: 1-8.
- **BOUNDS**: **SLICES** (the files' `.ot` slices) or **EQUAL** (each file cut into LAYERS equal parts,
  4 at most).
- **MODE**: VELOCITY or CYCLE.
- **VELOCITY SPLITS**: where each layer above the first starts. LEFT / RIGHT pick one. Past five splits
  the row shows one at a time (SPLIT n/N). YES opens the LAYERS table.
- **TRIG LAYER**: the layer the panel's keys and the trigs play.
- **INPUT**: a readout of the last note's velocity and the layer it played.

**DEC TRACK** 0-127, the last row: how far a note's pitch sets its DEC fade. At 0 every note fades at
DEC's rate. At 127 a note an octave above middle C fades twice as fast, an octave below half as fast.
About 95 follows a Rhodes. Saved with the Part.

**KEY LEVEL** OFF or 0.5-12 dB an octave: the keys above C3 play quieter, by this much an octave
above it. At 1.5 a note an octave up plays 1.5 dB down, two octaves up 3 dB. C3, the notes below it
and the trigs are unchanged. LEVEL steps it a half dB. Saved with the set.

![KEY LEVEL](images/12c-key-level.png)

*KEY LEVEL at 1.5 dB an octave.*

![The layer rows](images/12-layer-rows.png)

*The lower rows: a note at velocity 100 played layer 3.*

![Eight layers](images/12b-eight-layers.png)

*Eight layers: the splits one at a time.*

These are saved to `<set>/MULTIWAV.TXT` when the window closes, and load with the set. A set's presets
carry them too. With no file: as many layers as slices, even splits, the top layer for trigs.

### The LAYERS table

YES on the top bar's LAYERS, or on VELOCITY SPLITS.

![The top bar's LAYERS](images/13-bar-layers.png)

Eight columns, one per layer. **VEL** is the velocity the layer starts at, **LVL** its level (-12 to
+12 dB), **SET** where it comes from. A layer the set does not use is an X with empty cells. The arrows
move from cell to cell and LEVEL turns the cell. The title shows each incoming note's velocity and
lights the layer it played.

![The LAYERS table](images/14-layers-table.png)

*AUDITION: the cursor on layer 1, a note at velocity 120 lighting layer 4.*

- **AUDITION.** The table opens with the cursor on the layer numbers. There every note plays the
  cursor's layer, whatever its velocity. LEFT / RIGHT step through the layers to compare them.
- **SET** picks a layer from a set beside the loaded one: `B2` is set B's second layer. The sets in the
  same folder that cover the same notes get letters by name. A layer of the loaded set plays at once,
  so two of its layers can be swapped by ear.
- **Mute a layer:** on the layer numbers, LEVEL turned left mutes the cursor's layer (an X) and
  right brings it back. Its VEL, LVL and SET are kept. A muted layer's notes play the nearest layer
  that is not muted, the softer one first. MODE CYCLE skips it. The last layer playing can't be muted.
- RIGHT past the last layer adds one, up to 8.
- **YES: BUILD** writes `<set> MIX` beside the sets and loads it: each note's file the chosen layers
  end to end, its `.ot` with each layer's loop point, and a `MULTIWAV.TXT` with the table's splits and
  levels. The footer offers it only when a layer comes from another set or the order has changed. A
  build shows its progress, BUILDING n/N a note. The sets' files must share one format (rate, bits,
  channels).

![A muted layer](images/14b-layer-muted.png)

*Layer 3 muted: its notes play layer 2.*

![SET](images/15-layers-set.png)

*Layer 2 taken from set B.*

![Building](images/15b-building.png)

*BUILD, the fourth note of eight.*

![A built mix](images/16-layers-built.png)

*A four-layer mix, built and loaded.*

---

## Set requirements

**Format**
- WAV or AIFF at 44.1 kHz.
- 16- or 24-bit PCM, mono or stereo. No 32-bit float.

**RAM**
- About 57 MB free for samples per project, shared by all tracks.
- Files that don't fit fail to load.

**Folders**
- One folder per set under `AUDIO/MULTI/`. Layered sets go under `MULTIWAVS/`.
- At most 128 files per set; names up to 32 characters; folders up to 4 deep.
- Only the set's own files in its folder.

**Note names**
- Each file is named with its note, C3 = MIDI 48 (A3 = 220 Hz).
- The note can't follow another letter: `NAME C4` works.
- A note plays at most 12 semitones from its file.

**Layers**
- Up to 8 layers per note, in one file per note, softest first.
- Each layer is a slice in the `.ot` file beside the `.wav`. A slice's loop point is the layer's loop.
- Ordered by brightness and crunch, and levelled equal.
- No silence before the attack.
- Mixing sets on the unit needs the same notes in each set.

**Settings**
- `MULTIWAV.TXT` in the set's folder: LAYERS, BOUNDS, MODE, VELOCITY SPLITS, TRIG LAYER, LEVELS, ORDER,
  MUTED, KEY LEVEL.

---

## CPU load

MULTI reads and mixes its voices on the Octatrack's main processor, inside the same 363 µs audio frame
as the OS's own work. A sounding voice takes about 3 % of a frame, and a note's start costs several
times that in its one frame. About 12 voices fit in all today; eight on one track leave little room
when a note starts. Guards keep a heavy patch from stalling the audio:

- **A note waits for room.** When MULTI's last frame took over 32 % of it (25 % with a filter per voice
  on the DSP), the quietest releasing voice fades before a waiting key starts; with none releasing,
  the quietest held one.

- **Note starts are paced.** A chord's keys start in successive frames when the processor is behind,
  so their costs don't pile into one frame.
- **A note that needs a sounding voice waits for it.** The quietest voice fades in a few milliseconds
  and the note starts as it ends.
- **When frames start late,** a voice in its release fades early, the quietest first. Later still, the
  quietest held voice fades too.
- **Past about 44 % of a frame** in MULTI's own work (50 % with the filter on the DSP), release tails
  are shortened, the quietest first.

What costs most: MULTIFILTER with ENV or KEYT on (a filter per voice), at 24 dB with both sides on, notes far from their file, stereo samples,
and long releases under fast playing. Mono samples are cheapest: they are read and mixed once, not
twice. A note with its own file is copied straight into the mix, so a set sampled at every key is
cheaper than one sampled every third.

---

## Known issues

- **With a filter per voice, eight don't all ring.** MULTIFILTER's ENV or KEYT on, a new note over
  five or six ringing voices fades the quietest to make room. With ENV at its centre and KEYT 0, or
  no filter, eight ring together.
- **Fast playing over eight ringing voices can stall the audio** until a power-cycle. The guards fade
  voices early to prevent it; a shorter REL or fewer VOICES keeps clear of it.
- **A note from an external keyboard can hang.** Rare; cause unknown.
- **The first key after STOP can be silent.** The second plays.
- **An LFO aimed at FILTER moves the stock filter's values**, not MULTIFILTER's own knobs. LFO
  destinations for MULTIFILTER are planned.
- **The track's ARP at a high SPD plays one note** on a MULTI track.
- **One MULTI track at a time** gets the DSP filter, and only on tracks 1-4.
- **The LAYERS table's SET row holds the buttons** the first time the cursor reaches it, while it
  reads the sets beside the loaded one from the card: some seconds with a large set. BUILD holds them
  too. The sound carries on.
- **The PERF window and the LAYERS table's SET row** are due a redesign.
- **Not with DRUMMER** in the same build: both use the same hook.

---

## MIDI ROUTING

![MIDI ROUTING in NOTE SETUP](images/09-routing-map.png)

*NOTE SETUP: MIDI tracks across, audio tracks down. A new project: each MIDI track plays its own
audio track. D is MODE, F is OUT.*

| Control | What it does |
|---|---|
| Arrows | Move the cursor: its MIDI track's column inverted, its audio track's number boxed. |
| YES | Route / unroute that cell. With a CHAN / BANK / PROG / SBNK edit waiting, YES applies that instead (stock). |
| D: MODE | **LINK**: one note a track (a MULTI track counts as eight). **ALL**: every note on every routed track. |
| D pushed: IN | A small arrow under MODE marks it. **ON** (default): a keyboard on the MIDI track's CHAN plays its routed audio tracks, and stock's audio note-in ignores that channel. **OFF**: MIDI IN as stock. Push D again for MODE. |
| F: OUT | Where the routed notes also go: **OFF**, **DIN**, **USB**, **BOTH**. |
| Sustain pedal | CC 64 from MIDI IN on a routed MIDI track's CHAN holds its notes' ends until the pedal is let up. |

**MIDI IN:** a note from outside on a routed MIDI track's CHAN (or on the auto channel in MIDI mode,
for the active MIDI track) plays its audio tracks too, over the whole note range. Stock still passes
it on to MIDI OUT as before.

A new project starts with M1 → T1 … M8 → T8 and OUT BOTH (external gear still plays); untick a cell
to stop a route. A MIDI track needs a CHAN for its notes to play. Unrouted MIDI tracks are stock.

A note a MIDI track plays on an audio track takes that track's step locks: the nearest step back
with a trig or a lock.

---

## Adding it to your build

1. Copy `multi/`, `midi-routing/` and `voicelink/` into an octabam checkout's `modules/` folder.
2. Add [STEP VIEW](https://github.com/Slingdinger/octatrack-step-view) the same way. MULTI draws its
   SET box and its AMP and MULTIFILTER pages through STEP VIEW's page hook.
3. Add `"MULTI"`, `"MIDI ROUTING"` and `"VOICE LINK"` to your remix's `modules=(...)`. MULTI sends
   tracks 1-4's filtering to VOICE LINK by default, so it needs it in the build.
4. Run `make modules` to check they don't clash with your other modules, then
   `make bus REMIX=<yours>`.

MULTI can't share a build with POLY MACHINE, OCTA303, SYNTH MACHINE or DRUMMER; MIDI ROUTING not with MIDI
LOOPBACK, MIDI FOLLOW, 303 FOLLOW or CHORD SPREAD.

| Path | What |
|---|---|
| `multi/multi.s` | The machine: POLY MACHINE's hooks with seven more voices, the fast path, the mix; `mu.c` compiled and appended. |
| `multi/mu.c` | The multisample: name parsing, the per-track note → slot / PTCH map, MIDI ROUTING's entry. |
| `multi/mf.c`, `mf.s`, `mf_generate.py` | The MULTI window, the pages, sets, presets and loading. |
| `multi/mflt.c`, `mflt.s`, `mflt_generate.py` | MULTIFILTER and the load guard. |
| `multi/manifest.py` | The octabam module declaration (hooks, pokes). |
| `voicelink/voicelink.asm` | The DSP half: host commands $12 / $13 bring a block of voices into the DSP's Y memory; each voice is filtered and mixed into its track before the amp stage. |
| `voicelink/manifest.py` | Its declaration: payload B, the DSP memory it claims. |
| `midi-routing/rt.c`, `rt.s` | The router, the NOTE SETUP map and keys; `rt.c` compiled into `rt.s`. |
| `midi-routing/manifest.py`, `brain.lock` | Its declaration and its BRAIN settings (per project). |
| `tools/pack_multiwav.py`, `loop_layers.py` | Run on a computer (Python 3, numpy): pack velocity layers into a MULTIWAV set; add loop points to one. |
| `images/` | The screenshots on this page, from octabam's Octatrack emulator. |

Edit the `.c`, then regenerate its `.s` (`m68k-elf-gcc`; the flags are in each `_generate.py`).

---

## History

- **MIDI ROUTING** — the map, cursor, MODE and OUT; MIDI IN; audio step locks on routed notes.
- **MULTI, first builds** — eight voices, the fast path, the multisample map built outside the audio
  path.
- **ADSR, pitch modulation, clicks** — per-note envelopes; an LFO or the PTCH knob bends every
  sounding voice; no click when a note starts over ringing ones.
- **Sets and presets** — `AUDIO/MULTI` folders, the MULTI window, presets, DEFAULT, folders of sets.
- **Single cycles** — short samples pitched from their length, with band-limited octave copies.
- **Fewer controls** — LEN, slices, timestretch, retrig and AMP SETUP blank on a MULTI track; ATK on
  the LEVEL knob.
- **MULTIFILTER** — a filter and filter envelope per voice on FX1 FILTER, with its own page.
- **Load guard** — a voice cap at the note and fades at the limit, measured over all MULTI tracks;
  the CPU readout on the AMP page.
- **Speed** — MULTIFILTER does the same work in about a quarter fewer instructions, and MULTI reads
  its extra voices' samples itself where the stock renderer's per-call setup isn't needed.
- **Each voice its own speed** — the track runs at 1.0 and every voice is resampled at its own pitch;
  mono samples read once; MULTIFILTER's coefficients worked out only when a value changes; no click
  when a note starts with the filter filtering.
- **VOICE LINK** — tracks 1-4's voices filtered and mixed on the DSP.
- **The whole keyboard** — whole octaves past 12 semitones from a file; the note map rebuilt as files
  load after power-up.
- **What ENV moves** — both edges, the highpass alone or the lowpass alone.
- **MULTIWAV** — velocity layers in one file per note, up to 8; VELOCITY or CYCLE.
- **MULTI PREFERENCES** — the layer settings, pinned in MULTIWAVS folders and on PERF; the INPUT readout.
- **Pacing** — note starts spread over frames; a voice fades before a note takes it; the guard reads
  how late a frame starts.
- **PERF** — AMP VEL, FILT VEL, VEL CURVE, FIXED VEL, VOICES and KEYTRACK in one window with the set's
  layer rows; setups as files.
- **MULTIFILTER SETUP** — the slopes, KEYT, both resonances and the ENV switch (BOTH / BASE / WDTH).
- **The LAYERS table** — VEL, LVL and SET per layer, AUDITION, and BUILD for a mix of sets.
- **Sustain pedal** — CC 64 through MIDI ROUTING.
- **Cheaper note starts** — a key's velocity layer and pitch worked out when it is pressed, not in the
  audio frame that starts it.
- **Loops** — a loop point per layer; `loop_layers.py`.
- **DEC** — a steady rate in dB, up to 40 s, for instruments that die away.
- **DEC TRACK** — a note's pitch sets how fast its DEC fades.
- **One filter for the track** — with ENV at its centre and KEYT 0 the voices are mixed, then filtered
  once.
- **Room for eight** — a waiting note makes room at 32 % of a frame, not 25 %: eight voices ring
  together.
- **A mix keeps its loops** — BUILD carries each layer's loop point.
- **LVL without clicks** — a voice keeps the level and layer of its own note; a level changed under a
  sounding note glides there.
- **Mute a layer** — the LAYERS table always shows eight columns; a muted layer's notes play the
  nearest one.
- **BUILD only a change** — with its progress on the screen; the sets beside the loaded one read only
  when SET needs them.
- **KEY LEVEL** — the keys above C3 quieter by a set amount an octave.

---

## Credits

MULTI is a fork of **POLY MACHINE** by repeat98
([octamad, poly-machine 887a237](https://github.com/repeat98/octamad/tree/887a237686d39defb7b85f29359f1e29b9ff6241/modules/poly-machine),
MIT, see `LICENSE-POLY-MACHINE`). Built on **octabam** by Sam Banks and contributors (MIT). The
MIDI-track sender hook follows radiohagen's MIDI LOOPBACK. Changes and new code by Slingdinger.
