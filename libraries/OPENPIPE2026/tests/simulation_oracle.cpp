#include <cstdio>
#include "../src/Fingerings.h"
#include "../src/FingeringMatch.h"

int main() {
  std::printf("[");
  for (int preset = 0; preset < TOTAL_FINGERINGS; ++preset) {
    std::printf("%s[", preset ? "," : "");
    for (unsigned int mask = 0; mask < 2048; ++mask) {
      const unsigned int note = FINGERING_USES_ON_SENSOR[preset] && !(mask & (1 << 10))
        ? 255 : openPipeNoteForTouch(fingerings[preset].table, mask);
      std::printf("%s%u", mask ? "," : "", note);
    }
    std::printf("]");
  }
  std::printf("]");
}
