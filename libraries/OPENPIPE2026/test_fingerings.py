# Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
import unittest
from itertools import product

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


class GaitaGalegaExtendedTest(unittest.TestCase):
    def test_existing_preset_name_and_extended_note_range(self):
        preset = fingerings.galician_mastergaita
        self.assertEqual(preset[0], "GAITA GALEGA")
        self.assertEqual(preset[1:4], (71, 72, 48))
        self.assertEqual([offset for offset, _ in preset[4:]], list(range(38)))
        self.assertFalse(fingerings.PRESETS[0][1])
        self.assertTrue(all(
            len(pattern) == 9 and set(pattern) <= set("01-")
            for _, patterns in preset[4:] for pattern in patterns
        ))

    def test_extended_patterns_use_specificity_then_chart_order(self):
        preset = fingerings.galician_mastergaita
        rows = fingerings.ordered_expanded_rows(preset[4:])
        self.assertEqual(len({pattern for _, pattern in rows}), len(rows))

        def note_for(pattern):
            touch = sum(1 << bit for bit, state in zip(
                (7, 10, 6, 5, 4, 3, 2, 1, 0), pattern) if state == "1"
            )
            for offset, expanded in rows:
                encoded = fingerings.encode_pattern(expanded, False)
                mask = encoded & 0xFFFF
                value = (encoded >> 16) & 0x7FFF
                if touch & mask == value:
                    return preset[1] + offset
            return None

        self.assertEqual(note_for("111000000"), 80)  # Ab5 beats G5's wildcard.
        self.assertEqual(note_for("111000001"), 79)
        self.assertEqual(note_for("011000000"), 82)  # The earlier Bb5 wins over A6.
        self.assertEqual(note_for("011000010"), 93)  # A6's distinct hole-6 alternate.
        self.assertEqual(note_for("011001000"), 92)  # The earlier Ab6 wins over Bb6.
        self.assertEqual(note_for("010010100"), 108)  # C8.

        accessible = set()
        for offset, patterns in preset[4:]:
            for pattern in patterns:
                variants = product(*("01" if state == "-" else state for state in pattern))
                for variant in variants:
                    if note_for("".join(variant)) == preset[1] + offset:
                        accessible.add(offset)
        self.assertEqual(accessible, set(range(38)))


if __name__ == "__main__":
    unittest.main()
