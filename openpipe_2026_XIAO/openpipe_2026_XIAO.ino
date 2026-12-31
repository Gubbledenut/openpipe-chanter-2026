// ohmi_2026_XIAO_Audio: OHMI USB MIDI and headphone chanter for Seeed Studio XIAO RP2040.
// Firmware version: 27.0.0

// Hardware options. Change the numbers here before compiling.
// 1 = MPX5010GP, 2 = XGZP6847A (5 V, 0-5 kPa, 0.5-4.5 V).
// Open Wiring.h in the Arduino tab list for connections. No settings there.
// Select Breath in Configurator at rest. Use Touch if no sensor is fitted.
#define PRESSURE_SENSOR 2
// 0 = MIDI only, 1 = detect TLV320DAC3100 breakout.
#define USE_DAC 1
// D0/D1 are unused. SW2 master and SW3 drone: tap down, double-tap up.
// All gestures are reassignable in Configurator. No switch is mandatory.
// 1 = ELE0 T1, ELE1-7 fingers, ELE8 T2, optional SW1-3 on ELE9-11.
// 0 = original OpenPipe touch wiring. See Wiring.h before upgrading.
#define ELECTRODE_LAYOUT 1
// Programmable buttons fitted. Set before uploading.
// 0 = none, 1 = SW1, 2 = SW1 + SW2, 3 = SW1 + SW2 + SW3.
// Sequential (layout 1) uses ELE9, ELE10, ELE11 in that order.
// Legacy (layout 0) supports 0 or 1 only. See Wiring.h.
// This setting does not disable a separate firmware upload shortcut.
#define BUTTON_COUNT 0
static_assert(BUTTON_COUNT >= 0 && BUTTON_COUNT <= 3, "Choose BUTTON_COUNT 0 to 3");
static_assert(ELECTRODE_LAYOUT || BUTTON_COUNT <= 1, "SW2 and SW3 require sequential wiring and ELECTRODE_LAYOUT 1");
// 1 = independent DAC control bus. 0 = original shared SDA/SCL.
// Split: DAC SDA D9, SCL D3, RESET D10. REMOVE any D10 switch first!
// Original build with D10 switch: set BOTH options to 0.
#define SEPARATE_DAC_I2C 1
#if (ELECTRODE_LAYOUT != 0 && ELECTRODE_LAYOUT != 1) || (SEPARATE_DAC_I2C != 0 && SEPARATE_DAC_I2C != 1)
#error "Select 0 or 1 for both wiring options"
#endif
// 1 = USB Serial Monitor at 115200, report every 2 seconds. Send i at rest
// to restart the DAC and scan its separate bus. 0 = disable diagnostic output.
#define I2C_DIAGNOSTICS 1
// With legacy electrodes and split DAC, move the D10 switch to ELE11.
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

constexpr bool splitDAC = USE_DAC && SEPARATE_DAC_I2C;
constexpr bool directSwitch = !ELECTRODE_LAYOUT && !splitDAC;
constexpr uint8_t FUNCTION_PIN=D10;
FunctionButton switches[3];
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
//#define FINGERING FINGERING_4_HOLE_HIGHLAND                // Finger 4 selects notes, A tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE        // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // T2 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES             // T2 = ON
#define FINGERING FINGERING_GAITA_GALEGA               // Default. T2 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // T2 = ON
//#define FINGERING FINGERING_SACKPIPA                   // T2 = ON, A tonic
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G // T2 = ON, G5 tonic
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC // T2 = ON, G4 tonic
//#define FINGERING FINGERING_SINGLE_HOLE_RECORDER // T1 and 1-7, T2 = bell (either unless assigned)
//#define FINGERING FINGERING_OH_4_C            // T2 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // T2 = ON, D tonic
#endif

uint8_t activeSound = DEFAULT_SOUND_BANK;
uint8_t activeAudioTonic;
bool audioReady = false;
enum class DacStep { Boot, Reset, Settle, Scan, Probe, Idle };
DacStep dacStep = DacStep::Boot;
uint8_t dacAttempts = 0, scanAddress = 0;
char scanResult[64] = "not run";
bool manualScan = false;
constexpr uint8_t MAX_DAC_ATTEMPTS = 5;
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
constexpr uint8_t BREATH_PIN = 28;      // XIAO D2 / GPIO28 / ADC2
constexpr int BREATH_STORAGE_ADDRESS = 8;
constexpr uint8_t MIDI_EXPRESSION_CC = 2;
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

