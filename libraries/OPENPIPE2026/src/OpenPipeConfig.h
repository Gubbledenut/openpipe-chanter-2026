// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include <Arduino.h>
#include "BreathControl.h"

namespace OpenPipeConfig {
enum Variant : uint8_t { TEENSY_MIDI = 0, XIAO_MIDI, TEENSY_AUDIO, XIAO_AUDIO, TEENSY_LC_MIDI,
  TEENSY_35_MIDI, TEENSY_36_MIDI, TEENSY_41_MIDI, TEENSY_41_AUDIO, ESP32S3_AUDIO, ESP32S3_MIDI,
  PICO2W_AUDIO, XIAO_NRF52840_PLUS_AUDIO, XIAO_NRF52840_PLUS_MIDI, ESP32S3_BREATH_AUDIO,
  PICO2W_WIRELESS = 15
};
enum Command : uint8_t { GET = 1, NAME = 2, APPLY = 3, SAVE = 4, SOUND_GET = 5, SOUND_APPLY = 6, ENTER_UPDATE = 7, TONIC_APPLY = 8, TOUCH_GET = 9, LAYOUT_GET = 10, LAYOUT_SET = 11, DRONE_APPLY = 12, BREATH_GET = 13, BREATH_SET = 14, BREATH_SAVE = 15, LATENCY = 16, HOLD_SET = 17, BREATH_RANGE_APPLY = 19, BREATH_RANGE_SAVE = 20 };
constexpr uint8_t FEATURE_BREATH_CONTROL = 1;
enum Layout : uint8_t { STANDARD = 0, OHMI = 1 };
enum AudioStatus : uint8_t { AUDIO_UNSUPPORTED, AUDIO_NOT_DETECTED, AUDIO_READY, AUDIO_SETUP_FAILED };
constexpr uint8_t NONE = 127;
constexpr uint8_t MAX_FRAME = 64;
#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO)
constexpr uint8_t FIRMWARE_VERSION[] = {26, 3, 25};
#else
constexpr uint8_t FIRMWARE_VERSION[] = {26, 3, 22};
#endif
constexpr uint8_t LEGACY_VERSION[] = {26, 3, 15};
uint8_t filterNote(uint8_t raw, bool gate, uint32_t now);
constexpr char FIRMWARE_VERSION_SUFFIX = '\0';

// MIDI 0x7D is the non-commercial manufacturer ID.
constexpr uint8_t PREFIX[] = {0xF0, 0x7D, 'O', 'P', 0x26, 1};

void begin(uint8_t defaultPreset, Variant sketch);
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
bool settingsStorageReady();
#endif
uint8_t current();
bool breathMode();
void attachBreath(BreathControl &control);
void configureBreathStorage(bool (*read)(uint8_t &), bool (*write)(uint8_t));
void poll();
#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_SEEED_XIAO_RP2040)
#define OPENPIPE_FUNCTION_BUTTON
struct FunctionSettings {
  enum Action : uint8_t { Disabled, Drone, NextBank, Panic, PreviousBank, NextPreset,
                          PreviousPreset, Activation, Up, Down, Control, Calibrate,
                          MasterDown, MasterUp, DroneDown, DroneUp };
  // Single, double, hold, then their respective CC numbers.
  uint8_t values[6]={Drone,NextBank,Panic,16,17,18};
  uint8_t extra[2][6]={{NextBank,PreviousBank,Activation,19,20,21},
                        {NextPreset,PreviousPreset,Disabled,22,23,24}};
  uint8_t count=1, pressMask=0;
  uint8_t *assignments(uint8_t index) { return index ? extra[index-1] : values; }
  // Percent of knob travel. Headphones.cpp handles the taper and gain ramp.
  uint8_t masterLevel=30, droneLevel=35;
  bool potsFitted=true;
  bool assigned(uint8_t first) const {
    for(uint8_t i=0;i<count;++i){
      const uint8_t *row=i ? extra[i-1] : values;
      for(uint8_t j=0;j<3;++j)
        if(row[j]==first || row[j]==first+1)return true;
    }
    return false;
  }
  void adjustLevel(uint8_t action) {
    auto &level=action<=MasterUp ? masterLevel : droneLevel;
    const int delta=(action==MasterUp || action==DroneUp) ? 5 : -5;
    const int next=level+delta;
    level=next<0 ? 0 : next>100 ? 100 : next;
  }
  uint16_t levelInput(bool master, uint16_t pot) {
    auto &level=master ? masterLevel : droneLevel;
    if(potsFitted && !assigned(master ? MasterDown : DroneDown)){
      level=(pot*100u+511)/1023;
      return pot;
    }
    return (level*1023u+50)/100;
  }
  bool valid(const uint8_t *p) const {
    for(int i=0;i<3;++i)
      if(p[i]>DroneUp || p[i+3]>119 || p[i+3]==2)return false;
    return true;
  }
  bool drone=true, muted=false;
  uint8_t bankStep=0;
  int8_t shift=0;
};
void attachFunctionButton(FunctionSettings &settings);
void stepPreset(int direction);
void stepBank(int direction);
void toggleActivation();
#endif
#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
bool processBleSysEx(const uint8_t *data, size_t length, uint8_t *response,
                     size_t capacity, size_t &responseLength);
#endif
void setTouchMask(uint16_t mask);
void setAudioStatus(AudioStatus status);
void registerSounds(uint16_t available, uint8_t startup);
uint8_t currentSound();
uint8_t audioTonic();
uint8_t audioDrone();
}
