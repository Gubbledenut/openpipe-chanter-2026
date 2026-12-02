"""Generate an audio sample bank from recordings or headers you supply."""
import argparse
import importlib
from pathlib import Path
import re
import shutil
import sys
import tempfile
import wave

ROOT = Path(__file__).resolve().parent
XIAO = ROOT / "openpipe_V26_XIAO_Audio"
NAMES = {"smallpipes": "Samples.cpp", "recorder": "TenorRecoderSamples.cpp",
         "classic": "ClassicHighlandSamples.cpp"}


def classic(path):
    source = None if path.is_dir() else re.sub(
        r"/\*.*?\*/|//[^\n]*", "", path.read_text(), flags=re.S)
    lines = ['// eChanter v3.1 by Tim Malcolm and contributors. Chanter credited to Kyo.',
             '// Original eChanter project notice: CC BY-NC-SA 4.0.',
             '#include "Samples.h"', 'namespace {']
    for array, name, length in [("INST_DATA", "chanter", 104), ("DRONE_DATA", "drone", 365)]:
        if source is None:
            with wave.open(str(path / f"{name}.wav"), "rb") as wav:
                if (wav.getnchannels(), wav.getsampwidth(), wav.getframerate()) != (1, 1, 44100):
                    raise ValueError(f"Expected 44.1 kHz, mono 8-bit PCM in {name}.wav")
                values = [v - 128 for v in wav.readframes(wav.getnframes())]
        else:
            match = re.search(rf"{array}\s*\[\s*\]\s*=\s*\{{([^}}]+)\}}", source)
            values = [int(v.strip()) for v in match[1].split(",") if v.strip()] if match else []
        if len(values) != length or not all(-128 <= v <= 127 for v in values):
            raise ValueError(f"Expected the eChanter v3.1 Highland {array} table")
        lines.append(f"const int16_t {name}Pcm[] = {{")
        for i in range(0, len(values), 12):
            lines.append("  " + ", ".join(str(v * 256) for v in values[i:i + 12]) + ",")
        lines.append("};")
    lines += ["}", "const AudioSample classicHighlandSamples[] = {",
              "  {chanterPcm, 104, SAMPLE_RATE / 104.0f},", "};",
              "const AudioSample classicHighlandDrone = {dronePcm, 365, SAMPLE_RATE / 365.0f};"]
    return "\n".join(lines) + "\n"


def generate(bank, source):
    if bank == "classic":
        return classic(source)
    sys.path.insert(0, str(XIAO))
    with tempfile.TemporaryDirectory() as temp:
        work = Path(temp)
        if bank == "smallpipes":
            generator = importlib.import_module("make_samples")
            (work / "sample_sources").mkdir()
            for name, *_ in generator.CHANTER + generator.DRONES:
                shutil.copyfile(source / name, work / "sample_sources" / name)
            generator.HERE = work
            # The loop helper captures the source directory in its default argument.
            loop_pcm = generator.loop_pcm
            generator.loop_pcm = lambda *args: loop_pcm(*args, source_dir=work / "sample_sources")
            generator.main()
        else:
            generator = importlib.import_module("make_recorder_samples")
            generator.HERE = work
            sys.argv = [sys.argv[0], str(source)]
            generator.main()
        return (work / NAMES[bank]).read_text()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("board", choices=("xiao", "teensy"))
    parser.add_argument("bank", choices=NAMES)
    parser.add_argument("source", type=Path, help="WAV folder or original v3.1 Highland ghb.h")
    args = parser.parse_args()
    pcm = generate(args.bank, args.source.resolve())
    if args.board == "teensy":
        pcm = '#include <avr/pgmspace.h>\n' + re.sub(
            r"(const int16_t \w+\[\])\s*=", r"\1 PROGMEM =", pcm)
    folder = XIAO if args.board == "xiao" else ROOT / "openpipe_V26_Teensy_Audio"
    output = folder / NAMES[args.bank]
    output.write_text(pcm)
    print(output.relative_to(ROOT))
