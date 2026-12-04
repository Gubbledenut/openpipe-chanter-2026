#include <Arduino.h>
#if defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41)
#include <Wire.h>
#include <Arduino.h>
#include <Audio.h>
#include <math.h>

#include "ChanterAudio.h"

// Playback adapted from the local XIAO Audio sample player.
namespace {
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint32_t PHASE_ONE = 1U << 16;
constexpr int32_t GAIN_ONE = 32768;
constexpr int32_t CHANTER_LEVEL = GAIN_ONE * 60 / 100;
constexpr uint32_t ATTACK_TARGET = uint32_t(CHANTER_LEVEL) << 16;
constexpr uint32_t MIN_ATTACK_FRAMES = SAMPLE_RATE * 3 / 1000;
constexpr uint32_t MAX_ATTACK_FRAMES = SAMPLE_RATE * 50 / 1000;

struct Voice {
  const AudioSample *sample = nullptr;
  uint32_t phase = 0;
  uint32_t increment = 0;
};

Voice chanter, drone, lowDrone;
const AudioSample *instrumentSamples = nullptr;
size_t instrumentSampleCount = 0;
uint8_t selectedNote = NO_NOTE;
bool noteOn = false;
bool dronesOn = false;
bool recorderMode = false;
uint32_t attackStep = ATTACK_TARGET / MIN_ATTACK_FRAMES + 1;
uint32_t noteAttackStep = attackStep;
uint32_t attackLevel = 0;
int32_t masterTarget = 0, droneTarget = 0;
int32_t masterGain = 0, droneGain = 0, chanterGain = 0;

float noteHz(uint8_t note) {
  return 440.0f * powf(2.0f, (int(note) - 69) / 12.0f);
}

void selectVoice(Voice &voice, const AudioSample &sample, float hz) {
  voice.sample = &sample;
  voice.phase = 0;
  voice.increment = uint32_t(hz / sample.rootHz * PHASE_ONE + 0.5f);
}

int32_t nextSample(Voice &voice) {
  if (!voice.sample) {
    return 0;
  }
  const AudioSample &s = *voice.sample;
  const uint32_t i = voice.phase >> 16;
  const int32_t fraction = (voice.phase >> 8) & 255;
  const int32_t a = s.pcm[i];
  const int32_t b = s.pcm[i + 1 == s.frames ? 0 : i + 1];
  voice.phase += voice.increment;
  const uint32_t end = s.frames * PHASE_ONE;
  while (voice.phase >= end) {
    voice.phase -= end;
  }
  return a + ((b - a) * fraction) / 256;
}

int32_t ramp(int32_t value, int32_t target) {
  const int32_t error = target - value;
  return abs(error) < 64 ? target : value + error / 64;
}

int32_t knobGain(uint16_t adc, int32_t maxGain) {
  if (adc <= 8) {
    return 0;
  }
  // Square the knob position for a finer adjustment at quiet levels.
  const int32_t linear = adc * maxGain / 1023;
  return linear * adc / 1023;
}

void selectChanter(uint8_t note) {
  const float hz = noteHz(note);
  const AudioSample *best = &instrumentSamples[0];
  float bestDistance = INFINITY;
  for (size_t i = 0; i < instrumentSampleCount; ++i) {
    const AudioSample &candidate = instrumentSamples[i];
    // The larger ratio is the distance in either direction on a pitch scale.
    const float ratio = hz / candidate.rootHz;
    const float distance = ratio >= 1.0f ? ratio : 1.0f / ratio;
    if (distance < bestDistance) {
      best = &candidate;
      bestDistance = distance;
    }
  }
  selectVoice(chanter, *best, hz);
  chanterGain = 0;
  attackLevel = 0;
  noteAttackStep = attackStep;
}

class ChanterStream : public AudioStream {
public:
  ChanterStream() : AudioStream(0, nullptr) {}

