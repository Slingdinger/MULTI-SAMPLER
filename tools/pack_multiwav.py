#!/usr/bin/env python3
"""Pack velocity-layer files into MULTIWAV files: one wav per note, its layers end to end, softest first.

    python3 pack_multiwav.py <in dir> <out dir> [--bits 24|16] [--name NAME]
        [--layers soft,med,hard,bite] [--octave 1] [--every 3]

  --layers  which layers, softest first, by the name's last part (default: the numbers, sorted)
  --octave  added to every note's octave (files named C3 = 60, as Ableton's, play right on MULTI with 1)
  --every   keep every Nth semitone from the lowest note (MULTI plays the rest from the nearest file)
  Each note also gets <NAME> <note>.ot: one slice per layer at its real length (SLIC playback).

In:  <anything>_<note>_<velocity>.wav, e.g. DirtyRhodes_a0_40.wav DirtyRhodes_a0_72.wav DirtyRhodes_a0_100.wav
Out: <out dir>/<NAME> A0.wav ... (mono, 44.1 kHz, 16- or 24-bit; every layer padded to the note's longest,
     so BOUNDS EQUAL cuts it exactly), and <out dir>/MULTIWAV.TXT: LAYERS, BOUNDS EQUAL and VELOCITY SPLITS
     halfway between the recorded velocities (40 / 72 / 100 -> 56 86).
Stereo is mixed to mono; another sample rate goes through macOS afconvert to 44.1 kHz first.
"""
import argparse
import collections
import pathlib
import re
import struct
import subprocess
import sys
import tempfile

import numpy as np

RATE = 44100
FLEX_RAM = 57 * 1024 * 1024   # what a project leaves for FLEX samples on the unit (its FREE MEM), not the 85.5 MB pool
NAME_RE = re.compile(r"^(?P<pre>.*?)[ _-](?P<note>[A-Ga-g])(?P<acc>[#sSb]?)(?P<oct>-?\d)[ _-](?P<vel>[A-Za-z0-9]+)$")
PC = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


