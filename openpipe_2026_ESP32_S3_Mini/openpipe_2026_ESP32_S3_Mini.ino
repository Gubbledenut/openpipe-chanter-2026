// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
// OpenPipe 2026 ESP32 S3 Mini for Waveshare ESP32-S3-Zero (WS-25081).
// Firmware version: 26.3.22

// Hardware options. Change the numbers here before compiling.
// 1 = MPX5010GP, 2 = XGZP6847A (5 V, 0-5 kPa, 0.5-4.5 V).
// Open Wiring.h in the Arduino tab list for connections. No settings there.
// Select Breath in Configurator at rest. Use Touch if no sensor is fitted.
#define PRESSURE_SENSOR 2
// 0 = MIDI only, 1 = detect TLV320DAC3100 breakout.
#define USE_DAC 1
// 1 = USB Serial Monitor report every 2 seconds at 115200. Send i at rest
// to recheck the DAC address. 0 = disable reporting.
#define I2C_DIAGNOSTICS 1
// 1 = optional normally open switch from GPIO10 to GND (safe if absent).
// Hold while powering up for USB upload. Release for normal playing.
// 0 = leave GPIO10 untouched. Onboard BOOT works in either configuration.
#define USE_GPIO10_SWITCH 1
#if USE_GPIO10_SWITCH != 0 && USE_GPIO10_SWITCH != 1
#error "Select USE_GPIO10_SWITCH 0 or 1"
#endif
#if PRESSURE_SENSOR != 1 && PRESSURE_SENSOR != 2
#error "Select PRESSURE_SENSOR 1 or 2"
#endif
#if USE_DAC != 0 && USE_DAC != 1
#error "Select USE_DAC 0 or 1"
#endif
// Revision timestamp: 2026-12-10 (Australia/Brisbane)
// Developed by David Jacobs with ChatGPT, 7 December 2026.
// Uses OpenPipe fingering tables. See LICENSE.
// USB and BLE MIDI work without audio hardware. An optional TLV320DAC3100
// provides headphone audio and two potentiometers control master and drone.

#include <Arduino.h>
#if !defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || ARDUINO_USB_MODE != 0
#error "Select Waveshare ESP32-S3-Zero and USB-OTG (TinyUSB)."
#endif

#include <USB.h>
#include <esp32-hal-tinyusb.h>
#include <USBMIDI.h>
#include <USBCDC.h>
#include <tusb.h>
#include <Wire.h>
#include <Preferences.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include "BleMidi.h"
#include "Headphones.h"
#include <BreathControl.h>
#include <PlayingGate.h>
#include "FunctionButton.h"

constexpr uint8_t FUNCTION_PIN=0; // BOOT, active low after startup
#if USE_GPIO10_SWITCH
constexpr uint8_t EXTERNAL_FUNCTION_PIN=10;
#endif
FunctionButton bootSwitch;
OpenPipeConfig::FunctionSettings functions;
uint16_t lastTouch=0, panicTouch=0;
uint8_t pulseCC=255;
uint32_t pulseStarted=0;

// Fingering: comment out the active #define and uncomment your choice.
// Keep one active as the startup default. The USB Configurator can override it.
// Edit custom fingerings in ../libraries/OPENPIPE2026/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_4_HOLE_HIGHLAND                        // Original five-pad layout; E5 is finger 4.
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE                 // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE              // T2 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES                     // T2 = ON
#define FINGERING FINGERING_GAITA_GALEGA                       // Default. T2 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA                    // T2 = ON
//#define FINGERING FINGERING_SACKPIPA                           // T2 = ON
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G      // T2 = ON
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC    // T2 = ON
//#define FINGERING FINGERING_SINGLE_HOLE_RECORDER // T1 and 1-7, T2 unused
//#define FINGERING FINGERING_OH_4_C                             // Legacy; T2 = ON
//#define FINGERING FINGERING_OH_4_D                             // Legacy; T2 = ON
#endif

