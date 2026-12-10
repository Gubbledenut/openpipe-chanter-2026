#!/usr/bin/env python3

#    Copyright (c) 2017 Xulio Coira <xulioc@gmail.com>. All rights reserved.
#
#    This program is free software: you can redistribute it and/or modify
#    it under the terms of the GNU General Public License as published by
#    the Free Software Foundation, either version 3 of the License, or
#    (at your option) any later version.
#
#    This program is distributed in the hope that it will be useful,
#    but WITHOUT ANY WARRANTY; without even the implied warranty of
#    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#    GNU General Public License for more details.
#
#    You should have received a copy of the GNU General Public License
#    along with this program.  If not, see <http://www.gnu.org/licenses/>.

# Designed & Developed by OpenPipe (www.openpipe.cc).
# Upstream: https://github.com/openpipelabs/OpenPipeLibrary
# Modified for OPENPIPE2026 Teensy and XIAO, 2026-11-28. See LICENSE.

"""Edit the presets below, then run python3 fingerings.py.

This regenerates src/Fingerings.h in the shared library. Choose the
generated FINGERING_ name in the main sketch before compiling.

Each preset contains its name, base MIDI note, tonic MIDI note, drone MIDI note,
then rows of (semitones above base, tuple of alternate fingering strings).
Use a trailing comma for a single string: (7, ("10001",)).

Five-position OHMI patterns use T1 and front holes 1–4 in that order. The
PRESETS entry selects which physical MPR121 electrodes represent those roles.
Use 1 for touched, 0 for released, and - for either.

The legacy format is "XX XXX XXXX": extra thumb, top thumb, three upper
front holes, four lower front holes. Use C for touched, O for released,
and - for either. E5 is separate from this legacy pattern. Rows match in
order, so put more specific patterns before any overlapping wildcards.

Single-hole patterns use eight positions (rear thumb, front holes 1–7).
Use C for covered, O for open and ? for either. Partial holes are open.

Two-thumb patterns use nine positions (T1, T2, front holes 1–7).
Use 1 for touched and 0 for released. E5 is T2 and selects notes.
"""

# For board selection and firmware upload, see the README in each sketch folder.

from pathlib import Path


#GAITA GALEGA
galician_mastergaita=(
    ("GAITA GALEGA"), #FINGERING NAME
    (71), #BASE MIDI NOTE (THE LOWEST IN THE TABLE)
    (72), #TONIC MIDI NOTE
    (48), #DRONE MIDI NOTES
    #FINGERINGS (SEMITONES FROM BASE NOTE, (FINGERINGS,))
    (0,("-C CCC CCCC",)), # B3
    (1,("-C CCC CCCO",)), # C4
    (2,("-C CCC CCOC",)), # C#4
    (3,("-C CCC CCOO",)), # D4
    (4,("-C CCC COCO",)), # Eb4
    (5,("-C CCC COO-", "-C CCC COCC")), # E4
    (6,("-C CCC O---", "-C CCC OCC-")), # F4
    (7,("-C CCO C-OO", "-C CCO CCCC")), # F#4
    (8,("-C CCO O---", "-C CCO CCCO")), # G4
    (9,("-C COC ----",)), # Ab4
    (10,("-C COO ----",)), # A4
    (11,("-C OCO ----",)), # Bb4
    (12,("-C OOO ----", "-O CCC CCCC", "-C OCC CCCC")), # B4
    (13,("-O OOO ----", "-O CCC CCCO", "-C OCC ---O")), # C5
    (14,("-O CCC CCOC",)), # C#5
    (15,("-O CCC CCOO",)), # D5
    (16,("-O CCC COCO",)), # Eb5
    (17,("-O CCC COO-", "-O CCC COCC")), # E5
    (18,("-O CCC O---",)), # F5
    (19,("-O CCO C-OO", "-O CCO CCCC")), # F#5
    (20,("-O CCO O---", "-O CCO CCCO")), # G5
    (21,("-O COC ----",)), # Ab5
    (22,("-O COO ----",)), # A5
    (23,("-O OCO ----",)), # Bb5
    (24,("-O OCC CCCC",)), # B5
    (25,("-O OCC CCCO",)), # C6
)

