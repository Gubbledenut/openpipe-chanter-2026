// openpipe_2026_Teensy: Teensy 4.0 or 4.1 USB MIDI and standalone headphone audio.
// Firmware version: 26.3.26

// Hardware options. Change the numbers here before compiling.
// 1 = MPX5010GP, 2 = XGZP6847A (5 V, 0-5 kPa, 0.5-4.5 V).
// Open Wiring.h in the Arduino tab list for connections. No settings there.
// Select Breath in Configurator at rest. Use Touch if no sensor is fitted.
#define PRESSURE_SENSOR 2
// 0 = MIDI only, 1 = detect SGTL5000 shield on 4.0/4.1 only (LC/3.x always MIDI only).
#define USE_DAC 0
#if PRESSURE_SENSOR != 1 && PRESSURE_SENSOR != 2
#error "Select PRESSURE_SENSOR 1 or 2"
#endif
#if USE_DAC != 0 && USE_DAC != 1
#error "Select USE_DAC 0 or 1"
#endif
// Revision timestamp: 2026-12-07T22:24:49+10:00 (Australia/Brisbane)
// Audio adaptation: David Jacobs with ChatGPT, 1 December 2026.
// Further developed by David Jacobs with ChatGPT, 28 November 2026.
//
// OpenPipe acknowledgements
// Xulio Coira, original OpenPipe project.
// MPR121 driver adapted from OpenPipe Labs (copyright 2017).
// Fingering generator adapted from Xulio Coira (copyright 2017).
// Upstream: https://github.com/openpipelabs/OpenPipeLibrary
// Adapted for ohmi_2026_Teensy, 2026-11-28. The reused code is GPL-3.0-or-later.
// See the original notices in Mpr121.h and fingerings.py and the LICENSE file.
// USB MIDI: Teensy LC, 3.5, 3.6, 4.0 and 4.1.
// Optional local audio: Teensy 4.0/4.1 with PJRC Audio Adapter Rev D or D2.
// Select the exact board and USB Type MIDI in Arduino IDE.
// Dependencies: Teensy board package with USB Type set to MIDI.
// Wire and USB MIDI come with the board package.

#include <Arduino.h>
#include <EEPROM.h>
#if USE_DAC && (defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41))
#define OPENPIPE_TEENSY_AUDIO 1
#include "ChanterAudio.h"
#endif
// Shared OPENPIPE2026 files, relative to this sketch folder:
// MPR121 driver: ../libraries/OPENPIPE2026/src/Mpr121.cpp and Mpr121.h
// Fingering generator: ../libraries/OPENPIPE2026/fingerings.py
// Generated tables: ../libraries/OPENPIPE2026/src/Fingerings.h
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include <BreathControl.h>
#include <PlayingGate.h>

#if !defined(MIDI_INTERFACE) && !defined(USB_MIDI) && !defined(USB_MIDI4) && \
    !defined(USB_MIDI16) && !defined(USB_MIDI_SERIAL) && !defined(USB_MIDI4_SERIAL) && \
    !defined(USB_MIDI16_SERIAL) && !defined(USB_MIDI_AUDIO_SERIAL) && \
    !defined(USB_MIDI16_AUDIO_SERIAL) && !defined(USB_EVERYTHING)
#error "Enable MIDI under Tools > USB Type."
#else

// The current wiring uses the Teensy's dedicated 3.3V and GND pins.
constexpr bool USE_LEGACY_GPIO_POWER = false;

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;
constexpr uint8_t BREATH_PIN = A2;
constexpr int BREATH_STORAGE_ADDRESS = 8;
constexpr uint8_t MIDI_EXPRESSION_CC = 2;

// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// To edit custom fingerings, use ../libraries/OPENPIPE2026/fingerings.py.
#ifndef FINGERING
#define FINGERING FINGERING_4_HOLE_HIGHLAND                // E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE        // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES             // E5 = ON
//#define FINGERING FINGERING_GAITA_GALEGA               // Default. E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_SACKPIPA                   // E5 = ON, A tonic
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G // E5 = ON, G5 tonic
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC // E5 = ON, G4 tonic
//#define FINGERING FINGERING_SINGLE_HOLE_RECORDER // T1 and 1-7, T2 = bell (either unless assigned)
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
#endif

#if defined(OPENPIPE_TEENSY_AUDIO)
uint8_t activeSound = DEFAULT_SOUND_BANK;
uint8_t activeAudioTonic;
bool audioReady = false;
#endif

static_assert(FINGERING >= 0 && FINGERING < TOTAL_FINGERINGS,
              "Select a fingering listed in Fingerings.h.");
uint8_t activeFingering = FINGERING;

uint8_t soundingNote = NO_NOTE;
bool programSent = false;
BreathControl breath{PRESSURE_SENSOR};
bool breathActive = false;
uint32_t lastBreathRead = 0;
uint8_t lastExpression = 255;
#if defined(OPENPIPE_TEENSY_AUDIO)
uint32_t lastValidNote = 0;
bool hasPlayed = false;
constexpr uint8_t MASTER_POT = A0;
constexpr uint8_t EXPRESSION_POT = A1;
uint32_t lastPotRead = 0;

void readPots(uint32_t now) {
  if (now - lastPotRead < 10) {
    return;
  }
  lastPotRead = now;
  const uint16_t master = analogRead(MASTER_POT);
  const uint16_t expression = analogRead(EXPRESSION_POT);
  setChanterControls(master, expression);
}