constexpr char USB_MIDI_NAME[] = "OpenPipe2026";
USBMIDI usbMidi(USB_MIDI_NAME);
#if !ARDUINO_USB_CDC_ON_BOOT
USBCDC usbSerial;
#endif
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint8_t MIDI_PROGRAM = 66;
constexpr uint32_t TOUCH_POLL_US = 1000;
constexpr uint8_t MPR121_SDA_PIN = 8;
constexpr uint8_t MPR121_SCL_PIN = 9;
constexpr uint8_t MASTER_POT_PIN = 1;
constexpr uint8_t DRONE_POT_PIN = 2;
constexpr uint8_t BREATH_PIN = 3;
constexpr uint32_t DAC_START_DELAY_MS = 1200;
static_assert(FINGERING < TOTAL_FINGERINGS, "Select a fingering from Fingerings.h.");

uint8_t activeFingering = FINGERING;
uint8_t soundingNote = NO_NOTE;
bool programSent = false;
uint8_t bleSoundingNote = NO_NOTE;
bool bleProgramSent = false;
uint32_t lastPoll = 0;
uint32_t lastPotRead = 0;
uint32_t touchStartedAt = 0;
uint32_t lastValidNote = 0;
uint8_t activeSound = DEFAULT_SOUND_BANK;
uint8_t activeAudioTonic = 0;
bool audioReady = false;
bool audioStartupPending = true;
bool hasPlayed = false;
BreathControl breath{PRESSURE_SENSOR};
bool breathActive = false;
bool reportedBreathFault = false;
uint32_t lastBreathRead = 0;
uint8_t usbExpression = 255;
uint8_t bleExpression = 255;

void reportBreathFault() {
#if ARDUINO_USB_CDC_ON_BOOT
  Serial.println("OpenPipe: breath sensor baseline invalid; switch back to touch and check wiring.");
#else
  usbSerial.println("OpenPipe: breath sensor baseline invalid; switch back to touch and check wiring.");
#endif
}

bool readBreathSetting(uint8_t &mode) {
  Preferences settings;
  if (!settings.begin("op-breath")) {
#if ARDUINO_USB_CDC_ON_BOOT
    Serial.println("OpenPipe: breath settings storage unavailable; using Touch.");
#else
    usbSerial.println("OpenPipe: breath settings storage unavailable; using Touch.");
#endif
    return false;
  }
  const bool exists = settings.isKey("mode");
  mode = exists ? settings.getUChar("mode", OpenPipeConfig::NONE) : OpenPipeConfig::NONE;
  settings.end();
  if (exists && mode > 1) {
#if ARDUINO_USB_CDC_ON_BOOT
    Serial.println("OpenPipe: invalid breath setting; using Touch.");
#else
    usbSerial.println("OpenPipe: invalid breath setting; using Touch.");
#endif
    mode = OpenPipeConfig::NONE;
  }
  return true;
}

bool writeBreathSetting(uint8_t mode) {
  Preferences settings;
  if (!settings.begin("op-breath")) return false;
  const bool success = settings.putUChar("mode", mode) == sizeof(mode);
  settings.end();
  return success;
}

bool sendMidi(uint8_t status, uint8_t first, uint8_t second) {
  midiEventPacket_t packet{uint8_t(status >> 4), status, first, second};
  return usbMidi.writePacket(&packet);
}

void serviceUsbMidi(uint8_t note) {
  if (!tud_mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    usbExpression = 255;
    return;
  }
  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) return;
  }
  if (note != soundingNote) {
    if (soundingNote != NO_NOTE) {
      if (!sendMidi(0x80, soundingNote, 0)) return;
      soundingNote = NO_NOTE;
    }
    if (note != NO_NOTE) {
      if (!sendMidi(0x90, note, 127)) return;
      soundingNote = note;
    }
  }
  const uint8_t expression = breathActive ? breath.expression() : 127;
  if ((breathActive || usbExpression != 255) && usbExpression != expression &&
      sendMidi(0xB0, 2, expression)) usbExpression = expression;
  if (!breathActive && usbExpression == 127) usbExpression = 255;
}

