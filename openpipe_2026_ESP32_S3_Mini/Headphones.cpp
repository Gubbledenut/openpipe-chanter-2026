#include <Arduino.h>
#include <Adafruit_TLV320DAC3100.h>
#include <driver/i2s_std.h>
#include <math.h>

#include "Headphones.h"
#include <Wire.h>
#include "Samples.h"

namespace {
constexpr uint8_t RESET_PIN = 18;
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint32_t PHASE_ONE = 1U << 16;
constexpr uint8_t BUFFER_FRAMES = 32;
constexpr int32_t GAIN_ONE = 32768;
constexpr int32_t CHANTER_LEVEL = GAIN_ONE * 60 / 100;

struct Voice {
  const AudioSample *sample = nullptr;
  uint32_t phase = 0;
  uint32_t increment = 0;
};

i2s_chan_handle_t audio = nullptr;
uint16_t outputFrames[BUFFER_FRAMES][2];
size_t pendingOffset = sizeof(outputFrames);
Adafruit_TLV320DAC3100 codec;
Voice chanter, drone;
bool audioReady = false;
const AudioBank *instrumentBank = nullptr;
int8_t chanterTranspose = 0;
uint8_t selectedNote = NO_NOTE;
int32_t masterTarget = GAIN_ONE * 65 / 100;
int32_t droneTarget = GAIN_ONE * 18 / 100;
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
  if (adc <= 8) return 0;
  // Square the 10-bit input for finer control at quiet levels.
  const int32_t linear = adc * maxGain / 1023;
  return linear * adc / 1023;
}

void selectChanter(uint8_t note) {
  const uint8_t localNote = constrain(int(note) + chanterTranspose, 0, 127);
  selectVoice(chanter, nearestChanterSample(*instrumentBank, localNote), noteHz(localNote));
  chanterGain = 0;
}
}

static void retuneDrone(uint8_t tonic, const AudioBank &bank) {
  droneGain = 0;
  selectVoice(drone, *bank.drone, noteHz(tonic >= 24 ? tonic - 24 : tonic % 12));
}

void setHeadphoneBank(uint8_t tonic, const AudioBank &bank, int8_t transpose) {
  instrumentBank = &bank;
  chanterTranspose = transpose;
  selectedNote = NO_NOTE;
  chanter = Voice{};
  chanterGain = 0;
  retuneDrone(tonic, bank);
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
  i2s_chan_config_t channel = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
  channel.dma_desc_num = 3;
  channel.dma_frame_num = 64;
  channel.auto_clear = true;
  i2s_std_config_t format{};
  format.clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(SAMPLE_RATE);
  format.slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(
      I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  format.gpio_cfg.mclk = GPIO_NUM_NC;
  format.gpio_cfg.bclk = GPIO_NUM_15;
  format.gpio_cfg.ws = GPIO_NUM_16;
  format.gpio_cfg.dout = GPIO_NUM_17;
  format.gpio_cfg.din = GPIO_NUM_NC;
  if (i2s_new_channel(&channel, &audio, nullptr) != ESP_OK) {
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }
  if (i2s_channel_init_std_mode(audio, &format) != ESP_OK ||
      i2s_channel_enable(audio) != ESP_OK) {
    i2s_del_channel(audio);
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
    i2s_channel_disable(audio);
    i2s_del_channel(audio);
    return OpenPipeConfig::AUDIO_SETUP_FAILED;
  }

  setHeadphoneBank(tonic, bank);
  return OpenPipeConfig::AUDIO_READY;
}

void setHeadphoneControls(uint16_t master, uint16_t droneLevel) {
  masterTarget = knobGain(master, GAIN_ONE);
  droneTarget = knobGain(droneLevel, GAIN_ONE * 35 / 100);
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
  // Retain unwritten audio when DMA is full. A zero timeout keeps MIDI responsive.
  if (pendingOffset == sizeof(outputFrames)) {
    for (auto &frame : outputFrames) {
      masterGain = ramp(masterGain, masterTarget);
      droneGain = ramp(droneGain, droneOn ? droneTarget : 0);
      chanterGain = ramp(chanterGain, note != NO_NOTE ? CHANTER_LEVEL : 0);
      const int32_t tune = chanterGain ? nextSample(chanter) : 0;
      const int32_t droneTone = droneGain ? nextSample(drone) : 0;
      const int32_t mix = (tune * chanterGain + droneTone * droneGain) / GAIN_ONE;
      frame[0] = frame[1] = uint16_t((mix * masterGain) / GAIN_ONE);
    }
    pendingOffset = 0;
  }
  size_t written = 0;
  const auto *bytes = reinterpret_cast<const uint8_t *>(outputFrames);
  i2s_channel_write(audio, bytes + pendingOffset,
                    sizeof(outputFrames) - pendingOffset, &written, 0);
  pendingOffset += written;
}