  void update() override {
    audio_block_t *block = allocate();
    if (!block) {
      return;
    }
    for (unsigned i = 0; i < AUDIO_BLOCK_SAMPLES; ++i) {
      masterGain = ramp(masterGain, masterTarget);
      droneGain = ramp(droneGain, dronesOn ? droneTarget : 0);
      if (recorderMode && noteOn) {
        attackLevel = min(attackLevel + noteAttackStep, ATTACK_TARGET);
        chanterGain = attackLevel >> 16;
      } else {
        chanterGain = ramp(chanterGain, noteOn ? CHANTER_LEVEL : 0);
      }
      const int32_t tune = chanterGain ? nextSample(chanter) : 0;
      int32_t droneTone = droneGain ? nextSample(drone) : 0;
      if (lowDrone.sample && droneGain) {
        droneTone = (2 * droneTone + nextSample(lowDrone)) / 3;
      }
      const int32_t mix = (tune * chanterGain + droneTone * droneGain) / GAIN_ONE;
      block->data[i] = (mix * masterGain) / GAIN_ONE;
    }
    transmit(block);
    release(block);
  }
};


}

static void retuneDrones(uint8_t tonic, const AudioBank &bank) {
  const AudioSample *droneBank = bank.drones;
  drone = Voice{};
  lowDrone = Voice{};
  droneGain = 0;
  if (droneBank) {
    const uint8_t pitchClass = tonic % 12;
    if (bank.classicHighland) {
      selectVoice(drone, droneBank[0], noteHz(36 + pitchClass));  // One drone in octave 2.
    } else if (pitchClass == 9) {
      selectVoice(drone, droneBank[0], noteHz(57));
    } else {
      selectVoice(drone, droneBank[1], noteHz(48 + pitchClass));
      selectVoice(lowDrone, droneBank[2], noteHz(36 + pitchClass));
    }
  }
}

void setChanterDroneTonic(uint8_t tonic, const AudioBank &bank) {
  AudioNoInterrupts();
  retuneDrones(tonic, bank);
  AudioInterrupts();
}

void setChanterBank(uint8_t tonic, const AudioBank &bank) {
  AudioNoInterrupts();
  recorderMode = bank.drones == nullptr;
  instrumentSamples = bank.chanter;
  instrumentSampleCount = bank.count;
  selectedNote = NO_NOTE;
  noteOn = false;
  chanter = Voice{};
  chanterGain = 0;
  droneTarget = 0;
  retuneDrones(tonic, bank);
  AudioInterrupts();
}

OpenPipeConfig::AudioStatus beginChanterAudio(uint8_t tonic, const AudioBank &bank) {
  static_assert(AUDIO_SAMPLE_RATE_EXACT == SAMPLE_RATE, "Sample rate must match the recordings.");
  // The SGTL5000 needs the I2S master clock before it responds on I2C.
  static AudioOutputI2S output;
  delayMicroseconds(10);
  constexpr uint8_t codecAddress = 0x0A;
  Wire.beginTransmission(codecAddress);
  if (Wire.endTransmission() != 0) return OpenPipeConfig::AUDIO_NOT_DETECTED;

  static ChanterStream source;
  static AudioConnection left(source, 0, output, 0);
  static AudioConnection right(source, 0, output, 1);
  AudioMemory(8);
  static AudioControlSGTL5000 codec;
  if (!codec.enable() || !codec.volume(0.35f)) return OpenPipeConfig::AUDIO_SETUP_FAILED;
  setChanterBank(tonic, bank);
  return OpenPipeConfig::AUDIO_READY;
}

void serviceChanterAudio(uint8_t note, bool droneOn) {
  if (note == selectedNote && droneOn == dronesOn) {
    return;
  }

  // The Teensy Audio update interrupt consumes the voice and gain state.
  AudioNoInterrupts();
  if (note != selectedNote && note != NO_NOTE) {
    selectChanter(note);
  }
  selectedNote = note;
  noteOn = note != NO_NOTE;
  dronesOn = droneOn;
  AudioInterrupts();
}

void setChanterControls(uint16_t master, uint16_t expression) {
  const int32_t nextMaster = knobGain(master, GAIN_ONE);
  const int32_t nextDrone = recorderMode ? 0 : knobGain(expression, GAIN_ONE * 35 / 100);
  const uint32_t frames = MIN_ATTACK_FRAMES +
      uint32_t(expression) * (MAX_ATTACK_FRAMES - MIN_ATTACK_FRAMES) / 1023;
  const uint32_t nextAttackStep = (ATTACK_TARGET + frames - 1) / frames;
  AudioNoInterrupts();
  masterTarget = nextMaster;
  droneTarget = nextDrone;
  attackStep = nextAttackStep;
  AudioInterrupts();
}

#endif
