#!/usr/bin/env python3
"""Loop points for a MULTIWAV set: every layer cut to about SECONDS with a loop at its end, so a held note
rings on from the loop and the files are shorter.

    python3 loop_layers.py <set dir> <out dir> [--seconds 2.0] [--loop 0.5] [--preview NOTE]
                                               [--loud-seconds 4.3] [--loud-from 5] [--settle 1.5] [--settle-from 1]

In:  a packed set (<NAME> <note>.wav + .ot, its layers the .ot's slices; pack_multiwav.py / pack_eti.py).
Out: the same files, each layer [0, end) with a loop [start, end):
  - the loop is a whole number of the note's periods, its length and place picked where the wave repeats best;
  - inside the loop every third-octave band's own decay is taken out (each keeps the loop start's level), so the
    wrap has no step and the tone does not get duller along the loop and brighter again at the wrap (a pulse);
  - the loop's last quarter second (half the loop at most) is crossfaded into what came before its start;
  - a note that has died away before SECONDS (the top octaves) loops earlier, while it still has a tone;
  - --loud-seconds: the loud layers loop later, once a hard strike's bite has died down into the smoother tone
    it settles to (a loop holds the tone it is cut from): layers from --loud-from up step evenly from SECONDS
    to LOUD SECONDS at the top layer;
  - --settle S: on those layers the loop gets the tone the note would have S seconds later still: every band
    falls on at its own rate against the strongest band's (the level stays), brought in over the 1.5 s before
    the loop, so the bite goes on dying down to where the loop holds it. --settle-from N: from layer N up
    (default --loud-from; 1 settles every layer: a soft low note's tine overtones, which the loop would hold).
  - after each layer's end come 64 frames of its loop's start, outside the slice (a pitched note's reader can
    interpolate a frame or two past the end, and would play the next layer's silence there: a tick a wrap);
  The .ot carries each slice's loop point and the file's LOOP attribute ON (a track's LOOP AUTO then loops it).
--preview NOTE writes <out dir>/preview <NOTE> L<n>.wav instead: the layer as it was, a second of silence, then
  the looped layer held 10 s under a decay of the note's own rate (what the AMP page's DEC does on the unit)."""
import argparse, pathlib, struct, sys
import numpy as np
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from pack_multiwav import RATE, read_wav, write_wav

NOTES = "C C# D D# E F F# G G# A A# B".split()


def midi_of(name):                       # MULTI's names: C3 = 48
    n = name.split()[-1]
    pc = NOTES.index(n[:-1]); return 12 * (int(n[-1]) + 1) + pc


def read_ot(p):
    b = p.read_bytes(); n = struct.unpack(">I", b[826:830])[0]
    return [struct.unpack(">III", b[58 + 12 * i:70 + 12 * i]) for i in range(n)]


def ot_bytes(frames, slices, loop=True):
    """pack_multiwav's, with each slice's loop point and the file's loop mode"""
    tempo24 = 120 * 24
    bars100 = round(frames * tempo24 * 100 / (RATE * 60 * 4 * 24))
    d = bytearray(b"FORM\0\0\0\0DPS1SMPA\0\0\0\0")
    d += struct.pack(">HBIIIIIHBIII", 2, 1, tempo24, bars100, bars100, 0, 1 if loop else 0, 48, 0xFF, 0, frames, 0)
    for i in range(64):
        st, en, lp = slices[i] if i < len(slices) else (0, 0, 0)
        d += struct.pack(">III", st, en, lp)
    d += struct.pack(">I", len(slices))
    d += struct.pack(">H", sum(d[20:]) & 0xFFFF)
    assert len(d) == 832
    return bytes(d)


def envelope(y, win):
    """RMS over win samples, centred"""
    c = np.cumsum(np.concatenate([[0.0], y.astype(np.float64) ** 2]))
    h = win // 2
    i = np.arange(len(y)); lo = np.clip(i - h, 0, len(y)); hi = np.clip(i + h, 0, len(y))
    return np.sqrt((c[hi] - c[lo]) / np.maximum(hi - lo, 1))


