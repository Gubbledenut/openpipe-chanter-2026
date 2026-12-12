// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include "Wire.h"
extern bool codecBegins, codecConfigures;
constexpr int TLV320DAC3100_FORMAT_I2S = 0;
constexpr int TLV320DAC3100_DATA_LEN_16 = 0;
constexpr int TLV320DAC3100_CODEC_CLKIN_PLL = 0;
constexpr int TLV320DAC3100_PLL_CLKIN_BCLK = 0;
constexpr int TLV320_DAC_PATH_NORMAL = 0;
constexpr int TLV320_VOLUME_STEP_1SAMPLE = 0;
constexpr int TLV320_DAC_ROUTE_MIXER = 0;
constexpr int TLV320_HP_COMMON_1_35V = 0;
constexpr int TLV320_VOL_INDEPENDENT = 0;
class Adafruit_TLV320DAC3100 {
 public:
  bool begin(int, FakeWire *) { return codecBegins; }
#define CODEC_METHOD(name) template <typename... Args> bool name(Args...) { return codecConfigures; }
  CODEC_METHOD(reset)
  CODEC_METHOD(setCodecInterface)
  CODEC_METHOD(setCodecClockInput)
  CODEC_METHOD(setPLLClockInput)
  CODEC_METHOD(setPLLValues)
  CODEC_METHOD(setNDAC)
  CODEC_METHOD(setMDAC)
  CODEC_METHOD(setDOSR)
  CODEC_METHOD(powerPLL)
  CODEC_METHOD(setDACDataPath)
  CODEC_METHOD(configureAnalogInputs)
  CODEC_METHOD(enableSpeaker)
  CODEC_METHOD(setChannelVolume)
  CODEC_METHOD(configureHeadphoneDriver)
  CODEC_METHOD(configureHPL_PGA)
  CODEC_METHOD(configureHPR_PGA)
  CODEC_METHOD(setHPLVolume)
  CODEC_METHOD(setHPRVolume)
  CODEC_METHOD(setDACVolumeControl)
#undef CODEC_METHOD
};
