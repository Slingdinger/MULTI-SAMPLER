# VOICE LINK

The DSP half of MULTI's filter on tracks 1-4. MULTI sends its voices to the DSP before their filter
and gain; the DSP filters each one and adds it to the track before the amp stage. That takes the
filter's work off the Octatrack's main processor, so more voices fit.

- **Host command $12** (`vl_in`): a block of voices from the main processor into the DSP's Y memory
  (`y:$800`, `y:$a00`, two halves). Each voice is a slot: its frames, its flags and its gain.
- **Host command $13** (`vl_out`): the block back out, for tests.
- **`vl_mix`**, after payload B's voice engine and before its amp stage: each slot filtered with its
  coefficients (kept by the DSP, `y:$b60`, sent only when they change) and added to its track.

It runs on payload B, so it serves tracks 1-4. With MULTIFILTER fully open MULTI doesn't use it: the
voices are mixed on the main processor as before. One MULTI track uses it at a time.

MULTI turns it on at power-up (`vl_dsp` 1); build both modules together. `manifest.py` claims the DSP
memory it uses, so the build refuses a module that wants the same range.