def flatten_bands(y, s, e, f0, settle=0.0, lead=0):
    """the loop y[s:e] with each third-octave band's own decay taken out: a struck note's upper partials die away
    faster than its fundamental, so a loop levelled as a whole still gets duller along its length and brighter
    again at every wrap (a pulse at the loop's rate). Each band's level at the loop's end is brought to its
    level at the start by a gain rising along the loop, at most 18 dB up or 6 dB down.
    settle, lead: -> y[s - lead:e], each band down by what it would lose in SETTLE more seconds at its own rate
    over the strongest band's (24 dB at most), the loss coming in evenly (in dB) over the lead."""
    n = e - s; c0 = min(s, max(int(0.2 * RATE), lead)); c1 = min(len(y) - e, int(0.2 * RATE))
    x = y[s - c0:e + c1]; N = len(x)
    X = np.fft.rfft(x); f = np.fft.rfftfreq(N, 1 / RATE)
    lf = np.log2(np.maximum(f, 1.0))
    lo = np.log2(max(f0 * 0.75, 30.0)); nb = max(int((np.log2(RATE / 2) - lo) * 3), 1)
    pos = np.clip((lf - lo) * 3, 0, nb - 1)                      # a band index, fractional
    win = int(min(max(0.06 * RATE, 6 * RATE / f0), n // 3))
    t = np.arange(n) / RATE
    bands = []
    for b in range(nb):
        wgt = np.clip(1 - np.abs(pos - b), 0, 1)                 # triangles in log frequency: they sum to 1
        if not wgt.any(): continue
        xa = np.fft.irfft(X * wgt, N)[c0 - lead:c0 + n]; xb = xa[lead:]
        ra = np.sqrt((xb[:win] ** 2).mean()) + 1e-12; rb = np.sqrt((xb[-win:] ** 2).mean()) + 1e-12
        g = np.log(ra / rb) / ((n - win) / RATE)
        g = float(np.clip(g, np.log(10 ** (-6 / 20)) / t[-1], np.log(10 ** (18 / 20)) / t[-1]))
        bands.append((xa, g, ra))
    g0 = max(bands, key=lambda v: v[2])[1]                       # the strongest band's rate: the level's
    acc = np.zeros(lead + n); u = np.arange(lead) / max(lead, 1)
    for xa, g, _ in bands:
        a = min(max(g - g0, 0.0) * settle, np.log(10 ** (24 / 20)))
        acc[:lead] += xa[:lead] * np.exp(-a * u)
        acc[lead:] += xa[lead:] * np.exp(g * t - a)
    return acc


def loop_layer(y, f0, seconds, loop_s, xfade_s=0.08, xfade_long=0.25, settle=0.0):
    """y: one layer (float). -> (out, loop start, decay rate in nepers / s, match 0..1)"""
    per = RATE / f0
    env = envelope(y, max(int(4 * per), 256))
    ref = env[int(0.05 * RATE):int(0.3 * RATE)].max()
    # the loop's end: SECONDS, or earlier where the note is 30 dB under its early level (the top octaves)
    end_t = int(seconds * RATE)
    low = np.nonzero(env[int(0.3 * RATE):] < ref * 10 ** (-30 / 20))[0]
    if len(low): end_t = min(end_t, int(0.3 * RATE) + int(low[0]))
    end_t = max(end_t, int(0.45 * RATE))
    ll = min(int(loop_s * RATE), end_t // 2)
    xf = min(int(xfade_s * RATE), ll // 3)
    # the decay around the loop, a line through log(env)
    a0, a1 = max(end_t - 2 * ll, int(0.1 * RATE)), min(end_t + ll, len(y) - 1)
    t = np.arange(a0, a1); k = -np.polyfit(t / RATE, np.log(env[a0:a1] + 1e-9), 1)[0]
    k = max(k, 0.0)
    # the loop's start a loop's length before that; its end where the wave best repeats the start's (the note's
    # real period is not the name's: a few cents over 60 periods is many samples), within 1.5 periods either way
    best = None
    w = int(max(0.05 * RATE, 8 * per)); span = int(1.5 * per) + 2
    for s in (end_t - ll, end_t - ll - int(0.05 * RATE), end_t - ll + int(0.05 * RATE)):
        if s - xf < 0 or s + ll + span + w > len(y): continue
        p = y[s - xf:s + w].astype(np.float64)
        lo = s + ll - span
        seg = y[lo - xf:lo + 2 * span + w].astype(np.float64)
        cc = np.correlate(seg, p, "valid")
        c2 = np.cumsum(np.concatenate([[0.0], seg ** 2])); nrm = np.sqrt(c2[len(p):] - c2[:-len(p)])
        cc = cc / (nrm[:len(cc)] * np.linalg.norm(p) + 1e-12)
        j = int(cc.argmax())
        if best is None or cc[j] > best[0]: best = (float(cc[j]), s, lo + j)
    if best is None:
        raise SystemExit("a layer too short for its loop")
    c, s, e = best
    out = y[:e].astype(np.float64).copy()
    lead = min(int(1.5 * RATE), max(s - int(0.3 * RATE), 0)) if settle else 0
    out[s - lead:e] = flatten_bands(y.astype(np.float64), s, e, f0, settle, lead)   # every band's level held from the loop's start
    xf = min(int(xfade_long * RATE), (e - s) // 2, s)
    pre = out[s - xf:s].copy()                                   # what the wrap must run into
    wgt = np.linspace(0, 1, xf, endpoint=False)
    out[e - xf:e] = out[e - xf:e] * (1 - wgt) + pre * wgt
    # what level ripple is left along the loop (beating partials, the crossfade): the loop's own envelope, as it
    # goes round, levelled within 3 dB either way
    lp = out[s:e]; w = int(max(4 * per, 0.05 * RATE)) | 1
    env = envelope(np.tile(lp, 3), w)[len(lp):2 * len(lp)]
    env = np.convolve(np.tile(env, 3), np.ones(w) / w, "same")[len(lp):2 * len(lp)]
    out[s:e] = lp * np.clip(env.mean() / (env + 1e-12), 10 ** (-3 / 20), 10 ** (3 / 20))
    return out.astype(np.float32), s, k, c


def held(out, s, k, secs):
    """the looped layer as the unit plays a held key, under a decay of the note's own rate from the loop on"""
    n = int(secs * RATE); loop = out[s:]
    reps = -(-(n - len(out)) // len(loop))
    x = np.concatenate([out] + [loop] * max(reps, 0))[:n]
    t = np.arange(n) / RATE
    x[len(out):] *= np.exp(-k * (t[len(out):] - len(out) / RATE)) * np.exp(-k * (len(out) - s) / RATE)
    # inside the first pass of the loop the level is flat where the note's own fell: the same fall, put back
    x[s:len(out)] *= np.exp(-k * (np.arange(len(out) - s)) / RATE)
    return x


PAD = 64


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("src", type=pathlib.Path); ap.add_argument("dst", type=pathlib.Path)
    ap.add_argument("--seconds", type=float, default=2.0); ap.add_argument("--loop", type=float, default=0.5)
    ap.add_argument("--preview"); ap.add_argument("--bits", type=int, default=16)
    ap.add_argument("--loud-seconds", type=float); ap.add_argument("--loud-from", type=int, default=5)
    ap.add_argument("--settle", type=float, default=0.0); ap.add_argument("--settle-from", type=int)
    a = ap.parse_args()
    a.dst.mkdir(parents=True, exist_ok=True)
    total = 0; worst = 1.0
    for wav in sorted(a.src.glob("*.wav")):
        note = wav.stem.split()[-1]
        if a.preview and note != a.preview: continue
        m = midi_of(wav.stem); f0 = 440.0 * 2 ** ((m - 69) / 12)
        x = read_wav(wav)[1][:, 0]
        parts, sl, at, line = [], [], 0, []
        ot = read_ot(wav.with_suffix(".ot"))
        for i, (st, en, _) in enumerate(ot):
            secs = a.seconds; loud = i + 1 >= a.loud_from
            if a.loud_seconds and loud:
                secs += (a.loud_seconds - a.seconds) * (i + 2 - a.loud_from) / (len(ot) + 1 - a.loud_from)
            secs = min(secs, (en - st) / RATE - max(0.15, 9.5 / f0 + 0.11))   # room past the loop for the match's window (a low note's is long)
            out, s, k, c = loop_layer(x[st:en], f0, secs, a.loop, settle=a.settle if i + 1 >= (a.settle_from or a.loud_from) else 0.0)
            worst = min(worst, c); line.append(f"{len(out) / RATE:.2f}s/{(len(out) - s) / RATE:.2f} {c:.3f}")
            if a.preview:
                gap = np.zeros(RATE, np.float32)
                write_wav(a.dst / f"preview {note} L{i + 1}.wav", np.concatenate([x[st:en], gap, held(out, s, k, 10.0)]), 16)
            parts.append(out); sl.append((at, at + len(out), at + s)); at += len(out)
            parts.append(out[s:s + PAD]); at += PAD      # past the slice's end the loop goes on: a reader that
            #                                               interpolates a frame or two past the end reads the loop's start
        print(f"{wav.stem}: " + "  ".join(line), flush=True)
        if not a.preview:
            y = np.concatenate(parts); out_p = a.dst / wav.name
            write_wav(out_p, y, a.bits); out_p.with_suffix(".ot").write_bytes(ot_bytes(len(y), sl))
            total += out_p.stat().st_size
    if not a.preview:
        t = a.src / "MULTIWAV.TXT"
        if t.exists(): (a.dst / "MULTIWAV.TXT").write_text(t.read_text())
        print(f"{total / 2**20:.1f} MB; the worst loop match {worst:.3f}")


if __name__ == "__main__":
    main()
