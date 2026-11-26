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
- **MIDI IN** on the track's channel (AUDIO NOTE IN on): notes 72-96, stock's map.

Each note plays the file with the nearest note among the slots around the track's sample that share
its name, pitched with a PTCH lock (at most 12 semitones from it). A note that has its own file plays
it at its own speed, so the voice is copied straight into the mix (no interpolation): the cheaper
case, and the reason to sample every key. A track whose sample has no note in its name plays like
POLY: every voice its own pitch, the same sample.

**Pitch modulation** moves every voice that is sounding: an LFO on PTCH, or the PTCH knob turned
while notes ring, bends them all together, each keeping its interval to the others.

**Voices.** A new note takes a free voice. With none free it takes the quietest one, a voice in its
release before a held one. Every voice plays at -12 dB however many sound, so a note keeps its level
when others start; the mix clips (never wraps) past full scale. A note that takes a sounding voice
doesn't click: the jump is faded out of the track's mix over about 3 ms.

## The pages

A MULTI track keeps FLEX's pages, with the controls it has no use for left blank.

| Page | What a MULTI track shows |
|---|---|
| PLAYBACK | PTCH, STRT, RATE. **E is SET**: the loaded set's first four characters; push it for the MULTI window. LEN, RTRG and RTIM are blank. |
| PLAYBACK SETUP | LOOP only. SLIC, LEN, RATE, TSTR and TSNS are blank and held at their defaults (whole sample, pitch by PTCH, no timestretch). |
| AMP | The per-note envelope: **ATK** (the LEVEL knob), **DEC SUS REL** (A B C), **VOL BAL** (D E). F reads CPU, MULTI's share of the unit's time. |
| AMP SETUP | Blank. |
| FX1 | With FILTER picked: [MULTIFILTER](#multifilter). |

### ADSR

Every note has its own envelope, set on the AMP page.

| Knob | What it does |
|---|---|
| LEVEL: ATK | Attack time: 0 instant, up to about 4.8 s. |
| A: DEC | Decay time from full down to SUS. |
| B: SUS | The level a held note stays at (0-127). |
| C: REL | Release time after the key is let go (2-127). |

A held key sustains; letting go releases that note alone. A new note never restarts the others. The
same note pressed again fades its old voice out (no two copies of one note). A note with no key (a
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
| A | DEC | VEL: velocity added to ENV (every note counts as full velocity for now) |
| B | SUS | HPQ: the highpass's resonance |
| C | REL | LPQ: the lowpass's resonance |
| D | BASE: the highpass. Click D for HPQ. | HP slope: 12 or 24 dB |
| E | WDTH: the lowpass sits at BASE + WDTH. Click E for LPQ. | LP slope: 12 or 24 dB |
| F | ENV: how far the envelope moves the band, either way (centre: none) | KEYT: key tracking, 0-200 % around C4 (64 is about 100 %) |

- The band runs from 20 Hz to 20 kHz. A side at its end of the range is skipped and costs nothing.
- A click on D or E (push and let go, no turn) swaps the knob to that side's resonance until it is
  clicked again; an arrow under the knob marks it.
- The filter is mono: a stereo sample is summed before it.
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

## CPU load

MULTI renders its voices on the Octatrack's main processor, beside the sequencer and the screen.
A load guard keeps it from stalling the audio:

- The load is MULTI's render time over all MULTI tracks, in % of an audio block.
- Past about 40 %, once four voices sound, a new note takes the quietest sounding voice instead of
  a free one. Under four voices a note always gets a free one.
- Past about 44 %, voices in their release fade out.
- Past about 52 %, any voice but a track's first fades out, and a new note always takes the
  quietest voice.
- **!** in ATK's cell means the guard faded a voice in the last second.

The AMP page's F cell shows the load. It steps through CPU (the peak, in % of a block), TOT, PRI,
RND, INT, FLT, MIX, ENV (each part of the render, in tenths of a %) and VOI (the voices sounding).

What costs most: MULTIFILTER at 24 dB with both sides on, notes far from their file (they are
resampled), stereo samples, and long releases under fast playing.

## Limits

- FLEX only: the set lives in sample RAM (85.5 MB a project, shared).
- POLY's FUNC + LEFT / RIGHT octave walk is left out (SCALE QUANTIZER owns that hook): stock's two
  octaves.
- Not with POLY MACHINE, OCTA303 or SYNTH MACHINE in the same build.
- The SET box and the AMP and MULTIFILTER pages are drawn through STEP VIEW's page hook: build
  MULTI with [STEP VIEW](https://github.com/Slingdinger/octatrack-step-view) in the same remix.

## Source

| File | What |
|---|---|
| `multi.s` | The machine: POLY MACHINE's hooks with seven more voices, the fast path, the mix, the sample reader; `mu.c` compiled and appended. |
| `mu.c` | The multisample: name parsing, the per-track note to slot / PTCH map (built outside the audio path), MIDI ROUTING's entry. |
| `mf.c`, `mf.s`, `mf_generate.py` | The MULTI window, the pages' drawing and knobs, sets, presets and loading. |
| `mflt.c`, `mflt.s`, `mflt_generate.py` | MULTIFILTER and the load guard. |
| `manifest.py` | The octabam module declaration. |

`mf.c` and `mflt.c` are compiled into their `.s` by the `_generate.py` beside them. Edit the `.c`,
regenerate.