void serviceBleMidi(uint8_t note) {
  if (!bleMidiReady() || !bleMidiSubscribed()) {
    bleProgramSent = false;
    bleSoundingNote = NO_NOTE;
    bleExpression = 255;
    return;
  }
  if (!bleProgramSent) {
    if (!sendBleMidi(0xC0, MIDI_PROGRAM, 0)) return;
    bleProgramSent = true;
  }
  if (note != bleSoundingNote) {
    if (bleSoundingNote != NO_NOTE) {
      if (!sendBleMidi(0x80, bleSoundingNote, 0)) return;
      bleSoundingNote = NO_NOTE;
    }
    if (note != NO_NOTE) {
      if (!sendBleMidi(0x90, note, 127)) return;
      bleSoundingNote = note;
    }
  }
  const uint8_t expression = breathActive ? breath.expression() : 127;
  if ((breathActive || bleExpression != 255) && bleExpression != expression &&
      sendBleMidi(0xB0, 2, expression)) bleExpression = expression;
  if (!breathActive && bleExpression == 127) bleExpression = 255;
}

void serviceBleConfigurator() {
  uint8_t request[OpenPipeConfig::MAX_FRAME];
  size_t requestLength = 0;
  if (!readBleMidiSysEx(request, sizeof(request), requestLength)) return;

  uint8_t response[OpenPipeConfig::MAX_FRAME];
  size_t responseLength = 0;
  if (OpenPipeConfig::processBleSysEx(request, requestLength, response,
                                      sizeof(response), responseLength)) {
    sendBleMidiSysEx(response, responseLength);
  }
}

void functionCC(uint8_t cc,uint8_t value){
  if(tud_mounted())sendMidi(0xB0,cc,value);
  if(bleMidiReady() && bleMidiSubscribed())sendBleMidi(0xB0,cc,value);
}

void serviceFunctionButton(){
  using F=OpenPipeConfig::FunctionSettings;
  const uint32_t now=millis();
  if(pulseCC!=255 && now-pulseStarted>=80){
    functionCC(pulseCC,0);
    pulseCC=255;
  }
  bool down=digitalRead(FUNCTION_PIN)==LOW;
#if USE_GPIO10_SWITCH
  down=down || digitalRead(EXTERNAL_FUNCTION_PIN)==LOW;
#endif
  const auto event=bootSwitch.poll(down,now);
  if(event==FunctionButton::Idle)return;
  const uint8_t action=functions.values[event];
  switch(action){
    case F::Drone: functions.drone=!functions.drone;break;
    case F::NextBank: case F::PreviousBank:
      OpenPipeConfig::stepBank(action==F::NextBank?1:-1);break;
    case F::NextPreset: case F::PreviousPreset:
      OpenPipeConfig::stepPreset(action==F::NextPreset?1:-1);break;
    case F::Activation: OpenPipeConfig::toggleActivation();break;
    case F::Up: case F::Down:
      functions.shift=constrain(int(functions.shift)+(action==F::Up?1:-1),-12,12);
      break;
    case F::Calibrate:
      if(breathActive && !breath.on()){breath.reset();reportedBreathFault=false;}
      break;
    case F::Control:
      if(pulseCC!=255)functionCC(pulseCC,0);
      pulseCC=functions.values[event+3];
      functionCC(pulseCC,127);
      pulseStarted=now;
      break;
    case F::Panic:
      functions.muted=true;
      panicTouch=lastTouch;
      hasPlayed=false;
      if(pulseCC!=255){functionCC(pulseCC,0);pulseCC=255;}
      functionCC(120,0);functionCC(64,0);functionCC(123,0);functionCC(121,0);
      usbExpression=bleExpression=255;
      break;
  }
}

