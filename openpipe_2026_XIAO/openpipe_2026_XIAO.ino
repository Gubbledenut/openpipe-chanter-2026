// ohmi_2026_XIAO_Audio: OHMI USB MIDI and headphone chanter for Seeed Studio XIAO RP2040.
// Firmware version: 26.3.21

// Hardware options. Change the numbers here before compiling.
// 1 = MPX5010GP, 2 = XGZP6847A (5 V, 0-5 kPa, 0.5-4.5 V).
// Open Wiring.h in the Arduino tab list for connections. No settings there.
// Select Breath in Configurator at rest. Use Touch if no sensor is fitted.
#define PRESSURE_SENSOR 2
// 0 = MIDI only, 1 = detect TLV320DAC3100 breakout.
#define USE_DAC 1
// Optional normally open button from D10 (GPIO3) to GND. Leave open if absent.
// Playing gestures only. Release the switch after startup to arm it.
#if PRESSURE_SENSOR != 1 && PRESSURE_SENSOR != 2
#error "Select PRESSURE_SENSOR 1 or 2"
#endif
#if USE_DAC != 0 && USE_DAC != 1
#error "Select USE_DAC 0 or 1"
#endif
// Revision timestamp: 2026-12-07T22:24:49+10:00 (Australia/Brisbane)
// Further developed by David Jacobs with ChatGPT, 28 November 2026.
//
// OpenPipe acknowledgements
// Xulio Coira, original OpenPipe project.
// MPR121 driver adapted from OpenPipe Labs (copyright 2017).
// Fingering generator adapted from Xulio Coira (copyright 2017).
// Upstream: https://github.com/openpipelabs/OpenPipeLibrary
// Adapted for ohmi_2026_XIAO, 2026-11-28. The reused code is GPL-3.0-or-later.
// See the original notices in Mpr121.h and fingerings.py and the LICENSE file.
// Arduino-Pico board package: Seeed XIAO RP2040, USB Stack: Adafruit TinyUSB.

#include <Arduino.h>
#include <EEPROM.h>

#if !defined(ARDUINO_SEEED_XIAO_RP2040)
#error "Select Seeed XIAO RP2040 under Tools > Board."
#elif !defined(USE_TINYUSB)
#error "Select Adafruit TinyUSB under Tools > USB Stack."
#else

#include <Adafruit_TinyUSB.h>
#include <Wire.h>
// Shared OPENPIPE2026 files, relative to this sketch folder:
// MPR121 driver: ../libraries/OPENPIPE2026/src/Mpr121.cpp and Mpr121.h
// Fingering generator: ../libraries/OPENPIPE2026/fingerings.py
// Generated tables: ../libraries/OPENPIPE2026/src/Fingerings.h
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include <BreathControl.h>
#include <PlayingGate.h>
#include "Headphones.h"
#include "FunctionButton.h"

constexpr uint8_t FUNCTION_PIN=D10;
FunctionButton functionSwitch;
OpenPipeConfig::FunctionSettings functions;
uint16_t lastTouch=0, panicTouch=0;
uint8_t pulseCC=255;
uint32_t pulseStarted=0;
bool reportedBreathFault=false;

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;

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
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES // E5 = ON; partial holes open
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
#endif

uint8_t activeSound = DEFAULT_SOUND_BANK;
uint8_t activeAudioTonic;
bool audioReady = false;
bool audioStartupPending = true;
uint32_t touchStartedAt = 0;
constexpr uint32_t DAC_START_DELAY_MS = 1200;

static_assert(FINGERING >= 0 && FINGERING < TOTAL_FINGERINGS,
              "Select a fingering listed in Fingerings.h.");
uint8_t activeFingering = FINGERING;

