// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include <stdint.h>
#include <stddef.h>

struct AudioSample {
  const int16_t *pcm;
  uint32_t frames;
  float rootHz;
};

struct ChanterSample {
  AudioSample audio;
  uint8_t midiNote;
};

constexpr uint32_t SAMPLE_RATE = 44100;

struct AudioBank {
  const ChanterSample *chanter;
  size_t chanterCount;
  const AudioSample *drone;
};

constexpr uint8_t DEFAULT_SOUND_BANK = 3;  // OpenPipe Great Highland Bagpipe
constexpr uint16_t AUDIO_BANK_MASK = 0x1F8;  // Bank IDs 3 through 8.
const AudioBank &audioBank(uint8_t id);

inline const AudioSample &nearestChanterSample(const AudioBank &bank, uint8_t note) {
  size_t nearest = 0;
  int bestDistance = 128;
  for (size_t i = 0; i < bank.chanterCount; ++i) {
    int distance = int(note) - bank.chanter[i].midiNote;
    if (distance < 0) distance = -distance;
    if (distance < bestDistance) {
      nearest = i;
      bestDistance = distance;
    }
  }
  return bank.chanter[nearest].audio;
}
