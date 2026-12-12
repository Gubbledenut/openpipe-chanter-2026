# Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
import unittest

import fingerings


class OhmiSevenHoleTest(unittest.TestCase):
    def test_patterns_and_existing_preset_are_unchanged(self):
        self.assertEqual(fingerings.ohmi_highland[1:], fingerings.ohmi_highland_7_hole[1:])
        self.assertEqual(fingerings.PRESETS[5], (fingerings.ohmi_highland, False))
        self.assertEqual(fingerings.encode_pattern("11111", False), 0x848E048E)

    def test_new_mapping_uses_only_t1_and_holes_one_to_four(self):
        mapping = (7, 6, 5, 4, 3)
        for index, bit in enumerate(mapping):
            pattern = ["0"] * 5
            pattern[index] = "1"
            encoded = fingerings.encode_pattern("".join(pattern), False, mapping)
            self.assertEqual(encoded & 0xFFFF, 0xF8)
            self.assertEqual((encoded >> 16) & 0x7FFF, 1 << bit)

    def test_all_fingerings_match_and_ignore_unused_sensors(self):
        old_bits = (7, 3, 2, 1, 10)
        new_bits = (7, 6, 5, 4, 3)

        def note(touch, bits):
            for offset, patterns in fingerings.ohmi_highland[4:]:
                for pattern in patterns:
                    word = fingerings.encode_pattern(pattern, False, bits)
                    mask = word & 0xFFFF
                    if touch & mask == (word >> 16) & 0x7FFF:
                        return offset
            return None

        for state in range(32):
            old_touch = sum(((state >> i) & 1) << bit for i, bit in enumerate(old_bits))
            new_touch = sum(((state >> i) & 1) << bit for i, bit in enumerate(new_bits))
            self.assertEqual(note(old_touch, old_bits), note(new_touch, new_bits))
            self.assertEqual(note(new_touch, new_bits), note(new_touch | 0x407, new_bits))

    def test_generated_header_matches_source(self):
        self.assertEqual(
            (fingerings.Path(fingerings.__file__).parent / "src" / "Fingerings.h").read_text(),
            fingerings.generate_header(),
        )


if __name__ == "__main__":
    unittest.main()
