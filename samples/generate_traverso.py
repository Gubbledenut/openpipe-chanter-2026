#!/usr/bin/env python3
"""Generate compact, sustained Traverso loops from the supplied 44.1 kHz WAVs."""

import argparse
import math
import struct
import wave
from pathlib import Path


FILES = (("Bb2(ish).wav", 58), ("C3(ish).wav", 60), ("Db(ish).wav", 61),
         ("Eb(ish).wav", 63), ("F(ish).wav", 65), ("F3(ish).wav", 65))
ROOT_HZ_MULTIPLIERS = {"F3(ish).wav": 2}
RATE = 44100
START = RATE // 2
WINDOW = 2048
CYCLES = 8
PEAK = 12000


def load(path):
    with wave.open(str(path), "rb") as wav:
        if (wav.getnchannels(), wav.getsampwidth(), wav.getframerate()) != (2, 2, RATE):
            raise ValueError(f"{path}: expected stereo 16-bit 44.1 kHz PCM")
        raw = wav.readframes(wav.getnframes())
    samples = struct.unpack(f"<{len(raw) // 2}h", raw)
    return [(samples[i] + samples[i + 1]) / 2 for i in range(0, len(samples), 2)]


def loop_for(samples, expected_note):
    section = samples[START:START + WINDOW + 700]
    if len(section) < WINDOW + 700:
        raise ValueError("Recording is too short")
    base = section[:WINDOW]
    base_energy = sum(v * v for v in base)
    if not base_energy:
        raise ValueError("Recording is silent")
    scores = []
    for lag in range(40, 701):
        shifted = section[lag:lag + WINDOW]
        energy = sum(v * v for v in shifted)
        scores.append(sum(a * b for a, b in zip(base, shifted)) / math.sqrt(base_energy * energy))
    peaks = [(scores[i], i + 40) for i in range(1, len(scores) - 1)
             if scores[i] > scores[i - 1] and scores[i] > scores[i + 1]]
    expected_hz = 440 * 2 ** ((expected_note - 69) / 12)
    candidates = [(score, lag) for score, lag in peaks
                  if abs(12 * math.log2((RATE / lag) / expected_hz)) < 2]
    if not candidates:
        raise ValueError(f"No fundamental near MIDI note {expected_note}")
    best, lag = max(candidates)
    if best < 0.9:
        raise ValueError(f"No stable loop near MIDI note {expected_note}")
    i = lag - 40
    left, middle, right = scores[i - 1:i + 2]
    period = lag + 0.5 * (left - right) / (left - 2 * middle + right)
    length = round(period * CYCLES)
    # Resample to an integral number of cycles so the oscillator's pitch is exact.
    data = []
    for i in range(length):
        pos = START + i * period * CYCLES / length
        index = int(pos)
        fraction = pos - index
        data.append(samples[index] * (1 - fraction) + samples[index + 1] * fraction)
    # Crossfade the loop boundary while retaining the sustained source waveform.
    fade = min(round(period), length // 4)
    for i in range(fade):
        t = (i + 1) / (fade + 1)
        data[i] = data[length - fade + i] * (1 - t) + data[i] * t
    mean = sum(data) / len(data)
    data = [v - mean for v in data]
    gain = PEAK / max(abs(v) for v in data)
    pcm = [round(v * gain) for v in data]
    hz = RATE * CYCLES / length
    midi = round(69 + 12 * math.log2(hz / 440))
    return pcm, hz, midi, best


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("folder", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    result = []
    for index, (name, expected_note) in enumerate(FILES):
        pcm, hz, midi, confidence = loop_for(load(args.folder / name), expected_note)
        # The recorded E4 loop's strongest partial is E5; use that pitch for rate correction.
        hz *= ROOT_HZ_MULTIPLIERS.get(name, 1)
        print(f"{name}: {hz:.2f} Hz, MIDI {midi}, {len(pcm)} frames, correlation {confidence:.3f}")
        result.append((pcm, hz, midi))
    lines = [
        "// Generated from Traverso (ca. 1740) samples by Itai Weissman,",
        "// Dgtal Revival: https://www.dgtalrevival.com/ . Used with permission.",
        "// Regenerate with samples/generate_traverso.py and the licensed source WAVs.",
        "#pragma once",
        "",
    ]
    for index, (pcm, _, _) in enumerate(result):
        lines.append(f"const int16_t traverso{index}[] = {{")
        for offset in range(0, len(pcm), 12):
            lines.append("  " + ", ".join(map(str, pcm[offset:offset + 12])) + ",")
        lines += ["};", ""]
    lines.append("const ChanterSample traversoNotes[] = {")
    for index, (pcm, hz, midi) in enumerate(result):
        lines.append(f"  {{{{traverso{index}, {len(pcm)}, {hz:.6f}f}}, {midi}}},")
    lines += [
        "};",
        f"const AudioSample traversoDrone = {{traverso5, {len(result[5][0])}, {result[5][1]:.6f}f}};",
        "const AudioBank traverso{traversoNotes, sizeof(traversoNotes) / sizeof(traversoNotes[0]), &traversoDrone};",
        "",
    ]
    args.output.write_text("\n".join(lines), encoding="utf-8")


if __name__ == "__main__":
    main()