Adafruit_USBD_MIDI usbMidi;
uint8_t soundingNote = NO_NOTE;
bool programSent = false;
uint32_t lastValidNote = 0;
bool hasPlayed = false;
constexpr uint8_t MASTER_POT = 26;      // XIAO D0
constexpr uint8_t EXPRESSION_POT = 27;  // XIAO D1
constexpr uint8_t BREATH_PIN = 28;      // XIAO D2 / GPIO28 / ADC2
constexpr int BREATH_STORAGE_ADDRESS = 8;
constexpr uint8_t MIDI_EXPRESSION_CC = 2;
uint32_t lastPotRead = 0;
uint32_t lastBreathRead = 0;
BreathControl breath{PRESSURE_SENSOR};
bool breathActive = false;
uint8_t lastExpression = 255;

bool sendMidi(uint8_t message, uint8_t data1, uint8_t data2);

bool readBreathSetting(uint8_t &mode) {
  mode = EEPROM.read(BREATH_STORAGE_ADDRESS);
  if (mode == 0xff) mode = OpenPipeConfig::NONE;
  return true;
}

bool writeBreathSetting(uint8_t mode) {
  EEPROM.write(BREATH_STORAGE_ADDRESS, mode);
  return EEPROM.commit() && EEPROM.read(BREATH_STORAGE_ADDRESS) == mode;
}

void serviceBreathExpression(bool active) {
  if (!TinyUSBDevice.mounted()) {
    lastExpression = 255;
    return;
  }
  const uint8_t expression = active ? breath.expression() : 127;
  if ((active || lastExpression != 255) && expression != lastExpression &&
      sendMidi(0xB0, MIDI_EXPRESSION_CC, expression)) {
    lastExpression = expression;
  }
  if (!active && lastExpression == 127) lastExpression = 255;
}

bool sendMidi(uint8_t message, uint8_t data1, uint8_t data2) {
  // USB-MIDI event packet on cable 0. For these messages the CIN matches
  // the high nibble of the MIDI status byte.
  const uint8_t packet[] = {
    uint8_t(message >> 4), uint8_t(message | (MIDI_CHANNEL - 1)), data1, data2
  };
  return usbMidi.writePacket(packet);
}

void readPots(uint32_t now) {
  if (now - lastPotRead < 10) {
    return;
  }
  lastPotRead = now;
  const uint16_t master = analogRead(MASTER_POT);
  const uint16_t expression = analogRead(EXPRESSION_POT);
  setHeadphoneControls(master, expression);
}

void functionCC(uint8_t cc,uint8_t value){
  if(TinyUSBDevice.mounted())sendMidi(0xB0,cc,value);
}

void serviceFunctionButton(){
  using F=OpenPipeConfig::FunctionSettings;
  const uint32_t now=millis();
  if(pulseCC!=255 && now-pulseStarted>=80){
    functionCC(pulseCC,0);
    pulseCC=255;
  }
  const auto event=functionSwitch.poll(digitalRead(FUNCTION_PIN)==LOW,now);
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
      lastExpression=255;
      break;
  }
}

void setup() {
  pinMode(FUNCTION_PIN,INPUT_PULLUP);
  // Hold the powered DAC in reset before starting the shared I²C bus.
  if (USE_DAC) holdHeadphonesInReset();
  Wire.setTimeout(20, true);
  analogReadResolution(10);
  // Arduino-Pico starts USB before setup. Reattach with the complete descriptor.
  TinyUSBDevice.detach();
  TinyUSBDevice.setProductDescriptor("OpenPipe2026");
  usbMidi.setStringDescriptor("OpenPipe2026");
  Serial.begin(115200);  // USB serial allows later auto-reboot for Arduino uploads.
  usbMidi.begin();
  delay(500);
  TinyUSBDevice.attach();
  // Arduino-Pico's XIAO variant uses D4 and D5 for the default Wire bus.
  Mpr121.config();
  OpenPipeConfig::attachBreath(breath);
  OpenPipeConfig::configureBreathStorage(readBreathSetting, writeBreathSetting);
  OpenPipeConfig::begin(FINGERING, USE_DAC ? OpenPipeConfig::XIAO_AUDIO : OpenPipeConfig::XIAO_MIDI);
  OpenPipeConfig::attachFunctionButton(functions);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  OpenPipeConfig::setAudioStatus(USE_DAC ? OpenPipeConfig::AUDIO_NOT_DETECTED : OpenPipeConfig::AUDIO_UNSUPPORTED);
  touchStartedAt = millis();
}

