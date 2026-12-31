// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include <stdint.h>

// First matching pattern wins. Each group ends with a MIDI offset.
inline uint8_t openPipeNoteForTouch(const unsigned long *table, unsigned int touch) {
  const unsigned long *row = table + 3;
  for (; *row != 0xFFFFFFFFUL; ++row) {
    const unsigned long pattern = *row;
    if ((pattern & 0x80000000UL) &&
        (touch & (pattern & 0xFFFFUL)) == ((pattern & 0x7FFFFFFFUL) >> 16)) {
      while (*row & 0x80000000UL) {
        ++row;
      }
      return uint8_t(table[0] + (*row >> 24));
    }
  }
  return 0xFF;
}

// Translate physical ELE0=T1, ELE1..7=front, ELE8=T2 into the established
// wire protocol. 4-hole Highland uses the old T2 bit for its fourth finger.
inline uint16_t openPipeSequentialMask(uint16_t pads, bool four) {
  uint16_t result = (pads & 1u) << 7;
  if (four) {
    return result | ((pads & 2u) << 2) | (pads & 4u) |
      ((pads & 8u) >> 2) | ((pads & 16u) << 6);
  }
  for (unsigned i=1; i<=7; ++i) if (pads & (1u<<i)) result |= 1u<<(7-i);
  return result | ((pads & 256u) << 2);
}