void setup() {
  pinMode(FUNCTION_PIN,INPUT_PULLUP);
  if (USE_DAC) holdHeadphonesInReset();
#if USE_GPIO10_SWITCH
  // Only a continuous startup hold requests the S3 ROM downloader.
  pinMode(EXTERNAL_FUNCTION_PIN,INPUT_PULLUP);
  delay(2);
  const uint32_t start=millis();
  while(digitalRead(EXTERNAL_FUNCTION_PIN)==LOW){
    if(millis()-start>=500){
      usb_persist_restart(RESTART_BOOTLOADER);
      break;
    }
    delay(5);
  }
#endif
  analogReadResolution(10);
  analogSetPinAttenuation(BREATH_PIN, ADC_11db);
  USB.productName(USB_MIDI_NAME);
  usbMidi.begin();
#if !ARDUINO_USB_CDC_ON_BOOT
  usbSerial.begin(115200);
#endif
  USB.begin();
  Wire.setPins(MPR121_SDA_PIN, MPR121_SCL_PIN);
  Mpr121.config();
  OpenPipeConfig::attachBreath(breath);
  OpenPipeConfig::configureBreathStorage(readBreathSetting, writeBreathSetting);
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::ESP32S3_BREATH_AUDIO);
  OpenPipeConfig::setAudioStatus(USE_DAC ? OpenPipeConfig::AUDIO_NOT_DETECTED : OpenPipeConfig::AUDIO_UNSUPPORTED);
  OpenPipeConfig::attachFunctionButton(functions);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  touchStartedAt = millis();
  startBleMidi();
}

void startHeadphonesWhenReady() {
  if (!audioStartupPending || millis() - touchStartedAt < DAC_START_DELAY_MS) return;
  audioStartupPending = false;
  activeAudioTonic = OpenPipeConfig::audioTonic();
  const auto status = beginHeadphones(activeAudioTonic, audioBank(activeSound));
  audioReady = status == OpenPipeConfig::AUDIO_READY;
  OpenPipeConfig::setAudioStatus(status);
  if (USE_DAC && audioReady) {
    const int8_t transpose = int16_t(activeAudioTonic) - int16_t(fingerings[activeFingering].table[1]);
    setHeadphoneBank(activeAudioTonic, audioBank(activeSound), transpose);
    OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, DEFAULT_SOUND_BANK);
  } else {
    holdHeadphonesInReset();
  }
}

#if I2C_DIAGNOSTICS
// Periodic reports reuse normal transactions. Only an explicit request at
// rest adds an address probe. Never release a failed codec from reset here.
void reportI2C(bool playing) {
#if ARDUINO_USB_CDC_ON_BOOT
  auto &port = Serial;
#else
  auto &port = usbSerial;
#endif
  static uint32_t lastReport = 0;
  static uint32_t probeErrors = 0;
  const int input = port.available() ? port.read() : -1;
  const bool probe = input == 'i' || input == 'I';
  if (!probe && millis() - lastReport < 2000) return;
  lastReport = millis();
  if (port.availableForWrite() < 48) return;
  const bool sda = digitalRead(MPR121_SDA_PIN);
  const bool scl = digitalRead(MPR121_SCL_PIN);
  const char *dac = !USE_DAC ? "off" : audioStartupPending ? "starting" :
    dacStartupWireError() ? "startup probe failed" : !audioReady ? "setup/audio failed" : "started";
  int status = dacStartupWireError();
  if (probe && USE_DAC && audioReady) {
    if (playing) dac = "busy, retry at rest";
    else if (!sda || !scl) dac = "bus low, skipped";
    else {
      Wire.beginTransmission(0x18);
      status = Wire.endTransmission();
      if (status) ++probeErrors;
      dac = status ? "probe failed" : "ACK";
    }
  }
  port.printf("I2C SDA8=%d SCL9=%d | MPR121 0x5A %s errors=%lu | DAC 0x18 %s Wire=%d probeErrors=%lu\r\n",
    int(sda), int(scl), Mpr121.lastReadOK ? "ready" : "read failed",
    (unsigned long)Mpr121.readErrors, dac, status, (unsigned long)probeErrors);
}
#endif

