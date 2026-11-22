# MULTI

A multisampler on one audio track: eight voices, each playing its own sample at its own pitch, with
no timestretch. Forked from repeat98's POLY MACHINE (four voices; source pinned in
`modules/poly-machine/upstream`).

## Set up

1. Load the multisample into FLEX slots in a row, one note a file, named with the note:
   `MELLO C2.wav`, `MELLO C#2.wav` ... (C3 = MIDI 48; `#`, `s` or `b` for sharps and flats). The note
   must not follow another letter (`MELLO C3`, `MELLO_C3`, `M-C3` work; `TONEC3` doesn't).
2. On the audio track: **FUNC + SRC**, the machine list's sixth row **MULTI**, **YES**. Pick any file
   of the set as its sample.

## Play

- **MIDI ROUTING:** route a MIDI track to it (NOTE SETUP, MODE **ALL** for one MULTI track; **LINK**
  fills one MULTI track's eight voices, then the next routed track).
- **CHROMATIC keys** on the track, at stock's pitches: trig 1 is an octave below the chosen file's
  note (at it after FUNC + RIGHT), and each key picks its nearest file.
- **MIDI IN** on the track's channel (AUDIO NOTE IN on): notes 72-96, stock's map.

Each note plays the file with the nearest note among the slots around the track's sample that share
its name, pitched with a PTCH lock (at most 12 semitones from it). A note that has its own file plays
it at its own speed, so the voice is copied straight into the mix (no interpolation): the cheaper
case, and the reason to sample every key.

Pitch modulation moves every voice that is sounding: an LFO on PTCH, or the PTCH knob turned while
notes ring, bends them all together, each keeping its interval to the others (OctaZach 233; before it,
only the newest note followed).

A new note takes a free voice, else one in its release, else (all eight held) the oldest (240). Every voice plays at -12 dB (238; -6 before) however many sound, so a note
keeps its level when others start; the mix clips (never wraps) past full scale. A track whose sample has no note in its name plays like POLY:
every voice its own pitch, the same sample.

## Limits

- FLEX only: the set lives in sample RAM (85.5 MB a project, shared).
- POLY's FUNC + LEFT / RIGHT octave walk is left out (SCALE QUANTIZER owns that hook): stock's two
  octaves.
- Not with POLY MACHINE, OCTA303 or SYNTH MACHINE in the same build.
- Measured under the emulator, not on a unit.

## ADSR (OctaZach 222)

Every note has its own envelope. On a MULTI track the AMP page reads **ATK DEC SUS / VOL BAL REL**:

| Knob | What it does |
|---|---|
| ATK | attack time: 0 instant, up to ~4.8 s (0.3 v² + 1 ms) |
| DEC | decay time from full down to SUS (same curve) |
| SUS | the level a held note stays at (0-127) |
| REL | release time after the key is let go (same curve). Stored in stock's XVOL slot; a MULTI track's DSP sees XVOL full |

A held key sustains; letting go releases that note alone. A new note never restarts the others. The same
note pressed again ends its old voice in ~2 ms (no two copies of one note). A note with no key (a
sequencer trig straight on the track) releases when its decay ends. The track's own DSP envelope is
held open on a MULTI track (ATK 0, HOLD and REL 127), so only the per-note envelopes shape the sound;
the release that ends the track's live-played state waits until the last note has faded.
Measured under the port: a held note rises over ATK, falls to SUS over DEC, holds, and fades over REL
(40/40/64/40: ~0.5 s rise, half level, ~0.5 s fade).

## Folders (OctaZach 234)

Put each multisample in its own folder under the Set's audio pool: `AUDIO/MULTI/<name>/`, one file a
note, named as above (`.wav` or `.aif`). One `AUDIO/MULTI` serves every project in the Set.

On a MULTI track's PLAYBACK page knob **E** is **SET**: its box shows the loaded folder's first four
characters, with a small arrow under it (push the knob). Turning E (or F, blank) does nothing; MULTI
has no use for RTRG / RTIM.

- **Push E**: the MULTI window (OctaZach 237), the whole screen.

### The MULTI window

**MULTI SETS** -- the sets in `AUDIO/MULTI`, full names, seven rows (a scroll bar past seven); `>`
marks the loaded one; `T1 n/N` in the title.

| Key | What it does |
|---|---|
| UP / DOWN (or any knob) | Move the cursor. |
| YES | Load the set: playback stops, the track's notes are cut, and the set's files load one at a time into a row of FLEX slots (the old set's row when the new one fits there, else the first row of free slots); the track's sample becomes the row's first file. A preset named **DEFAULT** in the set loads with it (242). |
| FUNC + YES, then YES | Clear every FLEX slot holding the set's files (238). NO keeps them. |
| RIGHT | The set's presets. |
| NO | Close. |

**A set's presets** -- `AUDIO/MULTI/<set>/PRESETS/<name>.TXT`, so they move with the set and load the
same in any project. A preset is the track's whole sound but the samples: PLAYBACK, LFO, AMP, FX1 and
FX2, both pages of each (SETUP), the FX types and the LFO design. `>` marks the preset the track's
values match (NO PRESET when none does).

| Key | What it does |
|---|---|
| YES | Load the preset (and the set, when another is loaded). It is written into the Part, so SAVE PROJECT keeps it. |
| FUNC + YES | Save the track's values: the name editor opens on the preset's name (or the next free PRESET n); YES writes it. |
| LEFT | Back to the sets. |
| NO | Close. |

The window's messages (LOADING n/N, PRESET SAVED ...) show in its bottom line.

Limits: 64 sets, 128 files a set, 48 presets a set, names up to 32 characters; FLEX slots 1-128 only.

## Fixes since (OctaZach 238-243)

- **238** Every voice at -12 dB (was -6): chords of five loud notes clipped inside the track before AMP VOL.
- **239** A Part apply (project load, Part reload, a preset) no longer turns MULTI into one loud voice:
  the Part's TSTR reached the live lanes and MULTI fell back to the stock render. TSTR is forced OFF.
- **240** A new note takes a free voice, else one in its release, else the oldest; a melody no longer
  cuts a held chord.
- **241** REL survives SAVE PROJECT: stock sets every track's XVOL (MULTI's REL) to 127 when a bank loads.
- **243** The PLAYBACK knobs edit the values MULTI plays (they wrote machine 5's slot, the next track's
  STATIC values), and a note's pitch adds the PTCH knob. REL 0-127 reads as 2-127 (237).