#GAITA ASTURIANA (thanks to Juan Pablo <gaiterujp@gmail.com>)
asturian_gaita=(
    ("GAITA ASTURIANA"), #FINGERING NAME
    (71), #BASE MIDI NOTE (THE LOWEST IN THE TABLE)
    (72), #TONIC MIDI NOTE
    (48), #DRONE MIDI NOTES
    #FINGERINGS (SEMITONES FROM BASE NOTE, (FINGERINGS,))
    (0,("-C CCC CCCC",)), # B3
    (1,("-C CCC CCCO",)), # C4
    (2,("-C CCC CCOC",)), # C#4
    (3,("-C CCC CCOO",)), # D4
    (4,("-C CCC COOO",)), # Eb4
    (5,("-C CCC COCO",)), # E4
    (6,("-C CCC OCCO",)), # F4
    (7,("-C CCC OCCC",)), # F#4
    (8,("-C CCO CCCO", "-C CCO COCO", "-C CCO OCCO")), # G4
    (9,("-C COO OCCO",)), # Ab4
    (10,("-C COO CCCO", "-C COO CCCC")), # A4
    (11,("-C OOO CCCO",)), # Bb4
    (12,("-O COO CCCO", "-C OCC CCCC", "-O CCC CCCC")), # B4
    (13,("-O CCC CCCO", "-C OCC CCCO")), # C5
    (14,("-O OCC OCCO",)), # C#5
    (15,("-O CCC CCOO", "-C OCC CCOO")), # D5
    (16,("-O CCC COOO",)), # Eb5
    (17,("-O CCC COCO",)), # E5
    (18,("-O CCC OCCO",)), # F5
)

# GREAT HIGHLAND BAGPIPE
#http://www.bagpipejourney.com/articles/finger_positions.shtml
great_highland_bagpipe=(
    ("GREAT HIGHLAND BAGPIPE"), #FINGERING NAME
    (67), #BASE MIDI NOTE (THE LOWEST IN THE TABLE) G4
    (69), #TONIC MIDI NOTE A4
    (57), #DRONE MIDI NOTE
    #FINGERINGS (SEMITONES FROM BASE NOTE, (FINGERINGS,))
    (0,("-C CCC CCCC",)), # LOW G (G4)
    (2,("-C CCC CCCO",)), # LOW A (A4)
    (4,("-C CCC CCOO",)), # B (B4)
    (5,("-C CCC COOC", "-C CCC CO--")), # C (C5)
    (7,("-C CCC OOOC", "-C CCC OO--")), # D (D5)
    (9,("-C CCO CCCO", "-C CCO ----")), # E (E5)
    (10,("-C COO CCCO", "-C COO ----")), # F (F5)
    (12,("-C OOO CCCO", "-C OOO ----")), # HIGH G (G5)
    (14,("-O OOO CCCO", "-O OOO ----", "OCCCCCCO")), # HIGH A (A5)
)

# ADD YOUR FINGERING TABLE HERE

#OH 4 C #DJ Added Ver07022026A
one_handed=(
    ("OH 4 C"), #FINGERING NAME
    (71), #BASE MIDI NOTE (THE LOWEST IN THE TABLE)
    (72), #TONIC MIDI NOTE
    (48), #DRONE MIDI NOTES
    #FINGERINGS (SEMITONES FROM BASE NOTE, (FINGERINGS,))
(0,( "-C --- OOC-",)), # B4
(1,( "-C --- CCC-",)), # C4
(3,( "-C --- CCO-",)), # D4
(4,( "-C --- OOC-",)), # D#4/Eb4
(5,( "-C --- COC-",)), # E4
(6,( "-C --- OCC-",)), # F4
(8,( "-O --- CCC-",)), # G4
(10,( "-O --- CCO-",)), # A4
(11,( "-O --- COO-",)), # Bb4
(12,( "-O --- COC-",)), # B4
(13,( "-O --- OCC-",)), # C5
(15,( "-O --- OOC-",)), # D5
(17,( "-O --- OCO-",)), # E5
(18,( "-O --- OOO-",)), # F5

   #	  -T --- 456-T2
   #	  -T 123 4567

 )

 #OH 4 D #DJ Added 16/02/2026