void applyDacLevels() {
  setHeadphoneControls(functions.levelInput(true,0), functions.levelInput(false,0));
}

void functionCC(uint8_t cc,uint8_t value){
  if(TinyUSBDevice.mounted())sendMidi(0xB0,cc,value);
}

void runGesture(uint8_t index, uint8_t event, uint32_t now) {
  using F=OpenPipeConfig::FunctionSettings;
  const auto *bindings=functions.assignments(index);
  const uint8_t action=bindings[event];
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
    case F::MasterDown: case F::MasterUp: case F::DroneDown: case F::DroneUp:
      if(audioReady){
        functions.adjustLevel(action);
        applyDacLevels();
      }
      break;
    case F::Calibrate:
      if(breathActive && !breath.on()){breath.reset();reportedBreathFault=false;}
      break;
    case F::Control:
      if(pulseCC!=255)functionCC(pulseCC,0);
      pulseCC=bindings[event+3];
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

void serviceFunctionButton(){
  if (!BUTTON_COUNT) return;
  const uint32_t now=millis();
  if(pulseCC!=255 && now-pulseStarted>=80){
    functionCC(pulseCC,0);
    pulseCC=255;
  }
  static uint32_t lastScan=0;
  if(now-lastScan<5)return;
  lastScan=now;
  functions.pressMask=0;
  uint8_t down=0;
  if(directSwitch) down=digitalRead(FUNCTION_PIN)==LOW;
  else if(!Mpr121.readSwitches(down))return;
  for(uint8_t i=0;i<functions.count;++i){
    const auto event=switches[i].poll((down & (1u<<i))!=0,now);
    if(switches[i].indicated(now)) functions.pressMask |= 1u<<i;
    if(event!=FunctionButton::Idle)runGesture(i,event,now);
  }
}

void setup() {
  if (BUTTON_COUNT && directSwitch) pinMode(FUNCTION_PIN,INPUT_PULLUP);
  // Hold the powered DAC in reset before starting the shared I²C bus.
  if (USE_DAC) { selectDacBus(SEPARATE_DAC_I2C); holdHeadphonesInReset(); }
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
  Mpr121.config(ELECTRODE_LAYOUT, !ELECTRODE_LAYOUT && splitDAC && BUTTON_COUNT, BUTTON_COUNT);
  OpenPipeConfig::attachBreath(breath);
  OpenPipeConfig::configureBreathStorage(readBreathSetting, writeBreathSetting);
  OpenPipeConfig::begin(FINGERING, USE_DAC ? OpenPipeConfig::XIAO_AUDIO : OpenPipeConfig::XIAO_MIDI);
  functions.potsFitted = false;
  // Set defaults before loading saved per-switch assignments.
  if(USE_DAC){
    using F=OpenPipeConfig::FunctionSettings;
    functions.extra[0][0]=F::MasterDown;
    functions.extra[0][1]=F::MasterUp;
    functions.extra[1][0]=F::DroneDown;
    functions.extra[1][1]=F::DroneUp;
  }
  functions.count = BUTTON_COUNT;
  OpenPipeConfig::attachFunctionButton(functions);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  OpenPipeConfig::setAudioStatus(USE_DAC ? OpenPipeConfig::AUDIO_NOT_DETECTED : OpenPipeConfig::AUDIO_UNSUPPORTED);
  touchStartedAt = millis();
}

void resetDacAttempt() {
  audioReady = false;
  holdHeadphonesInReset();
  touchStartedAt = millis();
  dacStep = DacStep::Reset;
}

void startHeadphonesWhenReady() {
  // Timed waits return immediately. Scan at most one address per loop.
  const uint32_t elapsed = millis() - touchStartedAt;
  switch (dacStep) {
    case DacStep::Idle: return;
    case DacStep::Boot:
      if (elapsed < DAC_START_DELAY_MS) return;
      break;
    case DacStep::Reset:
      if (elapsed < 20) return;
      break;
    case DacStep::Settle:
      if (elapsed < 100) return;
      if (splitDAC && manualScan) {
        scanAddress = 8;
        scanResult[0] = 0;
        dacStep = DacStep::Scan;
      } else dacStep = DacStep::Probe;
      return;
    case DacStep::Scan: {
      if (!digitalRead(D9) || !digitalRead(D3)) {
        strcpy(scanResult, "bus low");
      } else {
        dacWire().beginTransmission(scanAddress);
        if (dacWire().endTransmission() == 0) {
          const size_t used = strlen(scanResult);
          if (used + 6 < sizeof(scanResult))
            snprintf(scanResult + used, sizeof(scanResult)-used, "%s0x%02X", used ? "," : "", unsigned(scanAddress));
        }
        if (++scanAddress <= 0x77) return;
        if (!scanResult[0]) strcpy(scanResult, "none");
      }
      manualScan = false;
      if (dacAttempts == MAX_DAC_ATTEMPTS) {
        holdHeadphonesInReset();
        dacStep = DacStep::Idle;
      } else dacStep = DacStep::Probe;
      return;
    }
    case DacStep::Probe: {
      ++dacAttempts;
      activeAudioTonic = OpenPipeConfig::audioTonic();
      const auto status = beginHeadphones(activeAudioTonic, audioBank(activeSound));
      audioReady = status == OpenPipeConfig::AUDIO_READY;
      if (!audioReady && dacAttempts < MAX_DAC_ATTEMPTS) {
        resetDacAttempt();
        return;
      }
      OpenPipeConfig::setAudioStatus(status);
      dacStep = DacStep::Idle;
      if (audioReady) {
        applyDacLevels();
        OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, activeSound);
        activeAudioTonic = 255; // Restore transpose and drone on the next pass.
      } else if (splitDAC) {
        scanAddress = 8;
        scanResult[0] = 0;
        dacStep = DacStep::Scan;
      } else holdHeadphonesInReset();
      return;
    }
  }
  releaseHeadphoneReset();
  touchStartedAt = millis();
  dacStep = DacStep::Settle;
}

