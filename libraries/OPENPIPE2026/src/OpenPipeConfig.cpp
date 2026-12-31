// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include "OpenPipeConfig.h"
#ifdef OPENPIPE_FUNCTION_BUTTON
#include "Mpr121.h"
#endif

#if defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO)
#define OPENPIPE_ESP32S3
#include <Preferences.h>
#endif

#if defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41) || \
    defined(ARDUINO_TEENSY35) || defined(ARDUINO_TEENSY36) || \
    defined(ARDUINO_TEENSYLC) || defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus) || defined(OPENPIPE_ESP32S3)
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
#include <InternalFileSystem.h>
#include <Adafruit_LittleFS.h>
#else
#include <EEPROM.h>
#endif
#include <string.h>
#include "Fingerings.h"

#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
#include <Adafruit_TinyUSB.h>
#if !defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
#include <pico/bootrom.h>
#endif
extern Adafruit_USBD_MIDI usbMidi;
#elif defined(OPENPIPE_ESP32S3)
#include <USBMIDI.h>
#include <tusb.h>
extern USBMIDI usbMidi;
#endif

namespace OpenPipeConfig {
namespace {
static_assert(TOTAL_FINGERINGS < NONE, "Too many presets for the MIDI protocol");

struct SavedPreset {
  uint32_t magic;
  uint32_t nameHash;
};
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
using Adafruit_LittleFS_Namespace::File;
using Adafruit_LittleFS_Namespace::FILE_O_READ;
using Adafruit_LittleFS_Namespace::FILE_O_WRITE;
constexpr char SETTINGS_PATH[] = "/openpipe26.bin";
constexpr char SETTINGS_TEMP[] = "/openpipe26.tmp";
bool storageReady = false;

bool initializeStorage() {
  if (InternalFS.Adafruit_LittleFS::begin()) return true;
  const volatile uint32_t *flash = reinterpret_cast<const volatile uint32_t *>(0xED000);
  for (size_t i = 0; i < (7 * 4096) / sizeof(uint32_t); ++i) {
    if (flash[i] != UINT32_MAX) return false;
  }
  return InternalFS.format() && InternalFS.Adafruit_LittleFS::begin();
}

bool readSettings(const char *path, SavedPreset &record) {
  File file(InternalFS);
  if (!file.open(path, FILE_O_READ)) return false;
  const bool valid = file.size() == sizeof(record) &&
                     file.read(&record, sizeof(record)) == sizeof(record);
  file.close();
  return valid;
}

bool writeSettings(const SavedPreset &record) {
  if (!storageReady) return false;
  File file(InternalFS);
  if (!file.open(SETTINGS_TEMP, FILE_O_WRITE)) return false;
  const bool written = file.truncate(0) && file.seek(0) &&
    file.write(reinterpret_cast<const uint8_t *>(&record), sizeof(record)) == sizeof(record);
  file.flush();
  file.close();
  SavedPreset verified{};
  if (!written || !readSettings(SETTINGS_TEMP, verified) ||
      memcmp(&record, &verified, sizeof(record)) != 0) return false;
  return InternalFS.rename(SETTINGS_TEMP, SETTINGS_PATH);
}
#endif
constexpr uint32_t STORAGE_MAGIC = 0x4F503601;
constexpr uint32_t STANDARD_MAGIC = 0x4F503602;
constexpr uint32_t OHMI_MAGIC = 0x4F503603;
uint8_t activePreset;
#ifdef OPENPIPE_FUNCTION_BUTTON
#if defined(ARDUINO_SEEED_XIAO_RP2040)
// XIAO bytes 0..8 hold preset and breath mode. Range starts at byte 20.
constexpr int SWITCH_ADDRESS=9;
struct SwitchRecord { uint8_t tag, values[6], check; };
static_assert(SWITCH_ADDRESS+sizeof(SwitchRecord)<=20,"Button storage overlaps breath range");
uint8_t switchCheck(const uint8_t *values){
  uint8_t sum=0x53;
  for(int i=0;i<6;i++)sum=uint8_t(sum*31+values[i]);
  return sum;
}
int switchAddress(uint8_t index){return index ? 32+8*(index-1) : SWITCH_ADDRESS;}
bool saveSwitch(const uint8_t *values, uint8_t index){
  const int address=switchAddress(index);
  SwitchRecord old{}, next{0xB1,{},switchCheck(values)};
  memcpy(next.values,values,6);
  EEPROM.get(address,old);
  if(!memcmp(&old,&next,sizeof(next)))return true;
  EEPROM.put(address,next);
  if(EEPROM.commit())return true;
  EEPROM.put(address,old);
  return false;
}
#endif
FunctionSettings *button=nullptr;
const char *const switchKeys[]={"actions","actions2","actions3"};
constexpr uint8_t BUTTON_APPLY=22, BUTTON_SAVE=23;
#endif
bool breathSelected = false;
BreathControl *sensor = nullptr;
// 0..8 preset and activation, 16..17 Pico activation, 32+ Pico radio.
// Use bytes 20..27 and key calibration by sensor type.
struct SavedRange { uint8_t tag, type; uint16_t low, high, check; };
static_assert(sizeof(SavedRange)==8, "range record");
uint16_t checksum(const SavedRange &r) {
  return uint16_t(0xB587u ^ r.type ^ r.low ^ (r.high * 31u));
}
void loadRange() {
#if !defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  if (!sensor) return;
  SavedRange r{};
  EEPROM.get(20,r);
  if (r.tag==0xBA && r.type==sensor->sensor() && r.check==checksum(r))
    sensor->setRange(r.low,r.high);
#endif
}
bool saveRange() {
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  return false;
#else
  SavedRange r{0xBA,sensor->sensor(),sensor->onset(),sensor->full(),0}, old{};
  r.check=checksum(r);
  EEPROM.get(20,old);
  if (!memcmp(&r,&old,sizeof r)) return true;
  EEPROM.put(20,r);
#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(OPENPIPE_ESP32S3)
  if (!EEPROM.commit()) { EEPROM.put(20,old); return false; }
#endif
  SavedRange verify{};
  EEPROM.get(20,verify);
  return !memcmp(&r,&verify,sizeof r);
#endif
}
uint8_t savedBreathMode = NONE;
bool (*readBreathMode)(uint8_t &) = nullptr;
bool (*writeBreathMode)(uint8_t) = nullptr;
uint8_t layout = NONE;
uint16_t touchMask = 0;
Variant variant;
bool supportsLatency() {
  return variant == PICO2W_WIRELESS || variant <= ESP32S3_MIDI || variant == ESP32S3_BREATH_AUDIO;
}

// Equivalent intervals at 44.1 kHz, rounded to the nearest microsecond.
constexpr uint16_t delayUs[] = {726, 1088, 1451, 2902, 5805};
constexpr uint8_t suggestedHold[] = {20, 25, 30, 40, 55};
struct NoteFilter {
  uint8_t preset = 2, hold = suggestedHold[2];
  uint8_t current = 255, candidate = 255, fingering = NONE;
  uint32_t changed = 0, lastGood = 0;
};
NoteFilter timing;
AudioStatus audioStatus = AUDIO_UNSUPPORTED;
uint16_t soundMask = 0;
uint8_t activeSound = NONE;
uint8_t selectedTonic = NONE;
uint8_t selectedDrone = NONE;
constexpr uint8_t MIN_AUDIO_TONIC = 60;  // C4
constexpr uint8_t MAX_AUDIO_TONIC = 83;  // B5
uint8_t savedPreset = NONE;
uint8_t reply[MAX_FRAME];
uint8_t replyLength = 0;
bool updateRequested = false;
uint32_t updateRequestedAt = 0;

uint32_t nameHash(const char *name) {
  // Reuse the startup preset keys written by firmware 26.1.0.
  if (strcmp(name, "OH 4 C") == 0) {
    name = "ONE HAND 4 HOLE";
  } else if (strcmp(name, "OH 4 D") == 0) {
    name = "ONE HAND 4 HOLE D";
  }
  uint32_t hash = 2166136261u;
  for (; *name; ++name) {
    hash = (hash ^ uint8_t(*name)) * 16777619u;
  }
  return hash;
}

bool compatible(uint8_t preset, uint8_t selectedLayout) {
  // Keep slot 9 in NAME replies so subsequent preset IDs never shift.
  if (preset == FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES) return false;
  if (selectedLayout == NONE) return true;
  return selectedLayout == OHMI ? preset == FINGERING_OHMI_HIGHLAND :
                                 preset != FINGERING_OHMI_HIGHLAND;
}

bool supportsBreathVariant(Variant selected) {
  return selected == PICO2W_WIRELESS || selected == TEENSY_MIDI || selected == XIAO_MIDI ||
         selected == TEENSY_AUDIO || selected == XIAO_AUDIO ||
         selected == TEENSY_LC_MIDI || selected == TEENSY_35_MIDI ||
         selected == TEENSY_36_MIDI || selected == TEENSY_41_MIDI ||
         selected == TEENSY_41_AUDIO || selected == ESP32S3_BREATH_AUDIO;
}

bool storePreset(uint8_t preset, uint8_t selectedLayout) {
#if !defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  SavedPreset previous;
  EEPROM.get(0, previous);
#endif
  const uint32_t magic = selectedLayout == STANDARD ? STANDARD_MAGIC :
                         selectedLayout == OHMI ? OHMI_MAGIC : STORAGE_MAGIC;
  const SavedPreset record{magic, nameHash(fingerings[preset].name)};
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  if (!writeSettings(record)) {
    Serial.println("OpenPipe: settings save failed");
    return false;
  }
#else
  EEPROM.put(0, record);
#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(OPENPIPE_ESP32S3)
  if (!EEPROM.commit()) {
    EEPROM.put(0, previous);
    return false;
  }
#endif
#endif
  savedPreset = preset;
  return true;
}

bool savePreset() {
  return savedPreset == activePreset || storePreset(activePreset, layout);
}

#ifdef OPENPIPE_FUNCTION_BUTTON
// Physical ELE0..11 touch/release pairs. Unused channels stay at factory values.
enum PadCommand : uint8_t { PAD_GET=24, PAD_APPLY, PAD_SAVE, PAD_RECAL, PAD_DEFAULTS };
struct PadRecord { uint8_t tag, pairs[24], check; };
uint8_t padPairs[24];
uint8_t padCheck(const uint8_t *v) {
  uint8_t c=0x73;
  for (unsigned i=0;i<24;++i) c=uint8_t(c*31+v[i]);
  return c;
}
bool validPairs(const uint8_t *v) {
  for(unsigned i=0;i<24;i+=2)
    if(!v[i] || v[i]>127 || !v[i+1] || v[i+1]>v[i])return false;
  return true;
}
bool padStorage(PadRecord &r,bool save) {
#ifdef OPENPIPE_ESP32S3
  Preferences prefs;
  if(!prefs.begin("op-touch",!save))return false;
  const size_t n=save ? prefs.putBytes("pads",&r,sizeof r) : prefs.getBytes("pads",&r,sizeof r);
  prefs.end();
  return n==sizeof r;
#else
  // XIAO button slots end at 47. Use a separate record at 64..89.
  PadRecord old{};
  EEPROM.get(64,old);
  if(!save){ r=old; return true; }
  if(!memcmp(&old,&r,sizeof r))return true;
  EEPROM.put(64,r);
  if(EEPROM.commit())return true;
  EEPROM.put(64,old);
  return false;
#endif
}
void loadPads(){
  memset(padPairs,1,sizeof padPairs);
  PadRecord r{};
  if(padStorage(r,false) && r.tag==0xC1 && r.check==padCheck(r.pairs) && validPairs(r.pairs)){
    if(Mpr121.setPadThresholds(r.pairs,true))memcpy(padPairs,r.pairs,24);
    else Mpr121.setPadThresholds(padPairs,true);
  }
}
void padRequest(const uint8_t *data,size_t length){
  const uint8_t cmd=data[6];
  const bool write=cmd==PAD_APPLY || cmd==PAD_SAVE;
  if(length!=(write?33:10) || data[7]>127 || (!write && data[8]!=0))return;
  uint8_t result=0;
  if(cmd!=PAD_GET){
    PadRecord next{0xC1,{},0};
    if(write)memcpy(next.pairs,data+8,24);
    else if(cmd==PAD_DEFAULTS)memset(next.pairs,1,24);
    else memcpy(next.pairs,padPairs,24);
    next.check=padCheck(next.pairs);
    if(!validPairs(next.pairs))result=1;
    else if(!Mpr121.setPadThresholds(next.pairs,cmd==PAD_RECAL)){
      Mpr121.setPadThresholds(padPairs,false);
      result=3;
    } else if(cmd==PAD_SAVE && !padStorage(next,true)){
      result=Mpr121.setPadThresholds(padPairs,false)?2:3;
    } else memcpy(padPairs,next.pairs,24);
  }
  memcpy(reply,PREFIX,sizeof PREFIX);
  reply[6]=cmd|64;reply[7]=data[7];reply[8]=result;
  reply[9]=activePreset;reply[10]=savedPreset;reply[11]=TOTAL_FINGERINGS;
  reply[12]=Mpr121.sequentialLayout();
  memcpy(reply+13,padPairs,24);
  memset(reply+37,0,12);
  if(cmd==PAD_GET && !Mpr121.padLevels(reply+37))reply[8]=3;
  reply[49]=0xF7;replyLength=50;
}
#endif

void receive(const uint8_t *data, size_t length) {
#ifdef OPENPIPE_FUNCTION_BUTTON
  if(length>=10 && data[6]>=PAD_GET && data[6]<=PAD_DEFAULTS &&
     !memcmp(data,PREFIX,sizeof PREFIX) && data[length-1]==0xF7){
    padRequest(data,length);
    return;
  }
#endif
#ifdef OPENPIPE_FUNCTION_BUTTON
  // Six data bytes, separate from the preset, breath and timing records.
  if (button && (length==15 || length==16) && !memcmp(data,PREFIX,sizeof(PREFIX)) &&
      (data[6]==BUTTON_APPLY || data[6]==BUTTON_SAVE) && data[7]<128 && data[length-1]==0xF7) {
    const uint8_t index = length==16 ? data[8] : 0;
    const uint8_t *actions = data+length-7;
    uint8_t result=index<button->count && button->valid(actions) ? 0 : 1;
    if(!result && data[6]==BUTTON_SAVE){
#if defined(ARDUINO_SEEED_XIAO_RP2040)
      if(!saveSwitch(actions,index))result=2;
#else
      Preferences prefs;
      if(!prefs.begin("op-switch") || prefs.putBytes(switchKeys[index],actions,6)!=6)result=2;
      prefs.end();
#endif
    }
    if(!result)memcpy(button->assignments(index),actions,6);
    memcpy(reply,PREFIX,sizeof(PREFIX));
    reply[6]=data[6]|64; reply[7]=data[7]; reply[8]=result;
    reply[9]=activePreset; reply[10]=savedPreset; reply[11]=TOTAL_FINGERINGS;
    reply[12]=0xF7; replyLength=13;
    return;
  }
#endif
  if ((length != 10 && length != 13) || memcmp(data, PREFIX, sizeof(PREFIX)) != 0 ||
      data[length - 1] != 0xF7) {
    return;
  }
  const uint8_t command = data[sizeof(PREFIX)];
  const uint8_t sequence = data[sizeof(PREFIX) + 1];
  const uint8_t argument = data[sizeof(PREFIX) + 2];
  const bool rangeWrite = command == BREATH_RANGE_APPLY || command == BREATH_RANGE_SAVE;
  if (length != (rangeWrite ? 13 : 10)) return;
  if (rangeWrite && (!sensor || !supportsBreathVariant(variant) || data[9]>127 || data[10]>127 || data[11]>127)) return;
  if (command < GET || (command > HOLD_SET && !rangeWrite) || sequence > 127 || argument > 127) {
    return;
  }
  if (command >= LATENCY && !supportsLatency()) return;
  if (command == BREATH_SAVE && !supportsBreathVariant(variant)) return;

  uint8_t status = 0;
  if (rangeWrite) {
    const uint16_t low = argument | (uint16_t(data[9]) << 7);
    const uint16_t high = data[10] | (uint16_t(data[11]) << 7);
    const uint16_t oldLow = sensor->onset(), oldHigh = sensor->full();
    if (!sensor->setRange(low,high)) status=1;
    else if (command==BREATH_RANGE_SAVE && !saveRange()) {
      sensor->setRange(oldLow,oldHigh);
      status=2;
    }
  } else if (command == LATENCY) {
    // NONE reads both settings. A preset change also restores its suggested hold.
    if (argument < 5) {
      timing.preset = argument;
      timing.hold = suggestedHold[argument];
    } else if (argument != NONE) status = 1;
  } else if (command == HOLD_SET) {
    if (argument < 4 || argument > 120) status = 1;
    else timing.hold = argument;
  } else if (command == ENTER_UPDATE) {
    // Require the explicit confirmation argument before scheduling a reboot.
    if (variant == PICO2W_WIRELESS || argument != 0x55 || variant == ESP32S3_AUDIO || variant == ESP32S3_MIDI || variant == ESP32S3_BREATH_AUDIO ||
        variant == XIAO_NRF52840_PLUS_MIDI) {
      status = 1;
    } else {
      updateRequestedAt = millis();
      updateRequested = true;
    }
  }
  if ((command == APPLY || command == NAME) && argument >= TOTAL_FINGERINGS) {
    status = 1;
  } else if (command == APPLY) {
    if (!compatible(argument, layout)) status = 1;
    else activePreset = argument;
  } else if (command == SAVE && !savePreset()) {
    status = 2;
  } else if (command == BREATH_GET || command == BREATH_SET) {
    if (!supportsBreathVariant(variant) || (command == BREATH_SET && argument > 1)) status = 1;
    else if (command == BREATH_SET) breathSelected = argument == 1;
  } else if (command == BREATH_SAVE) {
    if (!supportsBreathVariant(variant) || !readBreathMode || !writeBreathMode || argument != 0) {
      status = 1;
    } else if (savedBreathMode != uint8_t(breathSelected)) {
      if (!writeBreathMode(uint8_t(breathSelected))) status = 2;
      else savedBreathMode = uint8_t(breathSelected);
    }
  } else if (command == LAYOUT_SET) {
    if (argument != STANDARD && argument != OHMI) {
      status = 1;
    } else {
      const uint8_t candidate = compatible(activePreset, argument) ? activePreset :
        argument == OHMI ? FINGERING_OHMI_HIGHLAND : FINGERING_GAITA_GALEGA;
      if (!storePreset(candidate, argument)) status = 2;
      else { layout = argument; activePreset = candidate; }
    }
  } else if (command == TONIC_APPLY) {
    if (audioStatus != AUDIO_READY || (argument != NONE && (argument < MIN_AUDIO_TONIC || argument > MAX_AUDIO_TONIC))) {
      status = 1;
    } else {
      selectedTonic = argument;
      if (argument == NONE) selectedDrone = NONE;
    }
  } else if (command == DRONE_APPLY) {
    if (audioStatus != AUDIO_READY || (argument != NONE && (argument < 24 || argument > (variant == XIAO_AUDIO ? 83 : 71)))) {
      status = 1;
    } else {
      selectedDrone = argument;
    }
  } else if (command == SOUND_APPLY) {
    if (argument >= 14 || !(soundMask & (uint16_t(1) << argument))) {
      status = 1;
    } else {
      activeSound = argument;
    }
  }

  memcpy(reply, PREFIX, sizeof(PREFIX));
  replyLength = sizeof(PREFIX);
  reply[replyLength++] = command | 0x40;
  reply[replyLength++] = sequence;
  reply[replyLength++] = status;
  reply[replyLength++] = activePreset;
  reply[replyLength++] = savedPreset;
  reply[replyLength++] = TOTAL_FINGERINGS;
  if (rangeWrite || (command==BREATH_GET && argument==1 && sensor)) {
    reply[replyLength++] = breathSelected;
    reply[replyLength++] = savedBreathMode;
    reply[replyLength++] = sensor->sensor();
    reply[replyLength++] = sensor->onset() & 127;
    reply[replyLength++] = sensor->onset() >> 7;
    reply[replyLength++] = sensor->full() & 127;
    reply[replyLength++] = sensor->full() >> 7;
  } else if (command == LATENCY || command == HOLD_SET) {
    reply[replyLength++] = timing.preset;
    reply[replyLength++] = timing.hold;
  } else if (command == GET) {
    // Keep the ESP32-S3 wire ID stable; older Configurators use audioStatus
    // to distinguish MIDI-only firmware from an installed audio module.
    reply[replyLength++] = variant == ESP32S3_MIDI ? ESP32S3_AUDIO : variant;
    const auto &version = supportsLatency() ? FIRMWARE_VERSION : LEGACY_VERSION;
    for (uint8_t part : version) {
      reply[replyLength++] = part;
    }
    // GET 1 adds the prefix, GET 2 update support, GET 3 audio status,
    // GET 4 the optional version suffix, and GET 5 feature capabilities.
    if (argument >= 1 && argument <= 5) {
      reply[replyLength++] = variant == TEENSY_AUDIO || variant == XIAO_AUDIO ||
                             variant == TEENSY_41_AUDIO || variant == ESP32S3_AUDIO ||
                             variant == ESP32S3_MIDI || variant == ESP32S3_BREATH_AUDIO || variant == PICO2W_AUDIO ||
                             variant == XIAO_NRF52840_PLUS_AUDIO ? 'A' : 'M';
      if (argument >= 2) {
        reply[replyLength++] = variant != ESP32S3_AUDIO && variant != ESP32S3_MIDI && variant != ESP32S3_BREATH_AUDIO &&
                               variant != PICO2W_WIRELESS && variant != XIAO_NRF52840_PLUS_MIDI;
      }
      if (argument >= 3) {
        reply[replyLength++] = audioStatus;
      }
      if (argument >= 4 && FIRMWARE_VERSION_SUFFIX) {
        reply[replyLength++] = FIRMWARE_VERSION_SUFFIX;
      }
      if (argument >= 5) {
        reply[replyLength++] = supportsBreathVariant(variant) && readBreathMode && writeBreathMode
          ? FEATURE_BREATH_CONTROL : 0;
      }
    }
  } else if (command == SOUND_GET || command == SOUND_APPLY || command == TONIC_APPLY || command == DRONE_APPLY) {
    const bool droneExtended = command == DRONE_APPLY || (command == SOUND_GET && argument == 2);
    const bool extended = command == TONIC_APPLY || droneExtended || (command == SOUND_GET && argument == 1);
    reply[replyLength++] = activeSound;
    // New hosts explicitly request the tonic fields. Existing hosts keep the old reply.
    reply[replyLength++] = soundMask & 0x7F;
    if (extended || soundMask > 0x7F) {
      reply[replyLength++] = (soundMask >> 7) & 0x7F;
    }
    if (extended) {
      reply[replyLength++] = selectedTonic;
      reply[replyLength++] = audioTonic();
    }
    if (droneExtended) {
      reply[replyLength++] = selectedDrone;
      reply[replyLength++] = audioDrone();
    }
  } else if (command == BREATH_GET || command == BREATH_SET || command == BREATH_SAVE) {
    reply[replyLength++] = breathSelected;
    if (supportsBreathVariant(variant) && readBreathMode && writeBreathMode)
      reply[replyLength++] = savedBreathMode;
  } else if (command == LAYOUT_GET || command == LAYOUT_SET) {
    reply[replyLength++] = variant == ESP32S3_BREATH_AUDIO && layout == NONE
      ? (activePreset == FINGERING_OHMI_HIGHLAND ? OHMI : STANDARD) : layout;
    if (variant == ESP32S3_BREATH_AUDIO) reply[replyLength++] = layout != NONE;
  } else if (command == TOUCH_GET) {
    reply[replyLength++] = touchMask & 0x7F;
    reply[replyLength++] = (touchMask >> 7) & 0x7F;
    if (argument>=1 && argument<=4 && sensor) {
      reply[replyLength++] = !breathSelected ? 0 : !sensor->ready() ? 1 : sensor->valid() ? 2 : 3;
      reply[replyLength++] = sensor->level() & 127;
      reply[replyLength++] = sensor->level() >> 7;
#ifdef OPENPIPE_FUNCTION_BUTTON
      if(argument>=2 && button && button->count){
        memcpy(reply+replyLength,button->values,6);replyLength+=6;
        reply[replyLength++]=button->drone | (button->muted<<1);
        reply[replyLength++]=activeSound;
        reply[replyLength++]=button->bankStep;
        reply[replyLength++]=button->shift+64;
        // One six-byte assignment per fitted switch. Zero returns sensor data only.
        if(argument>=3 && button->count>1){
          const uint8_t bytes=button->count==2 ? 6 : 12;
          memcpy(reply+replyLength,button->extra,bytes);
          replyLength+=bytes;
        }
        // Argument 4 appends one activity bit per switch, separate from audio flags.
        if(argument==4){
          // Bits 0..2 active switches, 3 DAC ready, 4..5 switch levels, 6 pots omitted.
          reply[replyLength++]=button->pressMask | (audioStatus==AUDIO_READY ? 8 : 0) |
            (button->assigned(FunctionSettings::MasterDown) ? 16 : 0) |
            (button->assigned(FunctionSettings::DroneDown) ? 32 : 0) |
            (button->potsFitted ? 0 : 64);
          reply[replyLength++]=button->masterLevel;
          reply[replyLength++]=button->droneLevel;
        }
      }
#endif
    }
  } else if (command == NAME && status == 0) {
    for (const char *name = fingerings[argument].name; *name && replyLength < MAX_FRAME - 1; ++name) {
      const uint8_t byte = *name;
      reply[replyLength++] = byte >= 32 && byte <= 126 ? byte : '?';
    }
  }
  reply[replyLength++] = 0xF7;
}

#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus) || defined(OPENPIPE_ESP32S3)
bool midiPacketWrite(uint8_t (&packet)[4]) {
#if defined(OPENPIPE_ESP32S3)
  midiEventPacket_t event{packet[0], packet[1], packet[2], packet[3]};
  return usbMidi.writePacket(&event);
#else
  return usbMidi.writePacket(packet);
#endif
}

bool midiPacketRead(uint8_t (&packet)[4]) {
#if defined(OPENPIPE_ESP32S3)
  midiEventPacket_t event;
  if (!usbMidi.readPacket(&event)) return false;
  packet[0] = event.header;
  packet[1] = event.byte1;
  packet[2] = event.byte2;
  packet[3] = event.byte3;
  return true;
#else
  return usbMidi.readPacket(packet);
#endif
}

bool midiMounted() {
#if defined(OPENPIPE_ESP32S3)
  return tud_mounted();
#else
  return TinyUSBDevice.mounted();
#endif
}

uint8_t pending[MAX_FRAME];
uint8_t pendingLength = 0;
uint8_t replyOffset = 0;

void receivePacket(const uint8_t (&packet)[4]) {
  // Accept SysEx on the USB MIDI cable used by the sketches.
  const uint8_t cin = packet[0];
  if (cin < 4 || cin > 7) {
    return;
  }
  const uint8_t count = cin == 4 ? 3 : cin - 4;
  for (uint8_t i = 1; i <= count; ++i) {
    const uint8_t byte = packet[i];
    if (byte == 0xF0) {
      pendingLength = 0;
    } else if (pendingLength == 0) {
      continue;
    }
    if (pendingLength == MAX_FRAME) {
      pendingLength = 0;
      continue;
    }
    pending[pendingLength++] = byte;
    if (byte == 0xF7) {
      receive(pending, pendingLength);
      pendingLength = 0;
    }
  }
}

void flushReply() {
  while (replyOffset < replyLength) {
    const uint8_t remaining = replyLength - replyOffset;
    const uint8_t count = remaining > 3 ? 3 : remaining;
    uint8_t packet[4] = {uint8_t(remaining > 3 ? 4 : 4 + count), 0, 0, 0};
    memcpy(packet + 1, reply + replyOffset, count);
    if (!midiPacketWrite(packet)) {
      return;
    }
    replyOffset += count;
  }
  replyOffset = replyLength = 0;
}
#endif
}

uint8_t filterNote(uint8_t raw, bool gate, uint32_t now) {
  auto &f = timing;
  if (!gate || f.fingering != activePreset) {
    f.fingering = activePreset;
    f.current = f.candidate = 255;
    if (!gate) return 255;
  }
  if (raw != f.candidate) {
    f.candidate = raw;
    f.changed = now;
  }
  if (raw != 255) {
    if (now - f.changed >= delayUs[f.preset]) f.current = raw;
    if (raw == f.current) f.lastGood = now;
  }
  // Bound the hold even if unmatched and short-lived notes alternate.
  if (now - f.lastGood >= uint32_t(f.hold) * 1000) f.current = 255;
  return f.current;
}

#ifdef OPENPIPE_FUNCTION_BUTTON
void attachFunctionButton(FunctionSettings &settings){
  button=&settings;
  for(uint8_t index=0;index<settings.count;++index){
    auto *target=settings.assignments(index);
#if defined(ARDUINO_SEEED_XIAO_RP2040)
  SwitchRecord record{};
  EEPROM.get(switchAddress(index),record);
  if(record.tag==0xB1 && record.check==switchCheck(record.values) && settings.valid(record.values))
    memcpy(target,record.values,6);
#else
  Preferences prefs;
  if(prefs.begin("op-switch",true)){
    uint8_t p[6];
    if(prefs.getBytes(switchKeys[index],p,6)==6 && settings.valid(p))memcpy(target,p,6);
    prefs.end();
  }
#endif
  }
}
void stepPreset(int direction){
  const uint8_t body=layout==NONE ? (activePreset==FINGERING_OHMI_HIGHLAND?OHMI:STANDARD) : layout;
  for(int i=1;i<TOTAL_FINGERINGS;i++){
    const uint8_t next=(activePreset+TOTAL_FINGERINGS+direction*i)%TOTAL_FINGERINGS;
    if(!compatible(next,body))continue;
    activePreset=next;
    selectedTonic=selectedDrone=NONE;
    break;
  }
}
void toggleActivation(){breathSelected=!breathSelected;}
void stepBank(int direction){
  if(!soundMask){
    // Browser-only playback has its own selected bank. Report relative steps.
    if(button)button->bankStep=(button->bankStep+6+direction)%6;
    return;
  }
  for(int i=1;i<14;i++){
    const uint8_t next=(activeSound+14+direction*i)%14;
    if(soundMask & (1u<<next)){activeSound=next;break;}
  }
}
#endif

void attachBreath(BreathControl &control) { sensor=&control; }

void begin(uint8_t defaultPreset, Variant sketch) {
  timing = NoteFilter{};
  variant = sketch;
  breathSelected = false;
  savedBreathMode = NONE;
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  storageReady = initializeStorage();
  if (!storageReady) Serial.println("OpenPipe: settings storage unavailable");
#elif defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(OPENPIPE_ESP32S3)
  EEPROM.begin(variant == XIAO_AUDIO || variant == XIAO_MIDI ? 128 : variant == PICO2W_WIRELESS ? 64 : 32);
#endif
#ifdef OPENPIPE_FUNCTION_BUTTON
  loadPads();
#endif
  loadRange();
  if (supportsBreathVariant(variant) && readBreathMode && writeBreathMode) {
    uint8_t mode = NONE;
    if (readBreathMode(mode) && mode <= 1) {
      savedBreathMode = mode;
      breathSelected = mode == 1;
    }
  }
  activePreset = compatible(defaultPreset, NONE) ? defaultPreset : FINGERING_GAITA_GALEGA;
  savedPreset = NONE;
  layout = NONE;
  SavedPreset record{};
#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
  if (storageReady) readSettings(SETTINGS_PATH, record);
#else
  EEPROM.get(0, record);
#endif
  if (record.magic == STORAGE_MAGIC || record.magic == STANDARD_MAGIC || record.magic == OHMI_MAGIC) {
    layout = record.magic == STANDARD_MAGIC ? STANDARD : record.magic == OHMI_MAGIC ? OHMI : NONE;
    // Settings store names by hash, so migrate the former slot 6 name in RAM.
    if (record.nameHash == nameHash("Soprano Recorder (Single Holes)"))
      record.nameHash = nameHash(fingerings[FINGERING_SINGLE_HOLE_RECORDER].name);
    for (uint8_t i = 0; i < TOTAL_FINGERINGS; ++i) {
      if (record.nameHash == nameHash(fingerings[i].name)) {
        activePreset = savedPreset = i;
        break;
      }
    }
    if (!compatible(activePreset, layout)) {
      activePreset = layout == OHMI ? FINGERING_OHMI_HIGHLAND : FINGERING_GAITA_GALEGA;
      savedPreset = NONE;
    }
  }
}

uint8_t current() {
  return activePreset;
}

bool breathMode() {
  return supportsBreathVariant(variant) && breathSelected;
}

void configureBreathStorage(bool (*read)(uint8_t &), bool (*write)(uint8_t)) {
  readBreathMode = read;
  writeBreathMode = write;
}

#if defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
bool settingsStorageReady() {
  return storageReady;
}
#endif

void setAudioStatus(AudioStatus status) {
  audioStatus = status;
}

void registerSounds(uint16_t available, uint8_t startup) {
  soundMask = available;
  activeSound = startup;
}

uint8_t currentSound() {
  return activeSound;
}

uint8_t audioTonic() {
  return selectedTonic == NONE ? uint8_t(fingerings[activePreset].table[1]) : selectedTonic;
}

uint8_t audioDrone() {
  const uint8_t tonic = audioTonic();
  return selectedDrone == NONE ? (tonic >= 24 ? tonic - 24 : tonic % 12) : selectedDrone;
}

void setTouchMask(uint16_t mask) {
  touchMask = mask;
}

#if defined(OPENPIPE_ESP32S3) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
bool processBleSysEx(const uint8_t *data, size_t length, uint8_t *response,
                     size_t capacity, size_t &responseLength) {
  responseLength = 0;
  if (!data || !response) {
    return false;
  }

  uint8_t savedReply[MAX_FRAME];
  memcpy(savedReply, reply, sizeof(reply));
  const uint8_t savedReplyLength = replyLength;
  const uint8_t savedReplyOffset = replyOffset;
  replyLength = replyOffset = 0;

  receive(data, length);
  const uint8_t generatedLength = replyLength;
  const bool hasResponse = generatedLength && generatedLength <= capacity;
  if (hasResponse) {
    memcpy(response, reply, generatedLength);
    responseLength = generatedLength;
  }

  memcpy(reply, savedReply, sizeof(reply));
  replyLength = savedReplyLength;
  replyOffset = savedReplyOffset;
  return hasResponse;
}
#endif

void poll() {
#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_Seeed_XIAO_nRF52840_Plus) || defined(OPENPIPE_ESP32S3)
  if (!midiMounted()) {
    pendingLength = replyLength = replyOffset = 0;
    return;
  }
  flushReply();
  uint8_t packet[4];
  for (uint8_t i = 0; i < 8 && replyLength == 0 && midiPacketRead(packet); ++i) {
    receivePacket(packet);
    flushReply();
  }
#elif defined(USB_MIDI) || defined(USB_MIDI4) || defined(USB_MIDI16) || \
      defined(USB_MIDI_SERIAL) || defined(USB_MIDI4_SERIAL) || defined(USB_MIDI16_SERIAL) || \
      defined(USB_MIDI_AUDIO_SERIAL) || defined(USB_MIDI16_AUDIO_SERIAL) || defined(USB_EVERYTHING)
  for (uint8_t i = 0; i < 8 && usbMIDI.read(); ++i) {
    if (usbMIDI.getType() == 0xF0 && usbMIDI.getCable() == 0) {
      receive(usbMIDI.getSysExArray(), usbMIDI.getSysExArrayLength());
      if (replyLength) {
        usbMIDI.sendSysEx(replyLength, reply, true);
        usbMIDI.send_now();
        replyLength = 0;
      }
    }
  }
#endif

  // Give the host time to receive the acknowledgment before USB disconnects.
  if (updateRequested && replyLength == 0 && millis() - updateRequestedAt >= 250) {
#if defined(ARDUINO_SEEED_XIAO_RP2040) || defined(ARDUINO_RASPBERRY_PI_PICO_2W)
    reset_usb_boot(0, 0);
#elif !defined(OPENPIPE_ESP32S3) && !defined(ARDUINO_Seeed_XIAO_nRF52840_Plus)
    _reboot_Teensyduino_();
#endif
  }
}
}
#endif