one_handed_D=(
    ("OH 4 D"), #FINGERING NAME
    (73), #BASE MIDI NOTE (THE LOWEST IN THE TABLE) C#
    (74), #TONIC MIDI NOTE
    (49), #DRONE MIDI NOTES
    #FINGERINGS (SEMITONES FROM BASE NOTE, (FINGERINGS,))
(0,( "-C --- OOC-",)), # C#4
(1,( "-C --- CCC-",)), # D4
(3,( "-C --- CCO-",)), # E4
(4,( "-C --- OOC-",)), # F4
(5,( "-C --- COC-",)), # F#4
(6,( "-C --- OCC-",)), # G4
(8,( "-O --- CCC-",)), # A4
(9,( "-O --- OOO-",)), # Bb4
(10,( "-O --- CCO-",)), # B4
(11,( "-O --- COO-",)), # C5
(12,( "-O --- COC-",)), # C#5
(13,( "-O --- OCC-",)), # D5
(15,( "-O --- OOC-",)), # E5
(17,( "-O --- OCO-",)), # F#5
#(18,( "-O --- OOO-",)), # G5

   #	  -T --- 456-T2
   #	  -T 123 4567

 )


# Five-bit OHMI patterns are in thumb, fingers 1–4 order (1 = touched).
# Hazel uses the distinct B pattern from the working file.
ohmi_highland = (
    "OHMI HIGHLAND",
    67, 69, 57,  # Base, tonic and drone MIDI notes
    (0, ('11111',)),  # MIDI 67
    (2, ('11110', '01110')),  # MIDI 69
    (4, ('11100',)),  # MIDI 71
    (5, ('11001',)),  # MIDI 72
    (7, ('10001', '10100', '11010')),  # MIDI 74
    (9, ('01100', '00001', '11011')),  # MIDI 76
    (10, ('11000', '01000')),  # MIDI 77 (F5)
    (12, ('10000', '00100', '01001', '01111')),  # MIDI 79
    (14, ('00010',)),  # MIDI 81
)

ohmi_highland_7_hole = (
    "OHMI HIGHLAND (7-HOLE)",
    *ohmi_highland[1:],
)


# Mollenhauer Kynseker soprano in C, fingering chart (2012).
# Sounding pitches follow the chart's octave-up treble clef.
# C#5 and Eb5 duplicate D5 and E5 when partial holes are open.
# Digital alternatives: C#6 uses T1 alone, A6 uses front holes 1 and 2.
soprano_recorder = (
    "Soprano Recorder (Single Holes)",
    72, 72, 48,
    (0, ("CCCCCCCC",)),
    (2, ("CCCCCCCO",)),
    (4, ("CCCCCCOO",)),
    (5, ("CCCCCOCC",)),
    (6, ("CCCCOCCO",)),
    (7, ("CCCCOOOO",)),
    (8, ("CCCOCCCO",)),
    (9, ("CCCOOOOO",)),
    (10, ("CCOCCO?O",)),
    (11, ("CCOOOOOO",)),
    (12, ("COCOOOOO",)),
    (13, ("COOOOOOO",)),
    (14, ("OOCOOOOO",)),
    (15, ("OOCCCCCO",)),
    (16, ("OCCCCCOO",)),
    (17, ("OCCCCOCO",)),
    (18, ("OCCCOCOO",)),
    (19, ("OCCCOOOO",)),
    (20, ("OCCOCOOO",)),
    (21, ("OCCOOOOO",)),
    (22, ("OCCOCCCO",)),
    (23, ("OCCOCCOO",)),
    (24, ("OCOOCCOO",)),
    (25, ("OCOCCOCC",)),
    (26, ("OCOCCOCO",)),
)


# Digital adaptation of Alban Faust’s E/A Säckpipa chart.
# https://www.albanfaust.se/en/svensk-sackpipa-fingersattningar-tonomfang-e-a-2/
# G and C sharp use substitute patterns for a single rear thumb and front pads.
sackpipa = (
    "Sackpipa",
    62, 69, 45,  # D4 base, A4 tonic, A2 drone
    (0, ("CCCCCCCC",)),
    (2, ("CCCCCCCO",)),
    (4, ("CCCCCCOO",)),
    (5, ("CCCCCOCO",)),
    (6, ("CCCCCOOO",)),
    (7, ("CCCCOOCO",)),
    (9, ("CCCOCCCO",)),
    (10, ("CCOOCCCO",)),
    (11, ("CCOCCCCO",)),
    (12, ("COCCCCCO",)),
    (14, ("OCCCCCCO",)),
)

