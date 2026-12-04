#pragma once

#include <stdint.h>
#include <stddef.h>

struct AudioSample {
  const int16_t *pcm;
  uint32_t frames;
  float rootHz;
};

constexpr uint32_t SAMPLE_RATE = 44100;
extern const AudioSample classicHighlandSamples[1];
extern const AudioSample classicHighlandDrone;

struct AudioBank {
  const AudioSample *chanter;
  const AudioSample *drone;
};
