// pico2w_openpipe_wifi 26.3.26 | OpenPipe by Xulio Coira / OpenPipe Labs.
// GPL-3.0-or-later. See repository credits and LICENSE.
// Raspberry Pi Pico 2 W, Adafruit TinyUSB, IPv4 + Bluetooth.
// See Wiring.h. Leave the sensor at rest when enabling Breath.
// 2 = XGZP6847A, 5 V, 0–5 kPa. 1 = MPX5010GP, 5 V, 0–10 kPa.
// Both need the 10k/15k divider. Select Touch if the sensor is absent.
#define PRESSURE_SENSOR 2
// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// To edit custom fingerings, use ../libraries/OPENPIPE2026/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_4_HOLE_HIGHLAND                // E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE        // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES             // E5 = ON
#define FINGERING FINGERING_GAITA_GALEGA               // Default. E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_SACKPIPA                   // E5 = ON, A tonic
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G // E5 = ON, G5 tonic
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC // E5 = ON, G4 tonic
//#define FINGERING FINGERING_SINGLE_HOLE_RECORDER // T1 and 1-7, T2 = bell (either unless assigned)
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
#endif
#if PRESSURE_SENSOR != 1 && PRESSURE_SENSOR != 2
#error "Choose 1 or 2 for PRESSURE_SENSOR"
#endif
#if !defined(ARDUINO_RASPBERRY_PI_PICO_2W) || !defined(USE_TINYUSB) || !ENABLE_BLE
#error "Choose Raspberry Pi Pico 2 W, Adafruit TinyUSB and IPv4 + Bluetooth"
#endif

#include <Wire.h>
#include <EEPROM.h>
#include <Control_Surface.h>
#include <MIDI_Interfaces/BluetoothMIDI_Interface.hpp>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include <BreathControl.h>
#include <PlayingGate.h>
#include "Radio.h"

static_assert(FINGERING < TOTAL_FINGERINGS, "Invalid fingering");
USBMIDI_Interface wired;
BluetoothMIDI_Interface *wireless = nullptr;
BreathControl breath(PRESSURE_SENSOR);
uint8_t presetId=FINGERING, playingNote=255, cc2=0;
bool usingBreath=false, sensorOK=false;
uint32_t lastPressure=0, lastProbe=0;

bool readMode(uint8_t &v) {
  v=EEPROM.read(16)==0xBC ? EEPROM.read(17) : OpenPipeConfig::NONE;
  if(v>1) v=OpenPipeConfig::NONE;
  return true;
}
bool writeMode(uint8_t v) {
  EEPROM.write(16,0xBC);
  EEPROM.write(17,v);
  return EEPROM.commit() && EEPROM.read(17)==v;
}

#include "Network.h"

struct ChanterCallbacks : MIDI_Callbacks {
  void onSysExMessage(MIDI_Interface &port, SysExMessage msg) override {
    uint8_t reply[OpenPipeConfig::MAX_FRAME];
    size_t n=handleRequest(msg.data,msg.length,reply,&port==&wired,false);
    if(n) port.sendSysEx(reply,n);
  }
} callbacks;

struct MidiState {
  uint8_t note=255, expression=255;
  bool connected=false;
  void update(MIDI_Interface &port, bool ready) {
    if(!ready){connected=false;return;}
    if(!connected){
      connected=true;
      note=expression=255;
      port.sendProgramChange({66,Channel_1});
    }
    const bool changed=note!=playingNote;
    if(changed && note!=255) port.sendNoteOff({note,Channel_1},0);
    const uint8_t level=usingBreath ? cc2 : 127;
    if(level!=expression){
      port.sendControlChange({2,Channel_1},level);
      expression=level;
    }
    if(changed && playingNote!=255) port.sendNoteOn({playingNote,Channel_1},127);
    if(changed) port.sendNow();
    note=playingNote;
  }
} usbState, bleState;

void probeTouch(){
  lastProbe=millis();
  Wire.beginTransmission(0x5A);
  const bool present=Wire.endTransmission()==0;
  if(present && !sensorOK){
    Mpr121.config();
    Mpr121.setFingering(presetId);
  }
  sensorOK=present;
}
void setup(){
  TinyUSBDevice.setProductDescriptor("OpenPipe Pico 2W USB MIDI");
  Serial.begin(115200);
  analogReadResolution(10);
  Wire.setSDA(4); Wire.setSCL(5);
  Wire.begin(); Wire.setTimeout(20,true);
  OpenPipeConfig::attachBreath(breath);
  OpenPipeConfig::configureBreathStorage(readMode,writeMode);
  OpenPipeConfig::begin(FINGERING,OpenPipeConfig::PICO2W_WIRELESS);
  presetId=OpenPipeConfig::current();
  loadRadio();
  wired.setCallbacks(callbacks);
  if(radioMode & radioBLE){
    static BluetoothMIDI_Interface ble;
    wireless=&ble;
    ble.setName("OpenPipe Pico 2W BLE MIDI");
    ble.setCallbacks(callbacks);
  }
  MIDI_Interface::beginAll();
  probeTouch();
  if(radioMode & radioAP) startNetwork();
}
void loop(){
  MIDI_Interface::updateAll();
  const uint32_t now=millis();
  if(presetId!=OpenPipeConfig::current()){
    presetId=OpenPipeConfig::current();
    Mpr121.setFingering(presetId);
  }
  if(usingBreath!=OpenPipeConfig::breathMode()){
    usingBreath=OpenPipeConfig::breathMode();
    breath.reset();
  }
  if(usingBreath && now-lastPressure>=5){
    lastPressure=now;
    breath.update(uint32_t(analogRead(26))*3300/1023);
  }
  if(now-lastProbe>=500) probeTouch();
  OpenPipeConfig::setTouchMask(sensorOK ? Mpr121.readFingers() : 0);
  const bool gate=sensorOK && playingGate(usingBreath,breath.on(),
    FINGERING_USES_ON_SENSOR[presetId],Mpr121.isON());
  playingNote=OpenPipeConfig::filterNote(sensorOK ? Mpr121.note : 255,gate,micros());
  cc2=usingBreath ? breath.expression() : 127;
  usbState.update(wired,TinyUSBDevice.mounted());
  if(wireless) bleState.update(*wireless,wireless->isConnected());
  if(apReady) serviceNetwork();
}