void startHeadphonesWhenReady() {
  if (!audioStartupPending || millis() - touchStartedAt < DAC_START_DELAY_MS) return;
  audioStartupPending = false;
  activeAudioTonic = OpenPipeConfig::audioTonic();
  const auto audioStatus = beginHeadphones(activeAudioTonic, audioBank(activeSound));
  audioReady = audioStatus == OpenPipeConfig::AUDIO_READY;
  OpenPipeConfig::setAudioStatus(audioStatus);
  if (USE_DAC && audioReady) {
    OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, DEFAULT_SOUND_BANK);
  } else {
    holdHeadphonesInReset();
  }
}

void loop() {
  OpenPipeConfig::poll();
  serviceFunctionButton();
  const bool fingeringChanged = activeFingering != OpenPipeConfig::current();
  if (fingeringChanged) {
    activeFingering = OpenPipeConfig::current();
    Mpr121.setFingering(activeFingering);
    hasPlayed = false;
  }
  const bool requestedBreath = OpenPipeConfig::breathMode();
  if (requestedBreath != breathActive) {
    breathActive = requestedBreath;
    reportedBreathFault=false;
    breath.reset();
  }
  if (breathActive && millis() - lastBreathRead >= 5) {
    lastBreathRead = millis();
    breath.update(uint32_t(analogRead(BREATH_PIN)) * 3300 / 1023);
    if(breath.ready() && !breath.valid() && !reportedBreathFault){
      if(Serial)Serial.println("OpenPipe: invalid breath baseline. Check wiring or select Touch.");
      reportedBreathFault=true;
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
      const int16_t fingeringTonic = fingerings[activeFingering].table[1];
      const int8_t transpose = int16_t(activeAudioTonic) - fingeringTonic;
      setHeadphoneBank(activeAudioTonic, audioBank(activeSound), transpose, activeDrone);
    }
    readPots(millis());
  }
  lastTouch=Mpr121.readFingers();
  OpenPipeConfig::setTouchMask(lastTouch);
  const bool on = Mpr121.isON();
  const bool useOnSensor = FINGERING_USES_ON_SENSOR[activeFingering];
  const bool playing = playingGate(breathActive, breath.on(), useOnSensor, on);
  if(functions.muted && (!playing || (!breathActive && !useOnSensor && lastTouch!=panicTouch)))
    functions.muted=false;
  const uint8_t raw=OpenPipeConfig::filterNote(Mpr121.note, playing && !functions.muted, micros());
  const uint8_t note=functions.muted || raw==NO_NOTE ? NO_NOTE :
    constrain(int(raw)+functions.shift,0,127);
  if (USE_DAC) startHeadphonesWhenReady();
  if (USE_DAC && audioReady) {
    if (note != NO_NOTE) {
      hasPlayed = true;
      lastValidNote = millis();
    }
    const bool droneOn = breathActive || useOnSensor ? playing :
      hasPlayed && millis() - lastValidNote < 120;
    serviceHeadphones(note, droneOn && functions.drone && !functions.muted);
  }

  if (!TinyUSBDevice.mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    lastExpression = 255;
    return;
  }

  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) {
      return;
    }
  }
  serviceBreathExpression(breathActive);

  if (note == soundingNote) {
    return;
  }

  if (soundingNote != NO_NOTE) {
    if (!sendMidi(0x80, soundingNote, 0)) {
      return;
    }
    soundingNote = NO_NOTE;
  }

  if (note != NO_NOTE && sendMidi(0x90, note, 127)) {
    soundingNote = note;
  }
}

#endif