void loop() {
  static uint8_t note = NO_NOTE;
  OpenPipeConfig::poll();
  serviceBleConfigurator();
  serviceFunctionButton();

  const uint8_t preset = OpenPipeConfig::current();
  const bool fingeringChanged = preset != activeFingering;
  if (fingeringChanged) {
    activeFingering = preset;
    Mpr121.setFingering(activeFingering);
    hasPlayed = false;
  }
  const bool wantedBreath = OpenPipeConfig::breathMode();
  if (wantedBreath != breathActive) {
    breathActive = wantedBreath;
    breath.reset();
    reportedBreathFault = false;
  }
  if (breathActive && millis() - lastBreathRead >= 5) {
    lastBreathRead = millis();
    breath.update(analogReadMilliVolts(BREATH_PIN));
    if (breath.ready() && !breath.valid() && !reportedBreathFault) {
      reportBreathFault();
      reportedBreathFault = true;
    }
  }
  if (USE_DAC && audioReady) {
    static uint8_t activeDrone = OpenPipeConfig::NONE;
    const uint8_t requestedTonic = OpenPipeConfig::audioTonic();
    const uint8_t requestedDrone = OpenPipeConfig::audioDrone();
    const uint8_t requestedSound = OpenPipeConfig::currentSound();
    if (fingeringChanged || activeSound != requestedSound || activeAudioTonic != requestedTonic || activeDrone != requestedDrone) {
      activeSound = requestedSound;
      activeAudioTonic = requestedTonic;
      activeDrone = requestedDrone;
      const int8_t transpose = int16_t(activeAudioTonic) - int16_t(fingerings[activeFingering].table[1]);
      setHeadphoneBank(activeAudioTonic, audioBank(activeSound), transpose, activeDrone);
    }
    if (millis() - lastPotRead >= 10) {
      lastPotRead = millis();
      setHeadphoneControls(analogRead(MASTER_POT_PIN), analogRead(DRONE_POT_PIN));
    }
  }

  const uint32_t now = micros();
  if (now - lastPoll >= TOUCH_POLL_US) {
    lastPoll = now;
    const uint16_t touch = Mpr121.readFingers();
    OpenPipeConfig::setTouchMask(touch);
    const bool useOn = FINGERING_USES_ON_SENSOR[activeFingering];
    const bool on = playingGate(breathActive, breath.on(), useOn, Mpr121.isON());
    lastTouch=touch;
    if(functions.muted && (!on || (!breathActive && !useOn && touch!=panicTouch)))
      functions.muted=false;
    note = OpenPipeConfig::filterNote(Mpr121.note, on && !functions.muted, micros());
  }

  const uint8_t played=functions.muted || note==NO_NOTE ? NO_NOTE :
    constrain(int(note)+functions.shift,0,127);
  serviceUsbMidi(played);
  serviceBleMidi(played);
  if (USE_DAC) startHeadphonesWhenReady();
  if (USE_DAC && audioReady) {
    if (played != NO_NOTE) {
      hasPlayed = true;
      lastValidNote = millis();
    }
    const bool useOn = FINGERING_USES_ON_SENSOR[activeFingering];
    const bool droneOn = breathActive || useOn
        ? playingGate(breathActive, breath.on(), useOn, Mpr121.isON())
        : hasPlayed && millis() - lastValidNote < 120;
    if (!serviceHeadphones(played, droneOn && functions.drone && !functions.muted)) {
      audioReady = false;
      holdHeadphonesInReset();
      OpenPipeConfig::registerSounds(0, OpenPipeConfig::NONE);
      OpenPipeConfig::setAudioStatus(OpenPipeConfig::AUDIO_SETUP_FAILED);
    }
  }
#if I2C_DIAGNOSTICS
  reportI2C(played != NO_NOTE);
#endif
}
