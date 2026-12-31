// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <cassert>
#include <cstring>
#include <initializer_list>
#include <EEPROM.h>
#include <Adafruit_TinyUSB.h>
FakeEEPROM EEPROM;
FakeUSB TinyUSBDevice;
Adafruit_USBD_MIDI usbMidi;
#include "../src/OpenPipeConfig.cpp"

using namespace OpenPipeConfig;
uint8_t storedBreath = NONE;
bool readBreathOk = true;
bool writeBreathOk = true;
int breathWrites = 0;
bool readTestBreath(uint8_t &mode) {
  if (!readBreathOk) return false;
  mode = storedBreath;
  return true;
}
bool writeTestBreath(uint8_t mode) {
  ++breathWrites;
  if (!writeBreathOk) return false;
  storedBreath = mode;
  return true;
}
void command(uint8_t type, uint8_t argument = 0) {
  const uint8_t data[] = {0xf0, 0x7d, 'O', 'P', 0x26, 1, type, 1, argument, 0xf7};
  receive(data, sizeof(data));
}

int main() {
  static_assert(FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES == 9, "Reserved slot");
  static_assert(FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G == 10, "Stable IDs");
  begin(9, TEENSY_AUDIO);
  assert(current() == FINGERING_GAITA_GALEGA);
  command(NAME, 9);
  assert(reply[8] == 0);
  command(APPLY, 9);
  assert(reply[8] == 1 && current() == FINGERING_GAITA_GALEGA);
  EEPROM.put(0, SavedPreset{STANDARD_MAGIC, nameHash(fingerings[9].name)});
  begin(10, TEENSY_AUDIO);
  assert(current() == FINGERING_GAITA_GALEGA && savedPreset == NONE);
  EEPROM.put(0, SavedPreset{});
  command(APPLY, 10);
  assert(current() == 10);
  static_assert(PICO2W_AUDIO == 11, "Keep the Pico 2 W Configurator variant ID stable");
  static_assert(XIAO_NRF52840_PLUS_MIDI == 13, "Keep the XIAO nRF52840 Plus Configurator variant ID stable");
  static_assert(ESP32S3_BREATH_AUDIO == 14, "Keep the ESP32 breath firmware variant ID stable");
  for (Variant board : {PICO2W_AUDIO, XIAO_NRF52840_PLUS_MIDI, XIAO_NRF52840_PLUS_AUDIO}) {
    begin(FINGERING_GAITA_GALEGA, board);
    command(GET, 3);
    assert(reply[15] == 15 && !supportsLatency());
  }
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  command(LATENCY, NONE);
  assert(replyLength == 15 && reply[12] == 2 && reply[13] == 30);
  for (uint8_t i = 0; i < 5; ++i) {
    command(LATENCY, i);
    assert(reply[12] == i && reply[13] == suggestedHold[i]);
    uint32_t t = 0xffffff00;
    assert(filterNote(60, true, t) == 255);
    t += delayUs[i];
    assert(filterNote(60, true, t-1) == 255);
    assert(filterNote(60, true, t) == 60);
    assert(filterNote(61, true, t+1) == 60);
    assert(filterNote(255, true, t+2) == 60);
    assert(filterNote(255, true, t+suggestedHold[i]*1000) == 255);
    assert(filterNote(60, true, t+200000) == 255);
    assert(filterNote(60, true, t+210000) == 60);
    assert(filterNote(60, false, t+210001) == 255);
  }
  command(HOLD_SET, 40);
  assert(reply[13] == 40);
  command(HOLD_SET, 121);
  assert(reply[8] == 1 && reply[13] == 40);
  command(GET, 3);
  assert(reply[12] == ESP32S3_BREATH_AUDIO && reply[13] == FIRMWARE_VERSION[0] && reply[14] == FIRMWARE_VERSION[1] &&
         reply[15] == FIRMWARE_VERSION[2] && reply[16] == 'A' && reply[17] == 0);
  command(LAYOUT_GET);
  assert(replyLength == 15 && reply[12] == STANDARD && reply[13] == 0 && layout == NONE);
  for (uint8_t byte : EEPROM.data) assert(byte == 0);
  command(APPLY, FINGERING_OHMI_HIGHLAND);
  command(LAYOUT_GET);
  assert(reply[12] == OHMI && reply[13] == 0 && layout == NONE);
  command(APPLY, FINGERING_OHMI_HIGHLAND_7_HOLE);
  command(LAYOUT_GET);
  assert(reply[12] == STANDARD && reply[13] == 0 && layout == NONE);
  command(APPLY, FINGERING_OHMI_HIGHLAND);
  command(LAYOUT_SET, OHMI);
  assert(reply[12] == OHMI && reply[13] == 1 && layout == OHMI);
  command(APPLY, FINGERING_GAITA_GALEGA);
  assert(reply[8] == 1 && current() == FINGERING_OHMI_HIGHLAND);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  command(LAYOUT_GET);
  assert(reply[12] == OHMI && reply[13] == 1 && current() == FINGERING_OHMI_HIGHLAND);
  EEPROM = FakeEEPROM{};
  begin(FINGERING_OHMI_HIGHLAND, ESP32S3_BREATH_AUDIO);
  command(LAYOUT_GET);
  assert(reply[12] == OHMI && reply[13] == 0 && current() == FINGERING_OHMI_HIGHLAND);
  const SavedPreset legacyOhmi{STORAGE_MAGIC, nameHash(fingerings[FINGERING_OHMI_HIGHLAND].name)};
  EEPROM.put(0, legacyOhmi);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  command(LAYOUT_GET);
  assert(reply[12] == OHMI && reply[13] == 0 && current() == FINGERING_OHMI_HIGHLAND);
  EEPROM = FakeEEPROM{};
  command(BREATH_GET);
  assert(reply[8] == 0 && reply[12] == 0 && !breathMode());
  command(BREATH_SET, 1);
  assert(reply[8] == 0 && reply[12] == 1 && breathMode());
  command(BREATH_SET, 2);
  assert(reply[8] == 1 && breathMode());
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(!breathMode());
  for (Variant board : {ESP32S3_AUDIO, XIAO_AUDIO, TEENSY_AUDIO}) {
    begin(FINGERING_GAITA_GALEGA, board);
    command(BREATH_SET, 1);
    const bool supportsBreath = board != ESP32S3_AUDIO;
    assert(reply[8] == (supportsBreath ? 0 : 1) && breathMode() == supportsBreath);
    command(GET, 3);
    assert(reply[13] == FIRMWARE_VERSION[0] && reply[14] == FIRMWARE_VERSION[1] &&
           reply[15] == FIRMWARE_VERSION[2]);
    command(GET, 5);
    assert(reply[19] == 0);
  }
  EEPROM = FakeEEPROM{};
  configureBreathStorage(readTestBreath, writeTestBreath);
  for (Variant board : {TEENSY_MIDI, XIAO_MIDI, TEENSY_AUDIO, XIAO_AUDIO,
                        TEENSY_LC_MIDI, TEENSY_35_MIDI, TEENSY_36_MIDI,
                        TEENSY_41_MIDI, TEENSY_41_AUDIO}) {
    storedBreath = 0;
    begin(FINGERING_GAITA_GALEGA, board);
    command(GET, 5);
    assert(replyLength == 21 && reply[12] == board && reply[13] == FIRMWARE_VERSION[0] &&
           reply[14] == FIRMWARE_VERSION[1] && reply[15] == FIRMWARE_VERSION[2] && reply[19] == FEATURE_BREATH_CONTROL);
    command(BREATH_SET, 1);
    assert(reply[8] == 0 && breathMode());
    command(BREATH_SAVE);
    assert(reply[8] == 0 && storedBreath == 1);
    begin(FINGERING_GAITA_GALEGA, board);
    assert(breathMode());
  }
  storedBreath = NONE;
  breathWrites = 0;
  begin(FINGERING_GAITA_GALEGA, ESP32S3_AUDIO);
  command(GET, 5);
  assert(replyLength == 21 && reply[19] == 0);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  command(BREATH_GET);
  assert(replyLength == 15 && reply[12] == 0 && reply[13] == NONE);
  command(LAYOUT_SET, OHMI);
  SavedPreset before{};
  EEPROM.get(0, before);
  command(BREATH_SET, 1);
  assert(reply[12] == 1 && reply[13] == NONE && breathWrites == 0);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(!breathMode() && current() == FINGERING_OHMI_HIGHLAND && layout == OHMI);
  command(BREATH_SET, 1);
  writeBreathOk = false;
  command(BREATH_SAVE);
  assert(reply[8] == 2 && reply[12] == 1 && reply[13] == NONE && breathMode());
  writeBreathOk = true;
  command(BREATH_SAVE);
  assert(reply[8] == 0 && reply[13] == 1 && storedBreath == 1);
  SavedPreset after{};
  EEPROM.get(0, after);
  assert(memcmp(&before, &after, sizeof(before)) == 0);
  const int writes = breathWrites;
  command(BREATH_SAVE);
  assert(breathWrites == writes);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(breathMode() && current() == FINGERING_OHMI_HIGHLAND && layout == OHMI);
  command(BREATH_SET, 0);
  assert(reply[12] == 0 && reply[13] == 1);
  command(BREATH_SAVE);
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(!breathMode() && savedBreathMode == 0);
  storedBreath = 42;
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(!breathMode() && savedBreathMode == NONE);
  storedBreath = 1;
  readBreathOk = false;
  begin(FINGERING_GAITA_GALEGA, ESP32S3_BREATH_AUDIO);
  assert(!breathMode() && savedBreathMode == NONE);
  readBreathOk = true;
  begin(FINGERING_GAITA_GALEGA, XIAO_AUDIO);
  replyLength = 0;
  command(BREATH_SAVE);
  assert(replyLength == 15 && reply[8] == 0 && reply[12] == 1 && breathMode());
  configureBreathStorage(nullptr, nullptr);
  EEPROM = FakeEEPROM{};
  assert(TOTAL_FINGERINGS == 13);
  const SavedPreset soprano{STANDARD_MAGIC, nameHash("Soprano Recorder (Single Holes)")};
  EEPROM.put(0, soprano);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(current() == FINGERING_SINGLE_HOLE_RECORDER && savedPreset == current());
  for (uint8_t i = 0; i < TOTAL_FINGERINGS; ++i) {
    assert(strcmp(fingerings[i].name, "Grande Cornemuse (20 pouces)") != 0);
    assert(strcmp(fingerings[i].name, "Low G Chanter (Seven-Finger Tonic)") != 0);
  }
  for (const char *name : {"Grande Cornemuse (20 pouces)", "Low G Chanter (Seven-Finger Tonic)"}) {
    const SavedPreset removed{STANDARD_MAGIC, nameHash(name)};
    EEPROM.put(0, removed);
    begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
    assert(current() == FINGERING_GAITA_GALEGA && savedPreset == NONE);
    command(GET);
    assert(reply[11] == 13 && reply[13] == FIRMWARE_VERSION[0] && reply[14] == FIRMWARE_VERSION[1] && reply[15] == FIRMWARE_VERSION[2]);
  }
  const SavedPreset old{STORAGE_MAGIC, nameHash(fingerings[FINGERING_OHMI_HIGHLAND].name)};
  EEPROM.put(0, old);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(current() == FINGERING_OHMI_HIGHLAND && layout == NONE);
  command(LAYOUT_GET);
  assert(reply[8] == 0 && reply[12] == NONE);

  command(LAYOUT_SET, STANDARD);
  assert(reply[8] == 0 && current() == FINGERING_GAITA_GALEGA && layout == STANDARD);
  command(APPLY, FINGERING_OHMI_HIGHLAND);
  assert(reply[8] == 1 && current() == FINGERING_GAITA_GALEGA);
  command(APPLY, FINGERING_OHMI_HIGHLAND_7_HOLE);
  assert(reply[8] == 0 && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  command(SAVE);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);

  EEPROM.success = false;
  command(LAYOUT_SET, OHMI);
  assert(reply[8] == 2 && layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  EEPROM.success = true;
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == STANDARD && current() == FINGERING_OHMI_HIGHLAND_7_HOLE);
  command(LAYOUT_SET, OHMI);
  assert(reply[8] == 0 && current() == FINGERING_OHMI_HIGHLAND);
  command(APPLY, FINGERING_GAITA_GALEGA);
  assert(reply[8] == 1 && current() == FINGERING_OHMI_HIGHLAND);
  command(LAYOUT_SET, 2);
  assert(reply[8] == 1 && layout == OHMI);
  begin(FINGERING_GAITA_GALEGA, XIAO_MIDI);
  assert(layout == OHMI && current() == FINGERING_OHMI_HIGHLAND);

  begin(FINGERING_GAITA_GALEGA, XIAO_AUDIO);
  setAudioStatus(AUDIO_READY);
  registerSounds(8, 3);
  command(SOUND_GET, 1);
  assert(replyLength == 18);
  command(SOUND_GET, 2);
  assert(replyLength == 20 && reply[17] == NONE && reply[18] == audioDrone());
  command(TONIC_APPLY, 72);
  assert(audioTonic() == 72 && audioDrone() == 48);
  command(DRONE_APPLY, 43);
  assert(reply[8] == 0 && reply[17] == 43 && reply[18] == 43 && audioDrone() == 43);
  command(TONIC_APPLY, 74);
  assert(audioTonic() == 74 && audioDrone() == 43);
  command(DRONE_APPLY, 23);
  assert(reply[8] == 1 && audioDrone() == 43);
  // The simulated board here is XIAO_AUDIO regardless of host build flags.
  command(DRONE_APPLY, 83);
  assert(reply[8] == 0 && audioDrone() == 83);
  command(DRONE_APPLY, 43);
  command(DRONE_APPLY, 84);
  assert(reply[8] == 1 && audioDrone() == 43);
  command(TONIC_APPLY, NONE);
  assert(audioTonic() == fingerings[current()].table[1] && audioDrone() == audioTonic() - 24);
  command(SOUND_GET, 2);
  assert(reply[17] == NONE);
  setAudioStatus(AUDIO_NOT_DETECTED);
  command(DRONE_APPLY, 40);
  assert(reply[8] == 1 && reply[17] == NONE);

  // Pico 2 W Wi-Fi is MIDI-only. The browser owns sample playback.
  static_assert(PICO2W_WIRELESS == 15, "Stable wireless identity");
  EEPROM.put(0, SavedPreset{});
  storedBreath = NONE;
  readBreathOk = writeBreathOk = true;
  configureBreathStorage(readTestBreath, writeTestBreath);
  setAudioStatus(AUDIO_UNSUPPORTED);
  begin(FINGERING_GAITA_GALEGA, PICO2W_WIRELESS);
  command(GET, 5);
  assert(replyLength == 21 && reply[12] == 15 && reply[16] == 'M');
  assert(reply[17] == 0 && reply[18] == AUDIO_UNSUPPORTED && reply[19] == FEATURE_BREATH_CONTROL);
  command(LATENCY, 3);
  assert(reply[12] == 3 && reply[13] == 40);
  command(APPLY, FINGERING_GREAT_HIGHLAND_BAGPIPE);
  command(SAVE);
  assert(reply[8] == 0);
  command(BREATH_SET, 1);
  command(BREATH_SAVE);
  assert(reply[8] == 0 && storedBreath == 1);
  begin(FINGERING_GAITA_GALEGA, PICO2W_WIRELESS);
  assert(breathMode() && current() == FINGERING_GREAT_HIGHLAND_BAGPIPE);
#ifdef ARDUINO_SEEED_XIAO_RP2040
  begin(FINGERING_GAITA_GALEGA,XIAO_MIDI);
  FunctionSettings buttons;
  attachFunctionButton(buttons);
  uint8_t save[] = {0xf0,0x7d,'O','P',0x26,1,23,1,8,9,10,16,17,18,0xf7};
  receive(save,sizeof save);
  assert(reply[8]==0 && buttons.values[0]==8);
  save[8]=16;
  receive(save,sizeof save);
  assert(reply[8]==1 && buttons.values[0]==8);
  FunctionSettings reload;
  attachFunctionButton(reload);
  assert(reload.values[0]==8 && reload.values[2]==10);
  reload.count=3;
  uint8_t extra[] = {0xf0,0x7d,'O','P',0x26,1,23,2,1,6,4,7,25,26,27,0xf7};
  receive(extra,sizeof extra);
  assert(reply[8]==0 && reload.extra[0][0]==6);
  extra[8]=2; extra[9]=11;
  receive(extra,sizeof extra);
  assert(reply[8]==0 && reload.extra[1][0]==11);
  extra[8]=3;
  receive(extra,sizeof extra);
  assert(reply[8]==1);
  FunctionSettings three;
  three.count=3;
  attachFunctionButton(three);
  assert(three.values[0]==8 && three.extra[0][0]==6 && three.extra[1][0]==11);
  BreathControl testBreath;
  attachBreath(testBreath);
  command(TOUCH_GET,3);
  assert(replyLength==40 && reply[17]==8 && reply[27]==6 && reply[33]==11);
  command(TOUCH_GET,2);
  assert(replyLength==28);
  assert(three.levelInput(true,512)==512);
  assert(three.levelInput(false,205)==205);
  extra[8]=1;extra[9]=12;extra[10]=13;
  receive(extra,sizeof extra);
  assert(reply[8]==0 && three.assigned(FunctionSettings::MasterDown));
  three.adjustLevel(FunctionSettings::MasterDown);
  assert(three.masterLevel==45 && three.levelInput(true,1023)==460);
  assert(three.levelInput(false,1023)==1023);
  extra[8]=2;extra[9]=14;extra[10]=15;
  receive(extra,sizeof extra);
  assert(reply[8]==0 && three.assigned(FunctionSettings::DroneDown));
  for(int i=0;i<25;++i)three.adjustLevel(FunctionSettings::DroneDown);
  assert(three.droneLevel==0 && three.levelInput(false,1023)==0);
  for(int i=0;i<25;++i)three.adjustLevel(FunctionSettings::MasterUp);
  assert(three.masterLevel==100 && three.levelInput(true,0)==1023);
  three.pressMask=5;
  command(TOUCH_GET,4);
  assert(replyLength==43 && (reply[39]&7)==5 && reply[42]==247);
  three.count=0;
  command(TOUCH_GET,4);
  assert(replyLength==18);
  three.count=2;
  three.pressMask=2;
  command(TOUCH_GET,4);
  assert(replyLength==37 && reply[27]==12 && (reply[33]&7)==2);
  receive(extra,sizeof extra);
  assert(reply[8]==1);
  three.count=1;
  three.pressMask=1;
  command(TOUCH_GET,4);
  assert(replyLength==31 && (reply[27]&7)==1 && reply[30]==247);
#endif
}