# D uilleann closed fingering, adapted for touch sensors.
# https://uilleannpipesbelgium.be/learn-more
# Rear thumb covered selects the first octave and open selects the second.
# E5 is the separate ON pad. The top D pattern is an electronic extension.
uilleann_lower = (
    (0, "CCCCCCC"),  # D
    (1, "CCCCCCO"),  # E flat
    (2, "CCCCCOO"),  # E
    (4, "CCCCOCC"),  # F sharp
    (5, "CCCOOCC"),  # G
    (7, "CCOCCCC"),  # A
    (9, "COOCCCC"),  # B
    (10, "OCCCOCC"),  # C
    (11, "OCCCCCC"),  # C sharp
)
uilleann_pipes = (
    "Uilleann Pipes",
    62, 62, 38,  # D4 base and tonic, D2 drone
    *((offset, ("C" + positions,)) for offset, positions in uilleann_lower),
    *((12 + offset, ("O" + positions,)) for offset, positions in uilleann_lower),
    (24, ("OOOCCCCC",)),  # D6
)


# Half-closed G fingering based on Rémi Decker’s 16-pouces chart.
# https://www.remi-decker.be/SOSCornemuse/SOSCornemuse_fingering.pdf
cornemuse_du_centre = (
    "Cornemuse du Centre (16 pouces)",
    65, 67, 43,
    (0, ("111111111",)),  # F4
    (2, ("111111110",)),  # G4
    (3, ("111111101",)),  # A♭4
    (4, ("111111100",)),  # A4
    (5, ("101111100",)),  # B♭4
    (6, ("111111000",)),  # B4
    (7, ("111110000",)),  # C5
    (8, ("111101000",)),  # C♯5
    (9, ("111101110",)),  # D5
    (10, ("111010010",)),  # E♭5
    (11, ("111001110",)),  # E5
    (12, ("110101110",)),  # F5
    (13, ("110001110",)),  # F♯5
    (14, ("011111110",)),  # G5
    (15, ("010111110",)),  # A♭5
    (16, ("011111100",)),  # A5
    (17, ("001111100",)),  # B♭5
    (18, ("011111000",)),  # B5
    (19, ("011110000",)),  # C6
    (20, ("011101000",)),  # C♯6
    (21, ("011100000",)),  # D6
    (22, ("011010000",)),  # E♭6
    (23, ("011000000",)),  # E6
)

# Half-closed digital fingering for a 20-pouces instrument in D.
# T2 selects the flattened third. Cover hole 7 only for C4 and Eb4.
# https://www.cornemuses-galleazzi.com/collections/cornemuses-20-26-pouces
grande_cornemuse = (
    "Grande Cornemuse (20 pouces)",
    60, 62, 38,
    (0, ("111111111",)),  # C4
    (2, ("111111110",)),  # D4
    (3, ("111111101",)),  # E♭4
    (4, ("111111100",)),  # E4
    (5, ("101111000",)),  # F4
    (6, ("111111000",)),  # F♯4
    (7, ("111110110",)),  # G4
    (8, ("111110010",)),  # G♯4
    (9, ("111100110",)),  # A4
    (10, ("111101010",)),  # B♭4
    (11, ("111000110",)),  # B4
    (12, ("110000110",)),  # C5
    (13, ("110010110",)),  # C♯5
    (14, ("011111110",)),  # D5
    (15, ("011111010",)),  # E♭5
    (16, ("011111100",)),  # E5
    (17, ("001111000",)),  # F5
    (18, ("011111000",)),  # F♯5
    (19, ("011110110",)),  # G5
    (20, ("011110010",)),  # G♯5
    (21, ("011100110",)),  # A5
    (22, ("011101010",)),  # B♭5
    (23, ("011000110",)),  # B5
)

# Half-open G fingering. Cover hole 7 only for G4 and Ab4.
low_g_chanter = (
    "Low G Chanter (Seven-Finger Tonic)",
    67, 67, 43,
    (0, ("CCCCCCCC",)),  # G4
    (1, ("CCCCCCOC",)),  # A♭4
    (2, ("CCCCCCCO",)),  # A4
    (3, ("CCCCCOCO",)),  # B♭4
    (4, ("CCCCCCOO",)),  # B4
    (5, ("CCCCCOOO",)),  # C5
    (6, ("CCCCOCOO",)),  # C♯5
    (7, ("CCCCOCCO",)),  # D5
    (8, ("CCCOCOCO",)),  # E♭5
    (9, ("CCCOOCCO",)),  # E5
    (10, ("CCOCOCCO",)),  # F5
    (11, ("CCOOOCCO",)),  # F♯5
    (12, ("COOOOCCO",)),  # G5
    (14, ("OCCCCCCO",)),  # A5
    (16, ("OCCCCCOO",)),  # B5
    (17, ("OCCCCOOO",)),  # C6
    (19, ("OCCCOCCO",)),  # D6
    (21, ("OCCOOCCO",)),  # E6
    (23, ("OCOOOCCO",)),  # F♯6
    (24, ("OOOOOCCO",)),  # G6
    (26, ("OOOOOOCO",)),  # A6
    (28, ("OOOOOCOO",)),  # B6
    (29, ("OOOOOOOO",)),  # C7
)

