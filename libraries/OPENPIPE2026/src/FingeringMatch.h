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