def read_wav(path):
    """(rate, float32 frames x channels) for PCM 16/24/32 and float 32, plain or extensible."""
    b = path.read_bytes()
    if b[:4] != b"RIFF" or b[8:12] != b"WAVE":
        sys.exit(f"{path.name}: not a WAVE file")
    i, fmt, data = 12, None, None
    while i + 8 <= len(b):
        cid, n = b[i:i + 4], struct.unpack("<I", b[i + 4:i + 8])[0]
        body = b[i + 8:i + 8 + n]
        if cid == b"fmt ":
            tag, ch, rate, _, _, bits = struct.unpack("<HHIIHH", body[:16])
            if tag == 0xFFFE:
                tag = struct.unpack("<H", body[24:26])[0]
            fmt = (tag, ch, rate, bits)
        elif cid == b"data":
            data = body
        i += 8 + n + (n & 1)
    tag, ch, rate, bits = fmt
    if tag == 3 and bits == 32:
        x = np.frombuffer(data, "<f4").astype(np.float32)
    elif tag == 1 and bits == 16:
        x = np.frombuffer(data, "<i2").astype(np.float32) / 32768
    elif tag == 1 and bits == 24:
        u = np.frombuffer(data[:len(data) // 3 * 3], np.uint8).reshape(-1, 3).astype(np.int32)
        v = u[:, 0] | (u[:, 1] << 8) | (u[:, 2] << 16)
        x = (np.where(v & 0x800000, v - 0x1000000, v)).astype(np.float32) / 8388608
    elif tag == 1 and bits == 32:
        x = np.frombuffer(data, "<i4").astype(np.float32) / 2147483648
    else:
        sys.exit(f"{path.name}: format {tag} / {bits}-bit not handled")
    return rate, x[:len(x) // ch * ch].reshape(-1, ch)


def load(path, tmp):
    rate, x = read_wav(path)
    if rate != RATE:
        out = pathlib.Path(tmp) / (path.stem + ".44k.wav")
        subprocess.run(["afconvert", "-f", "WAVE", "-d", f"LEF32@{RATE}", str(path), str(out)], check=True)
        rate, x = read_wav(out)
    return x.mean(axis=1)


def write_wav(path, x, bits):
    x = np.clip(x, -1.0, 1.0 - 1.0 / (1 << (bits - 1)))
    q = np.round(x * (1 << (bits - 1))).astype(np.int32)
    if bits == 16:
        data = q.astype("<i2").tobytes()
    else:
        data = np.stack([q & 0xff, (q >> 8) & 0xff, (q >> 16) & 0xff], axis=1).astype(np.uint8).tobytes()
    ba = bits // 8
    hdr = (b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE" + b"fmt " +
           struct.pack("<IHHIIHH", 16, 1, 1, RATE, RATE * ba, ba, bits) + b"data" + struct.pack("<I", len(data)))
    path.write_bytes(hdr + data + (b"\0" if len(data) & 1 else b""))


def onset_trim(x, pre=88, fade=44):
    """A layer from 2 ms before its attack (the first sample over 2 % of its peak), a 1 ms fade-in: some
    libraries carry up to half a second of silence before the note, heard as lag (mRhodes, 1 Dec 2026)."""
    if not len(x) or not np.abs(x).max():
        return x
    on = int(np.argmax(np.abs(x) > np.abs(x).max() * 0.02))
    y = x[max(0, on - pre):].copy()
    f = min(fade, len(y))
    y[:f] *= np.linspace(0, 1, f)
    return y


def ot_bytes(frames, slices):
    """The .ot beside a wav (docs/firmware/SAMPLE_SAVE.md; modules/drummer/kitmaker.py's): 832 bytes, big endian."""
    tempo24 = 120 * 24
    bars100 = round(frames * tempo24 * 100 / (RATE * 60 * 4 * 24))
    d = bytearray(b"FORM\0\0\0\0DPS1SMPA\0\0\0\0")
    d += struct.pack(">HBIIIIIHBIII", 2, 1, tempo24, bars100, bars100, 0, 0, 48, 0xFF, 0, frames, 0)
    for i in range(64):
        st, en = slices[i] if i < len(slices) else (0, 0)
        d += struct.pack(">III", st, en, 0xFFFFFFFF if i < len(slices) else 0)
    d += struct.pack(">I", len(slices))
    d += struct.pack(">H", sum(d[20:]) & 0xFFFF)
    assert len(d) == 832
    return bytes(d)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=pathlib.Path)
    ap.add_argument("dst", type=pathlib.Path)
    ap.add_argument("--bits", type=int, choices=(16, 24), default=24)
    ap.add_argument("--name", help="the set's file prefix (default: the files' own, upper case)")
    ap.add_argument("--layers", help="layer names softest first, comma-separated (default: numeric, sorted)")
    ap.add_argument("--octave", type=int, default=0)
    ap.add_argument("--every", type=int, default=1)
    ap.add_argument("--offset", type=int, default=0, help="semitones above the lowest note the grid starts at")
    a = ap.parse_args()
    order = [x.strip().lower() for x in a.layers.split(",")] if a.layers else None

    notes = collections.defaultdict(dict)
    prefix = None
    for p in sorted(a.src.iterdir()):
        if p.suffix.lower() != ".wav":
            continue
        m = NAME_RE.match(p.stem)
        if not m:
            print(f"skipped (no _<note>_<layer>): {p.name}")
            continue
        lay = m["vel"].lower()
        if order is not None:
            if lay not in order:
                continue
            key = order.index(lay)
        elif lay.isdigit():
            key = int(lay)
        else:
            sys.exit(f"{p.name}: a named layer: give --layers")
        acc = {"#": 1, "s": 1, "S": 1, "b": -1}.get(m["acc"], 0)
        octv = int(m["oct"]) + a.octave
        midi = 12 * (octv + 1) + PC[m["note"].upper()] + acc
        label = m["note"].upper() + ("#" if acc == 1 else "b" if acc == -1 else "") + str(octv)
        notes[(midi, label)][key] = p
        prefix = prefix or m["pre"]
    if not notes:
        sys.exit("no <name>_<note>_<layer>.wav files")
    name = (a.name or prefix).upper()
    keys = sorted({v for d in notes.values() for v in d})
    uneven = [lab for (_, lab), d in notes.items() if sorted(d) != keys]
    if uneven:
        sys.exit(f"these notes lack a layer: {' '.join(uneven)}")
    lo = min(m for m, _ in notes)
    chosen = {k: v for k, v in notes.items() if (k[0] - lo - a.offset) % a.every == 0}

    a.dst.mkdir(parents=True, exist_ok=True)
    total = 0
    with tempfile.TemporaryDirectory() as tmp:
        for (midi, label), d in sorted(chosen.items()):
            layers = [onset_trim(load(d[v], tmp)) for v in keys]
            x = np.concatenate(layers)
            slices, at = [], 0
            for l in layers:
                slices.append((at, at + len(l)))
                at += len(l)
            out = a.dst / f"{name} {label}.wav"
            write_wav(out, x, a.bits)
            out.with_suffix(".ot").write_bytes(ot_bytes(len(x), slices))
            total += out.stat().st_size
            print(f"{out.name}: {len(keys)} layers, " + " ".join(f"{(e - s) / RATE:.2f}" for s, e in slices) + " s")
    labels = order if order else [str(k) for k in keys]
    if order:
        splits = [round(128 * (i + 1) / len(keys)) for i in range(len(keys) - 1)]
    else:
        splits = [(keys[i] + keys[i + 1]) // 2 for i in range(len(keys) - 1)]
    (a.dst / "MULTIWAV.TXT").write_text(
        f"LAYERS {len(keys)}\nBOUNDS SLICES\nVELOCITY SPLITS {' '.join(map(str, splits))}\nTRIG LAYER {len(keys)}\n"
        f"# layers {' '.join(labels)}\n")
    mb = total / 1024 / 1024
    print(f"\n{len(chosen)} notes of {len(notes)} (every {a.every}), {len(keys)} layers ({' '.join(labels)}), splits "
          f"{' '.join(map(str, splits))}, {a.bits}-bit mono: {mb:.1f} MB of about {FLEX_RAM / 1024 / 1024:.0f} MB free for FLEX"
          + ("" if total < FLEX_RAM else "  ** DOES NOT FIT **"))


if __name__ == "__main__":
    main()
