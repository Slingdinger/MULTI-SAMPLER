# MULTI-SAMPLER

A multisampler for the Octatrack MKI/MKII (OS 1.40C), built as two
[octabam](https://github.com/sambanks/octabam) modules:

- **[MULTI](multi/)** — a sixth machine beside STATIC, FLEX, THRU, NEIGHBOR and PICKUP. One audio
  track plays up to **eight voices**, each with its own sample, pitch, envelope and filter. A folder
  of files named by note (`CHOIR C3.wav`, `CHOIR C#3.wav` …) plays as one instrument: every note
  picks the file with the nearest note.
- **[MIDI ROUTING](midi-routing/)** — a routing map in a MIDI track's NOTE SETUP: which MIDI tracks
  play which audio tracks, saved with the project. It feeds MULTI (and plain FLEX / STATIC tracks).

> **Unofficial, and a work in progress.** A community project, not affiliated with or endorsed by
> Elektron. No Elektron code is in this repo: you build it into your own copy of the OS. It plays on
> its author's MKI and is still being tuned for CPU load; the newest changes are tested only in
> octabam's emulator. Back up your card first.

---

## Contents

- [Quick start](#quick-start)
- [How it plays](#how-it-plays)
- [The envelope: AMP](#the-envelope-amp)
- [The filter: MULTIFILTER](#the-filter-multifilter)
- [Sets and presets](#sets-and-presets)
- [CPU load](#cpu-load)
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

*A MULTI track's PLAYBACK page: `M` on its tab, PTCH, STRT and RATE, and **SET** on knob E with the
loaded set's name (CHOIR). Push E for the MULTI window.*

![The MULTI window](images/03-multi-sets.png)

*The MULTI window: the sets in `AUDIO/MULTI`. YES loads one into a row of FLEX slots.*

---

## How it plays

- **Eight voices a track.** A new note takes a free voice. With none free it takes the quietest
  one, a voice in its release before a held one, so a melody doesn't cut a held chord.
- **Each voice its own file.** The note picks the nearest-note file of the set and plays it with a
  PTCH lock (at most ±12 semitones from that file).
- **Cheap when every key is sampled.** A note with its own file plays at its own speed, so the voice
  is copied straight into the mix. Notes between files are resampled.
- **Mix:** every voice at -12 dB however many sound, so a note keeps its level as others join. The
  mix clips, never wraps, past full scale. A note that takes a sounding voice doesn't click.
- **Pitch modulation** (an LFO on PTCH, the PTCH knob) bends every sounding voice together.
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
| A: **DEC** | Decay time down to SUS. |
| B: **SUS** | The level a held note stays at. |
| C: **REL** | Release time after the key is let go. |
| D: **VOL**, E: **BAL** | As stock. |
| F: **CPU** | A readout: MULTI's load (see [CPU load](#cpu-load)). |

A track turned MULTI starts with ATK 0, DEC 0, SUS 127, REL 2.

---

## The filter: MULTIFILTER

Pick **FILTER** as a MULTI track's FX1 (the list calls it MULTIFILTER) and every voice gets its own
filter and filter envelope. A new note starts its own sweep and leaves the held notes' sweeps alone.

![MULTIFILTER](images/06-multifilter.png)

*FX1 on a MULTI track. The arrows under BASE and WDTH: click the knob for that side's resonance.*

![MULTIFILTER's SETUP page](images/07-multifilter-setup.png)

*Its SETUP page.*

| Knob | Main page | SETUP page |
|---|---|---|
| LEVEL | **ATK** of the filter envelope | |
| A | **DEC** | **VEL**: velocity added to ENV |
| B | **SUS** | **HPQ**: the highpass's resonance |
| C | **REL** | **LPQ**: the lowpass's resonance |
| D | **BASE**: the highpass. Click D for HPQ. | **HP** slope, 12 or 24 dB |
| E | **WDTH**: the lowpass sits at BASE + WDTH. Click E for LPQ. | **LP** slope, 12 or 24 dB |
| F | **ENV**: how far the envelope moves the band, up or down (centre: none) | **KEYT**: key tracking, 0-200 % |

The filter is mono (a stereo sample is summed before it). Its values are saved with the Part.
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

## CPU load

MULTI renders its voices on the Octatrack's main processor. A load guard keeps a heavy patch from
stalling the audio: four voices always play; past that, when the load is high, a new note takes the
quietest sounding voice instead of a free one, and at the limit voices fade out. **!** in ATK's cell
means the guard acted in the last second. The AMP page's F cell shows the load in %.

What costs most: MULTIFILTER at 24 dB with both sides on, notes far from their file, stereo samples,
and long releases under fast playing. The limits are in [multi/README.md](multi/README.md#cpu-load).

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

**MIDI IN:** a note from outside on a routed MIDI track's CHAN (or on the auto channel in MIDI mode,
for the active MIDI track) plays its audio tracks too, over the whole note range. Stock still passes
it on to MIDI OUT as before.

A new project starts with M1 → T1 … M8 → T8 and OUT BOTH (external gear still plays); untick a cell
to stop a route. A MIDI track needs a CHAN for its notes to play. Unrouted MIDI tracks are stock.

A note a MIDI track plays on an audio track takes that track's step locks: the nearest step back
with a trig or a lock.

---

## Adding it to your build

1. Copy `multi/` and `midi-routing/` into an octabam checkout's `modules/` folder.
2. Add [STEP VIEW](https://github.com/Slingdinger/octatrack-step-view) the same way. MULTI draws its
   SET box and its AMP and MULTIFILTER pages through STEP VIEW's page hook.
3. Add `"MULTI"` and `"MIDI ROUTING"` to your remix's `modules=(...)`.
4. Run `make modules` to check they don't clash with your other modules, then
   `make bus REMIX=<yours>`.

MULTI can't share a build with POLY MACHINE, OCTA303 or SYNTH MACHINE; MIDI ROUTING not with MIDI
LOOPBACK, MIDI FOLLOW, 303 FOLLOW or CHORD SPREAD.

| Path | What |
|---|---|
| `multi/multi.s` | The machine: POLY MACHINE's hooks with seven more voices, the fast path, the mix; `mu.c` compiled and appended. |
| `multi/mu.c` | The multisample: name parsing, the per-track note → slot / PTCH map, MIDI ROUTING's entry. |
| `multi/mf.c`, `mf.s`, `mf_generate.py` | The MULTI window, the pages, sets, presets and loading. |
| `multi/mflt.c`, `mflt.s`, `mflt_generate.py` | MULTIFILTER and the load guard. |
| `multi/manifest.py` | The octabam module declaration (hooks, pokes). |
| `midi-routing/rt.c`, `rt.s` | The router, the NOTE SETUP map and keys; `rt.c` compiled into `rt.s`. |
| `midi-routing/manifest.py`, `brain.lock` | Its declaration and its BRAIN settings (per project). |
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

---

## Credits

MULTI is a fork of **POLY MACHINE** by repeat98
([octamad, poly-machine 887a237](https://github.com/repeat98/octamad/tree/887a237686d39defb7b85f29359f1e29b9ff6241/modules/poly-machine),
MIT, see `LICENSE-POLY-MACHINE`). Built on **octabam** by Sam Banks and contributors (MIT). The
MIDI-track sender hook follows radiohagen's MIDI LOOPBACK. Changes and new code by Slingdinger.
