import math
import re
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent


class TraversoBankTest(unittest.TestCase):
    def test_loops_and_pitch_metadata(self):
        source = (ROOT / "libraries/OPENPIPE2026/src/TraversoSamples.h").read_text()
        notes = re.findall(r"\{\{traverso(\d), (\d+), ([\d.]+)f\}, (\d+)\}", source)
        self.assertEqual(len(notes), 6)
        self.assertEqual(sorted(int(note[3]) for note in notes), [58, 60, 61, 63, 64, 65])
        for index, length, hz, midi in notes:
            with self.subTest(index=index):
                array = re.search(rf"const int16_t traverso{index}\[\] = \{{(.*?)\}};", source, re.S)
                self.assertIsNotNone(array)
                pcm = [int(value) for value in re.findall(r"-?\d+", array.group(1))]
                self.assertEqual(len(pcm), int(length))
                self.assertLess(len(pcm), 65536)
                self.assertEqual(max(abs(value) for value in pcm), 12000)
                self.assertLess(abs(pcm[0] - pcm[-1]), 2000)
                expected_cycles = 16 if int(midi) == 64 else 8
                self.assertAlmostEqual(float(hz) * len(pcm) / 44100, expected_cycles, places=4)
                expected_note = int(midi) + (12 if int(midi) == 64 else 0)
                self.assertLess(abs(69 + 12 * math.log2(float(hz) / 440) - expected_note), 0.51)

    def test_all_audio_boards_use_shared_bank(self):
        for board in ("XIAO", "Teensy", "ESP32_S3_Mini"):
            source = (ROOT / f"openpipe_2026_{board}/OpenPipeSamples.cpp").read_text()
            with self.subTest(board=board):
                self.assertIn("#include <TraversoSamples.h>", source)
                self.assertIn("&sackpipa, &traverso", source)
                self.assertNotIn("&sackpipa, &sine", source)


if __name__ == "__main__":
    unittest.main()