# Single-open-hole fingering. Fully closed is silent.
northumbrian_high_g = (
    "Northumbrian Smallpipes (High G)",
    79, 79, 43,
    (0, ("CCCCCCCO",)),  # G5
    (2, ("CCCCCCOC",)),  # A5
    (4, ("CCCCCOCC",)),  # B5
    (5, ("CCCCOCCC",)),  # C6
    (7, ("CCCOCCCC",)),  # D6
    (9, ("CCOCCCCC",)),  # E6
    (11, ("COCCCCCC",)),  # F♯6
    (12, ("OCCCCCCC",)),  # G6
    (14, ("OCCCCCOC",)),  # A6
    (16, ("OCCCCOCC",)),  # B6
    (17, ("OCCCOCCC",)),  # C7
    (19, ("OCCOCCCC",)),  # D7
    (21, ("OCOCCCCC",)),  # E7
    (23, ("OOCCCCCC",)),  # F♯7
)

# Single-open-hole fingering. Fully closed plays F4.
# Traditional closed fingering through A5, with a digital extension to G6.
# T2 gates the chanter. Hole 7 is covered only for low F4.
musette_de_cour = (
    "Musette de Cour (Six-Finger Tonic)",
    65, 67, 43,
    (0, ("CCCCCCCC",)),  # F4
    (2, ("CCCCCCCO",)),  # G4
    (4, ("CCCCCCOO",)),  # A4
    (6, ("CCCCCOCO",)),  # B4
    (7, ("CCCCOCCO",)),  # C5
    (9, ("CCCOCCCO",)),  # D5
    (11, ("CCOCCCCO",)),  # E5
    (12, ("COCCCCCO",)),  # F5
    (14, ("OCCCCCCO",)),  # G5
    (16, ("OOCCCCCO",)),  # A5
    (18, ("OCCCCOCO",)),  # B5
    (19, ("OCCCOCCO",)),  # C6
    (21, ("OCCOCCCO",)),  # D6
    (23, ("OCOCCCCO",)),  # E6
    (24, ("OOOCCCCO",)),  # F6
    (26, ("OOCOCCCO",)),  # G6
)

# Register new presets here. The second value says whether E5 is the ON switch.
# Optional third values map five-position OHMI roles to logical MPR121 touch bits.
OHMI_FIVE_PAD_BITS = (7, 3, 2, 1, 10)
OHMI_7_HOLE_BITS = (7, 3, 2, 1, 0)
PRESETS = (
    (galician_mastergaita, True),
    (asturian_gaita, True),
    (great_highland_bagpipe, True),
    (one_handed, True),
    (one_handed_D, True),
    (ohmi_highland, False, OHMI_FIVE_PAD_BITS),
    (ohmi_highland_7_hole, False, OHMI_7_HOLE_BITS),
    (soprano_recorder, True),
    (sackpipa, True),
    (uilleann_pipes, True),
    (cornemuse_du_centre, False),
    (grande_cornemuse, False),
    (low_g_chanter, True),
    (northumbrian_high_g, True),
    (musette_de_cour, True),
)