#endif

bool readBreathSetting(uint8_t &mode) {
  mode = EEPROM.read(BREATH_STORAGE_ADDRESS);
  if (mode == 0xff) mode = OpenPipeConfig::NONE;
  return true;
}

bool writeBreathSetting(uint8_t mode) {
  EEPROM.update(BREATH_STORAGE_ADDRESS, mode);
  return EEPROM.read(BREATH_STORAGE_ADDRESS) == mode;
}

void serviceBreathExpression(bool active) {
  if (!usb_configuration) {
    lastExpression = 255;
    return;
  }
  const uint8_t expression = active ? breath.expression() : 0;
  if ((active || lastExpression != 255) && expression != lastExpression) {
    usbMIDI.sendControlChange(MIDI_EXPRESSION_CC, expression, MIDI_CHANNEL);
    usbMIDI.send_now();
    lastExpression = expression;
  }
  if (!active && lastExpression == 0) lastExpression = 255;
}

void setup() {
  analogReadResolution(10);
  if (USE_LEGACY_GPIO_POWER) {
    Mpr121.power(A2, A3);
  } else {
    delay(500);  // Give the MPR121 time to power up before configuration.
  }
  Mpr121.config();
  OpenPipeConfig::attachBreath(breath);
  OpenPipeConfig::configureBreathStorage(readBreathSetting, writeBreathSetting);
#if defined(ARDUINO_TEENSY41)
  OpenPipeConfig::begin(FINGERING, USE_DAC ? OpenPipeConfig::TEENSY_41_AUDIO : OpenPipeConfig::TEENSY_41_MIDI);
#elif defined(ARDUINO_TEENSY40)
  OpenPipeConfig::begin(FINGERING, USE_DAC ? OpenPipeConfig::TEENSY_AUDIO : OpenPipeConfig::TEENSY_MIDI);
#elif defined(ARDUINO_TEENSY35)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_35_MIDI);
#elif defined(ARDUINO_TEENSY36)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_36_MIDI);
#elif defined(ARDUINO_TEENSYLC)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_LC_MIDI);
#else
#error "Select Teensy LC, 3.5, 3.6, 4.0 or 4.1."
#endif
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
#if defined(OPENPIPE_TEENSY_AUDIO)
  activeAudioTonic = OpenPipeConfig::audioTonic();
  const auto audioStatus = beginChanterAudio(activeAudioTonic, audioBank(activeSound));
  audioReady = audioStatus == OpenPipeConfig::AUDIO_READY;
  OpenPipeConfig::setAudioStatus(audioStatus);
  if (audioReady) OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, DEFAULT_SOUND_BANK);
#endif
}

void loop() {
  OpenPipeConfig::poll();
  const bool fingeringChanged = activeFingering != OpenPipeConfig::current();
  if (fingeringChanged) {
    activeFingering = OpenPipeConfig::current();
    Mpr121.setFingering(activeFingering);
#if defined(OPENPIPE_TEENSY_AUDIO)
    hasPlayed = false;
#endif
  }
  const bool requestedBreath = OpenPipeConfig::breathMode();
  if (requestedBreath != breathActive) {
    breathActive = requestedBreath;
    breath.reset();
  }
  if (breathActive && millis() - lastBreathRead >= 5) {
    lastBreathRead = millis();
    breath.update(uint32_t(analogRead(BREATH_PIN)) * 3300 / 1023);
  }
#if defined(OPENPIPE_TEENSY_AUDIO)
  if (audioReady) {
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
      setChanterBank(activeAudioTonic, audioBank(activeSound), transpose, activeDrone);
    }
    readPots(millis());
  }
#endif
  OpenPipeConfig::setTouchMask(Mpr121.readFingers());
  const bool on = Mpr121.isON();
  const bool useOnSensor = FINGERING_USES_ON_SENSOR[activeFingering];
  const bool playing = playingGate(breathActive, breath.on(), useOnSensor, on);
  const uint8_t note = OpenPipeConfig::filterNote(Mpr121.note, playing, micros());
#if defined(OPENPIPE_TEENSY_AUDIO)
  if (audioReady) {
    const uint32_t now = millis();
    if (note != NO_NOTE) {
      hasPlayed = true;
      lastValidNote = now;
    }
    const bool droneOn = breathActive || useOnSensor ? playing :
      hasPlayed && now - lastValidNote < 120;
    serviceChanterAudio(note, droneOn);
  }
#endif

  serviceBreathExpression(breathActive);
  if (!usb_configuration) {
    programSent = false;
    soundingNote = NO_NOTE;
    return;
  }
  if (!programSent) {
    usbMIDI.sendProgramChange(MIDI_PROGRAM, MIDI_CHANNEL);
    usbMIDI.send_now();
    programSent = true;
  }
  if (note == soundingNote) {
    return;
  }

  if (soundingNote != NO_NOTE) {
    usbMIDI.sendNoteOff(soundingNote, 0, MIDI_CHANNEL);
  }
  if (note != NO_NOTE) {
    usbMIDI.sendNoteOn(note, 127, MIDI_CHANNEL);
  }
  // Send the old Note Off and new Note On together when both are queued.
  usbMIDI.send_now();
  soundingNote = note;
}

#endif