#if I2C_DIAGNOSTICS
// Periodic reports use cached results. Stream in small chunks
// so a slow or closed Serial Monitor cannot hold up the audio loop.
void reportI2C(bool playing) {
  static char line[320];
  static size_t sent = 0, length = 0;
  static uint32_t lastReport = 0;
  if (sent < length) {
    const int space = Serial.availableForWrite();
    if (space > 0) {
      const size_t count = length - sent < size_t(space) ? length - sent : size_t(space);
      sent += Serial.write((const uint8_t*)line + sent, count);
    }
    if (!Serial) sent = length;
    return;
  }
  const int input = Serial.available() ? Serial.read() : -1;
  const bool check = input == 'i' || input == 'I';
  if (!check && millis() - lastReport < 2000) return;
  lastReport = millis();
  if (!Serial) return;
  const bool sda = digitalRead(D4), scl = digitalRead(D5);
  const char *dac = !USE_DAC ? "off" : dacStep == DacStep::Scan ? "scanning" : dacStep != DacStep::Idle ? "starting" :
    dacStartupWireError() ? "startup no ACK" : audioReady ? "started" : "setup failed";
  char result[68] = "";
  if (check) {
    if (playing) snprintf(result, sizeof(result), " | retry at rest");

    else {
      const char *touchAck = "bus low";
      if (sda && scl) {
        Wire.beginTransmission(0x5A);
        touchAck = Wire.endTransmission() == 0 ? "ACK" : "no ACK";
      }
      const char *action = "off";
      if (USE_DAC && dacStep == DacStep::Idle) {
        dacAttempts = 0;
        manualScan = splitDAC;
        strcpy(scanResult, "pending");
        resetDacAttempt();
        action = "restarting";
        dac = "starting";
      } else if (USE_DAC) action = "busy";
      snprintf(result, sizeof(result), " | probe 0x5A %s DAC %s", touchAck, action);
    }
  }
  snprintf(line, sizeof(line),
    "v27.0.0 SDA(D4)=%d SCL(D5)=%d | MPR121 0x5A %s errors=%lu touch=0x%03X | DAC 0x18 %s SDA/SCL=%d/%d Wire=%u tries=%u/5 scan=%s%s\r\n",
    int(sda), int(scl), Mpr121.lastReadOK ? "ready" : "read failed",
    (unsigned long)Mpr121.readErrors, unsigned(lastTouch), dac, int(digitalRead(splitDAC ? D9 : D4)), int(digitalRead(splitDAC ? D3 : D5)), unsigned(dacStartupWireError()), unsigned(dacAttempts), !USE_DAC || !splitDAC ? "off" : scanResult[0] ? scanResult : "running", result);
  length = strlen(line);
  sent = 0;
}
#endif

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

#if I2C_DIAGNOSTICS
  reportI2C(note != NO_NOTE);
#endif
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
