#pragma once

#include <stdint.h>
#include <stddef.h>

struct AudioSample {
  const int16_t *pcm;
  uint32_t frames;
  float rootHz;
};

constexpr uint32_t SAMPLE_RATE = 44100;
extern const AudioSample chanterSamples[8];
extern const AudioSample tenorRecoderSamples[27];
// A drone, D drone, low D drone.
extern const AudioSample droneSamples[3];
extern const AudioSample classicHighlandSamples[1];
extern const AudioSample classicHighlandDrone;

struct AudioBank {
  const AudioSample *chanter;
  size_t count;
  const AudioSample *drones;
  bool classicHighland;
};
