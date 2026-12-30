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


class GaitaGalegaExtendedTest(unittest.TestCase):
    def test_current_gaita_two_octaves(self):
        preset = fingerings.galician_mastergaita
        self.assertEqual(preset[0], "GAITA GALEGA")
        self.assertEqual(preset[1:4], (71, 72, 48))
        self.assertTrue(fingerings.PRESETS[0][1])
        expected = (
            (0, ("-C CCC CCCC",)),
            (1, ("-C CCC CCCO",)),
            (2, ("-C CCC CCOC",)),
            (3, ("-C CCC CCOO",)),
            (4, ("-C CCC COCO",)),
            (5, ("-C CCC COO-", "-C CCC COCC")),
            (6, ("-C CCC O---", "-C CCC OCC-")),
            (7, ("-C CCO C-OO", "-C CCO CCCC")),
            (8, ("-C CCO O---", "-C CCO CCCO")),
            (9, ("-C COC ----",)),
            (10, ("-C COO ----",)),
            (11, ("-C OCO ----",)),
            (12, ("-C OOO ----", "-O CCC CCCC", "-C OCC CCCC")),
            (13, ("-O OOO ----", "-O CCC CCCO", "-C OCC ---O", "-O OCO ----")),
            (14, ("-O CCC CCOC",)),
            (15, ("-O CCC CCOO",)),
            (16, ("-O CCC COCO",)),
            (17, ("-O CCC COO-", "-O CCC COCC")),
            (18, ("-O CCC O---",)),
            (19, ("-O CCO C-OO", "-O CCO CCCC")),
            (20, ("-O CCO O---", "-O CCO CCCO")),
            (21, ("-O COC ----",)),
            (22, ("-O COO ----",)),
            (23, ("-O OCC CCOO",)),
            (24, ("-O OCC CCCC",)),
            (25, ("-O OCC CCCO",)),
        )
        base_rows = tuple((offset, patterns) for offset, patterns in preset[4:] if offset < 26)
        self.assertEqual(base_rows, expected)

    def test_extended_notes_use_unused_patterns_without_collisions(self):
        preset = fingerings.galician_mastergaita
        rows = [
            (offset, [fingerings.encode_pattern(pattern, True) for pattern in patterns])
            for offset, patterns in preset[4:]
        ]
        extensions = [(offset, patterns) for offset, patterns in preset[4:] if offset >= 26]
        self.assertEqual({offset for offset, _ in extensions}, set(range(26, 38)))
        self.assertTrue(all(len(patterns) == 2 for _, patterns in extensions))
        extension_patterns = [pattern for _, patterns in extensions for pattern in patterns]
        self.assertEqual(len(set(extension_patterns)), 24)
        self.assertTrue(all(
            pattern[0] == "-" and pattern[1] == "O" and pattern[3] == "O"
            for pattern in extension_patterns
        ))

        def note_for(touch, ordered_rows):
            for offset, patterns in ordered_rows:
                for encoded in patterns:
                    mask = encoded & 0xFFFF
                    value = (encoded >> 16) & 0x7FFF
                    if touch & mask == value:
                        return preset[1] + offset
            return None

        base_rows = [(offset, patterns) for offset, patterns in rows if offset < 26]
        for touch in range(1 << 11):
            if touch & (1 << 10):
                base_note = note_for(touch, base_rows)
                if base_note is not None:
                    self.assertEqual(note_for(touch, rows), base_note)

        for offset, patterns in extensions:
            for encoded in (fingerings.encode_pattern(pattern, True) for pattern in patterns):
                value = (encoded >> 16) & 0x7FFF
                for e11 in (0, 1):
                    touch = value | (1 << 10) | (e11 << 8)
                    self.assertEqual(note_for(touch, rows), preset[1] + offset)


class SingleHoleRecorderTest(unittest.TestCase):
    def test_binary_thumb_and_no_overlaps(self):
        preset, uses_on = fingerings.PRESETS[6]
        self.assertFalse(uses_on)
        notes = {}
        for offset, patterns in preset[4:]:
            for pattern in patterns:
                code = fingerings.encode_pattern(pattern, uses_on)
                mask = code & 0xffff
                self.assertLessEqual(mask, 255)
                for touch in range(256):
                    if touch & mask == (code >> 16) & 0x7fff:
                        self.assertNotIn(touch, notes)
                        notes[touch] = preset[1] + offset
        self.assertEqual(notes[255], 60)
        self.assertNotIn(0, notes)
        for little in (0, 1):
            self.assertEqual(notes[0x80 | little], 73)
            self.assertEqual(notes[0x60 | little], 81)


if __name__ == "__main__":
    unittest.main()
