// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <Arduino.h>
#include <Adafruit_TLV320DAC3100.h>
#include <ESP_I2S.h>
#include <Wire.h>
#include <math.h>

#include "Headphones.h"

namespace {
constexpr uint8_t BCLK_PIN = 4;
constexpr uint8_t WS_PIN = 5;
constexpr uint8_t DATA_PIN = 6;
constexpr uint8_t RESET_PIN = 7;
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint32_t PHASE_ONE = 1U << 16;
constexpr size_t BUFFER_FRAMES = 128;
constexpr int32_t GAIN_ONE = 32768;
constexpr int32_t CHANTER_LEVEL = GAIN_ONE * 60 / 100;

struct Voice {
  const AudioSample *sample = nullptr;
  uint32_t phase = 0;
  uint32_t increment = 0;
};

I2SClass audio;
Adafruit_TLV320DAC3100 codec;
Voice chanter, drone;
const AudioBank *instrumentBank = nullptr;
int8_t chanterTranspose = 0;
uint8_t selectedNote = NO_NOTE;
int32_t masterTarget = 0, droneTarget = 0;
int32_t masterGain = 0, droneGain = 0, chanterGain = 0;
uint32_t frames[BUFFER_FRAMES];
size_t pendingOffset = 0, pendingBytes = 0;

float noteHz(uint8_t note) {
  return 440.0f * powf(2.0f, (int(note) - 69) / 12.0f);
}

void selectVoice(Voice &voice, const AudioSample &sample, float hz) {
  voice.sample = &sample;
  voice.phase = 0;
  voice.increment = uint32_t(hz / sample.rootHz * PHASE_ONE + 0.5f);
}

int32_t nextSample(Voice &voice) {
  if (!voice.sample) return 0;
  const AudioSample &s = *voice.sample;
  const uint32_t i = voice.phase >> 16;
  const int32_t fraction = (voice.phase >> 8) & 255;
  const int32_t a = s.pcm[i];
  const int32_t b = s.pcm[i + 1 == s.frames ? 0 : i + 1];
  voice.phase += voice.increment;
  const uint32_t end = s.frames * PHASE_ONE;
  while (voice.phase >= end) voice.phase -= end;
  return a + ((b - a) * fraction) / 256;
}

int32_t ramp(int32_t value, int32_t target) {
  const int32_t error = target - value;
  return abs(error) < 64 ? target : value + error / 64;
}

int32_t knobGain(uint16_t adc, int32_t maxGain) {
  if (adc <= 8) return 0;
  const int32_t linear = adc * maxGain / 1023;
  return linear * adc / 1023;
}
}

void setHeadphoneBank(uint8_t tonic, const AudioBank &bank, int8_t transpose, uint8_t droneNote) {
  instrumentBank = &bank;
  chanterTranspose = transpose;
  selectedNote = NO_NOTE;
  chanter = Voice{};
  chanterGain = 0;
  droneGain = 0;
  selectVoice(drone, *bank.drone, noteHz(droneNote == OpenPipeConfig::NONE ? (tonic >= 24 ? tonic - 24 : tonic % 12) : droneNote));
}

static TwoWire *bus = &Wire;
void selectDacBus(bool split) {
  if (split) {
    bus = &Wire1;
    bus->begin(11, 12, 100000);
    bus->setTimeOut(20);
  }
}
TwoWire &dacWire() { return *bus; }

static uint8_t startupWireError = 0;
uint8_t dacStartupWireError() { return startupWireError; }

void holdHeadphonesInReset() {
  pinMode(RESET_PIN, OUTPUT);
  digitalWrite(RESET_PIN, LOW);
}

OpenPipeConfig::AudioStatus beginHeadphones(uint8_t tonic, const AudioBank &bank) {
  digitalWrite(RESET_PIN, HIGH);
  delay(10);
  bus->beginTransmission(0x18);
  startupWireError = bus->endTransmission();
  if (startupWireError != 0) return OpenPipeConfig::AUDIO_NOT_DETECTED;
  if (!codec.begin(0x18, bus)) return OpenPipeConfig::AUDIO_SETUP_FAILED;
  audio.setPins(BCLK_PIN, WS_PIN, DATA_PIN);
  if (!audio.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }

  const bool ready = codec.reset()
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
  if (!ready) {
    audio.end();
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }
  pendingOffset = pendingBytes = 0;
  setHeadphoneBank(tonic, bank, 0);
  return OpenPipeConfig::AUDIO_READY;
}

bool serviceHeadphones(uint8_t note, bool droneOn) {
  if (note != selectedNote) {
    selectedNote = note;
    if (note != NO_NOTE) {
      const uint8_t localNote = constrain(int(note) + chanterTranspose, 0, 127);
      selectVoice(chanter, nearestChanterSample(*instrumentBank, localNote), noteHz(localNote));
      chanterGain = 0;
    }
  }
  if (!pendingBytes) {
    for (size_t i = 0; i < BUFFER_FRAMES; ++i) {
      masterGain = ramp(masterGain, masterTarget);
      droneGain = ramp(droneGain, droneOn ? droneTarget : 0);
      chanterGain = ramp(chanterGain, note != NO_NOTE ? CHANTER_LEVEL : 0);
      const int32_t tune = chanterGain ? nextSample(chanter) : 0;
      const int32_t droneTone = droneGain ? nextSample(drone) : 0;
      const int32_t mix = (tune * chanterGain + droneTone * droneGain) / GAIN_ONE;
      const uint16_t pcm = uint16_t((mix * masterGain) / GAIN_ONE);
      frames[i] = (uint32_t(pcm) << 16) | pcm;
    }
    pendingOffset = 0;
    pendingBytes = sizeof(frames);
  }

  size_t written = 0;
  const esp_err_t result = i2s_channel_write(audio.txChan(),
      reinterpret_cast<const uint8_t *>(frames) + pendingOffset, pendingBytes, &written, 0);
  pendingOffset += written;
  pendingBytes -= written;
  if (result == ESP_OK || result == ESP_ERR_TIMEOUT) return true;
  audio.end();
  return false;
}

void setHeadphoneControls(uint16_t master, uint16_t droneLevel) {
  masterTarget = knobGain(master, GAIN_ONE);
  droneTarget = knobGain(droneLevel, GAIN_ONE * 35 / 100);
}