def encode_pattern(pattern, e5_is_on, five_position_bits=OHMI_FIVE_PAD_BITS):
    if len(pattern) == 5 and set(pattern) <= set("01-"):
        if e5_is_on and 10 in five_position_bits and pattern[five_position_bits.index(10)] != "-":
            raise ValueError(f"E5 is ON, so its mapped position must be '-': {pattern!r}")
        positions = zip(five_position_bits, pattern)
        closed = "1"
    elif len(pattern) == 9 and set(pattern) <= set("01") and not e5_is_on:
        # T1 uses E9. T2 uses E5. Front holes keep the standard pad order.
        positions = zip((7, 10, 6, 5, 4, 3, 2, 1, 0), pattern)
        closed = "1"
    elif len(pattern) == 8 and set(pattern) <= set("CO?") and e5_is_on:
        # E9, E10, E6, E7, E4, E2, E1, E0. E5 is the separate ON pad.
        positions = zip((7, 6, 5, 4, 3, 2, 1, 0), pattern.replace("?", "-"))
        closed = "C"
    elif (len(pattern) == 11 and pattern[2] == pattern[6] == " "
          and set(pattern[:2] + pattern[3:6] + pattern[7:]) <= set("CO-")):
        positions = ((bit, pattern[index]) for bit, index in
                     enumerate((10, 9, 8, 7, 5, 4, 3, 1, 0)))
        closed = "C"
    else:
        raise ValueError(f"Invalid fingering pattern: {pattern!r}")

    value = 0
    mask = 0
    for bit, state in positions:
        if state != "-":
            mask |= 1 << bit
        if state == closed:
            value |= 1 << bit
    return 0x80000000 | (value << 16) | mask


def generate_header():
    lines = [
        "#pragma once",
        "",
        "// Generated by fingerings.py. Edit that file to change presets.",
        "// Fingering data and generator adapted from OpenPipe and its contributors.",
        "// Designed & Developed by OpenPipe (www.openpipe.cc).",
        "// Upstream: https://github.com/openpipelabs/OpenPipeLibrary",
        "// Modified for OPENPIPE2026 Teensy and XIAO, 2026-11-28. See LICENSE.",
        "",
    ]
    definitions = {}
    for index, entry in enumerate(PRESETS):
        preset, e5_is_on, *mapping = entry
        five_position_bits = mapping[0] if mapping else OHMI_FIVE_PAD_BITS
        name, base, tonic, drone, *rows = preset
        symbol = "FINGERING_" + "_".join(name.upper().replace("(", "").replace(")", "").replace("-", " ").split())
        if not symbol.isascii() or not symbol.isidentifier() or symbol in definitions:
            raise ValueError(f"Choose a unique preset name using letters, numbers and spaces: {name!r}")
        if not all(0 <= note <= 127 for note in (base, tonic, drone)):
            raise ValueError(f"{name}: MIDI notes must be between 0 and 127.")
        if e5_is_on:
            definitions[symbol] = "ON"
        elif len(rows[0][1][0]) == 5 and 10 not in five_position_bits:
            definitions[symbol] = "not used"
        else:
            definitions[symbol] = "note (lower thumb T2)" if len(rows[0][1][0]) == 9 else "note (finger 4)"
        lines += [
            f"// {name}",
            f'const char fingering_name_{index}[] = {{"{name}"}};',
            f"const unsigned long fingering_table_{index}[] = {{",
            f"    {base}, {tonic}, {drone},",
        ]
        for offset, patterns in rows:
            if not 0 <= offset <= 127 - base or not patterns or isinstance(patterns, str):
                raise ValueError(f"{name}: invalid pitch or pattern tuple: {(offset, patterns)!r}")
            encoded = [encode_pattern(pattern, e5_is_on, five_position_bits) for pattern in patterns]
            encoded.append(offset << 24)
            lines.append("    " + ", ".join(f"0x{word:08X}" for word in encoded) + ",")
        lines += ["    0xFFFFFFFF", "};", ""]

    for index, (symbol, role) in enumerate(definitions.items()):
        lines.append(f"#define {symbol} {index}  // E5 = {role}")
    lines += [
        "",
        "typedef struct {",
        "    char* name;",
        "    unsigned long* table;",
        "} fingering_t;",
        "",
        f"#define TOTAL_FINGERINGS {len(PRESETS)}",
        "constexpr bool FINGERING_USES_ON_SENSOR[TOTAL_FINGERINGS] = {",
        "    " + ", ".join(str(entry[1]).lower() for entry in PRESETS),
        "};",
        "const fingering_t fingerings[TOTAL_FINGERINGS] = {",
    ]
    for index in range(len(PRESETS)):
        lines.append(f"    {{(char*)fingering_name_{index}, (unsigned long*)fingering_table_{index}}},")
    return "\n".join(lines + ["};", ""])


if __name__ == "__main__":
    output = Path(__file__).resolve().parent / "src" / "Fingerings.h"
    output.write_text(generate_header(), encoding="utf-8")
    print(f"Generated {output}")
