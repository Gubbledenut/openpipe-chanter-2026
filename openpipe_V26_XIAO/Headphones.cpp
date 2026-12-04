#include <Arduino.h>
#include <Adafruit_TLV320DAC3100.h>
#include <I2S.h>
#include <math.h>

#include "Headphones.h"
#include <Wire.h>
#include "Samples.h"

namespace {
constexpr uint8_t BCLK_PIN = 0;    // XIAO D6; WSEL uses GPIO1 (D7).
constexpr uint8_t DATA_PIN = 2;    // XIAO D8
constexpr uint8_t RESET_PIN = 4;   // XIAO D9
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint32_t PHASE_ONE = 1U << 16;
constexpr uint8_t BUFFER_FRAMES = 32;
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

I2S audio(OUTPUT);
Adafruit_TLV320DAC3100 codec;
Voice chanter, drone, lowDrone;
bool audioReady = false;
bool recorderMode = false;
uint32_t attackStep = ATTACK_TARGET / MIN_ATTACK_FRAMES + 1;
uint32_t noteAttackStep = attackStep;
uint32_t attackLevel = 0;
const AudioSample *instrumentSamples = nullptr;
size_t instrumentSampleCount = 0;
uint8_t selectedNote = NO_NOTE;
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
      selectVoice(drone, droneBank[0], noteHz(57));  // A3
    } else {
      selectVoice(drone, droneBank[1], noteHz(48 + pitchClass));
      selectVoice(lowDrone, droneBank[2], noteHz(36 + pitchClass));
    }
  }
}

void setHeadphoneDroneTonic(uint8_t tonic, const AudioBank &bank) {
  retuneDrones(tonic, bank);
}

void setHeadphoneBank(uint8_t tonic, const AudioBank &bank) {
  recorderMode = bank.drones == nullptr;
  instrumentSamples = bank.chanter;
  instrumentSampleCount = bank.count;
  selectedNote = NO_NOTE;
  chanter = Voice{};
  chanterGain = 0;
  droneTarget = 0;
  retuneDrones(tonic, bank);
}

OpenPipeConfig::AudioStatus beginHeadphones(uint8_t tonic, const AudioBank &bank) {
  pinMode(RESET_PIN, OUTPUT);
  digitalWrite(RESET_PIN, LOW);
  delay(2);
  digitalWrite(RESET_PIN, HIGH);
  delay(10);

  constexpr uint8_t codecAddress = 0x18;
  Wire.beginTransmission(codecAddress);
  if (Wire.endTransmission() != 0) return OpenPipeConfig::AUDIO_NOT_DETECTED;
  if (!codec.begin()) return OpenPipeConfig::AUDIO_SETUP_FAILED;
  if (!audio.setBCLK(BCLK_PIN) || !audio.setDATA(DATA_PIN) ||
      !audio.setBitsPerSample(16) || !audio.setBuffers(3, BUFFER_FRAMES) ||
      !audio.begin(SAMPLE_RATE)) {
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }

  // BCK = 32 * Fs. PLL x64, then divide by 8 * 2 * 128 to obtain Fs.
  audioReady = codec.reset()
      && codec.setCodecInterface(TLV320DAC3100_FORMAT_I2S, TLV320DAC3100_DATA_LEN_16)
      && codec.setCodecClockInput(TLV320DAC3100_CODEC_CLKIN_PLL)
      && codec.setPLLClockInput(TLV320DAC3100_PLL_CLKIN_BCLK)
      && codec.setPLLValues(1, 2, 32, 0)
      && codec.setNDAC(true, 8) && codec.setMDAC(true, 2) && codec.setDOSR(128)
      && codec.powerPLL(true)
      && codec.setDACDataPath(true, true, TLV320_DAC_PATH_NORMAL,
                              TLV320_DAC_PATH_NORMAL, TLV320_VOLUME_STEP_1SAMPLE)
      && codec.configureAnalogInputs(TLV320_DAC_ROUTE_MIXER, TLV320_DAC_ROUTE_MIXER,
                                     false, false, false, false)
      && codec.enableSpeaker(false)
      && codec.setChannelVolume(false, -9.0f) && codec.setChannelVolume(true, -9.0f)
      && codec.configureHeadphoneDriver(true, true, TLV320_HP_COMMON_1_35V, false)
      && codec.configureHPL_PGA(0, true) && codec.configureHPR_PGA(0, true)
      && codec.setHPLVolume(true, 0) && codec.setHPRVolume(true, 0)
      && codec.setDACVolumeControl(false, false, TLV320_VOL_INDEPENDENT);
  if (!audioReady) {
    audio.end();
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }

  setHeadphoneBank(tonic, bank);
  return OpenPipeConfig::AUDIO_READY;
}

void serviceHeadphones(uint8_t note, bool droneOn) {
  if (!audioReady) {
    return;
  }
  if (note != selectedNote) {
    selectedNote = note;
    if (note != NO_NOTE) {
      selectChanter(note);
    }
  }
  // A bounded nonblocking fill keeps the touch scanner and USB MIDI responsive.
  const int frames = min(int(BUFFER_FRAMES), audio.availableForWrite() / 4);
  for (int i = 0; i < frames; ++i) {
    masterGain = ramp(masterGain, masterTarget);
    droneGain = ramp(droneGain, droneOn ? droneTarget : 0);
    if (recorderMode && note != NO_NOTE) {
      attackLevel = min(attackLevel + noteAttackStep, ATTACK_TARGET);
      chanterGain = attackLevel >> 16;
    } else {
      chanterGain = ramp(chanterGain, note != NO_NOTE ? CHANTER_LEVEL : 0);
    }
    const int32_t tune = chanterGain ? nextSample(chanter) : 0;
    int32_t droneTone = droneGain ? nextSample(drone) : 0;
    if (lowDrone.sample && droneGain) {
      droneTone = (2 * droneTone + nextSample(lowDrone)) / 3;
    }
    const int32_t mix = (tune * chanterGain + droneTone * droneGain) / GAIN_ONE;
    const uint16_t pcm = uint16_t((mix * masterGain) / GAIN_ONE);
    const uint32_t stereo = (uint32_t(pcm) << 16) | pcm;
    audio.write(int32_t(stereo), false);
  }
}

void setHeadphoneControls(uint16_t master, uint16_t expression) {
  const int32_t nextMaster = knobGain(master, GAIN_ONE);
  const int32_t nextDrone = recorderMode ? 0 : knobGain(expression, GAIN_ONE * 35 / 100);
  const uint32_t frames = MIN_ATTACK_FRAMES +
      uint32_t(expression) * (MAX_ATTACK_FRAMES - MIN_ATTACK_FRAMES) / 1023;
  const uint32_t nextAttackStep = (ATTACK_TARGET + frames - 1) / frames;
  masterTarget = nextMaster;
  droneTarget = nextDrone;
  attackStep = nextAttackStep;
}
