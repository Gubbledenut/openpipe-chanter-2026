#!/usr/bin/env python3
"""Generate browser simulation data from the firmware fingering and sample sources."""

import importlib.util
import json
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location(
    "fingerings", ROOT / "libraries/OPENPIPE2026/fingerings.py"
)
fingerings = importlib.util.module_from_spec(spec)
spec.loader.exec_module(fingerings)


def build_data():
    presets = []
    for preset, uses_on, *mapping in fingerings.PRESETS:
        name, base, tonic, drone, *rows = preset
        bits = mapping[0] if mapping else (7, 3, 2, 1, 10)
        if any(len(pattern) == 9 and "-" in pattern for _, alternatives in rows for pattern in alternatives):
            rows = [(offset, (pattern,)) for offset, pattern in fingerings.ordered_expanded_rows(rows)]
        patterns = []
        for offset, alternatives in rows:
            patterns.append({
                "note": base + offset,
                "patterns": [fingerings.encode_pattern(p, uses_on, bits) for p in alternatives],
            })
        presets.append({"name": name, "tonic": tonic, "drone": drone,
                        "usesOn": uses_on, "rows": patterns})

    text = (ROOT / "libraries/OPENPIPE2026/src/TraversoSamples.h").read_text()
    arrays = {
        int(index): [int(value) for value in re.findall(r"-?\d+", pcm)]
        for index, pcm in re.findall(
            r"const int16_t traverso(\d+)\[\] = \{(.*?)\};", text, re.S
        )
    }
    notes = []
    for index, frames, hz, midi in re.findall(
        r"\{\{traverso(\d+), (\d+), ([\d.]+)f\}, (\d+)\}", text
    ):
        pcm = arrays[int(index)]
        if len(pcm) != int(frames):
            raise ValueError(f"Traverso sample {index} has an incorrect frame count")
        notes.append({"note": int(midi), "rootHz": float(hz), "pcm": pcm})
    drone = re.search(
        r"const AudioSample traversoDrone = \{traverso(\d+), (\d+), ([\d.]+)f\};", text
    )
    if not notes or not drone:
        raise ValueError("Traverso sample metadata not found")
    index, frames, hz = drone.groups()
    pcm = arrays[int(index)]
    if len(pcm) != int(frames):
        raise ValueError("Traverso drone has an incorrect frame count")
    return {"fingerings": presets, "traverso": {
        "notes": notes, "drone": {"rootHz": float(hz), "pcm": pcm}
    }}


if __name__ == "__main__":
    output = ROOT / "docs/simulation-data.json"
    output.write_text(json.dumps(build_data(), separators=(",", ":")) + "\n")
    print(f"Generated {output}")
