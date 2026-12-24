// openpipe_2026_Teensy: Teensy 4.0 or 4.1 USB MIDI and standalone headphone audio.
// Firmware version: 26.3.16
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
//
// One-hand OHMI chanter: touch pads to MPR121
// Presets: OHMI Highland and legacy OH 4 C and OH 4 D.
// Touch pad              MPR121       Wire colour
// Thumb (rear)          -> E9         Blue
// Finger 1 (top front)  -> E4         Yellow
// Finger 2              -> E2         Orange
// Finger 3              -> E1         Red
// Finger 4 (bottom)     -> E5         Green
// E5 selects notes in OHMI Highland.
// OHMI Highland (7-hole): T1 and holes 1-4 use E9, E10, E6, E7, E4.
// E5 is the ON switch for the legacy OH 4 C and OH 4 D presets.
//
// Legacy standard chanter: touch pads to MPR121
// Presets: Gaita Galega, Gaita Asturiana, and Great Highland Bagpipe.
// Touch pad              MPR121       Wire colour
// Left thumb (rear)     -> E9         Grey
// Left finger 1         -> E10        White
// Left finger 2         -> E6         Violet
// Left finger 3         -> E7         Blue
// Right finger 1        -> E4         Yellow
// Right thumb (ON)      -> E5         Green
// Right finger 2        -> E2         Orange
// Right finger 3        -> E1         Red
// Right finger 4        -> E0         Brown
//
// MPR121 to Teensy, all presets (I2C address 0x5A)
// MPR121 pin             Teensy pin   Wire colour
// SDA                   -> 18 (A4)    Yellow
// SCL                   -> 19 (A5)    Blue
// 3.3 V power input     -> 3.3V       Red
// GND                   -> GND        Black
// IRQ                   -> Leave unconnected (the sketch polls over I2C).
// A2 (pin 16) is reserved for the optional breath sensor; A3 remains free.
//
// USB MIDI: Teensy LC, 3.5, 3.6, 4.0 and 4.1.
// Optional local audio: Teensy 4.0/4.1 with PJRC Audio Adapter Rev D or D2.
// Select the exact board and USB Type MIDI in Arduino IDE.
// Dependencies: Teensy board package with USB Type set to MIDI.
// Wire and USB MIDI come with the board package.
/*
OHMI Highland (A tonic)

Pattern order: rear thumb, index, middle, ring, little finger
0 = open    1 = touched

Note          Pattern   MPR121 sensors touched
G4 (low G)    11111     E9 E4 E2 E1 E5
A4 (low A)    11110     E9 E4 E2 E1
A4 (low A)    01110     E4 E2 E1
B4            11100     E9 E4 E2
C5            11001     E9 E4 E5
D5            10001     E9 E5
D5            10100     E9 E2
D5            11010     E9 E4 E1
E5            01100     E4 E2
E5            00001     E5
E5            11011     E9 E4 E1 E5
F5            11000     E9 E4
F5            01000     E4
G5 (high G)   10000     E9
G5 (high G)   00100     E2
G5 (high G)   01001     E4 E5
G5 (high G)   01111     E4 E2 E1 E5
A5 (high A)   00010     E1

Advanced fingerings from Digital chanter finger mapping.pdf, in table order

Note          Pattern   MPR121 sensors touched
E5            00001     E5
G5 (high G)   00100     E2
F5            01000     E4
G5 (high G)   01001     E4 E5
A4 (low A)    01110     E4 E2 E1
G5 (high G)   01111     E4 E2 E1 E5
D5            10100     E9 E2
D5            11010     E9 E4 E1
E5            11011     E9 E4 E1 E5

All other patterns are silent.
*/

// Headphone output: Teensy Audio Adapter Rev D or D2, using its 3.5 mm jack.
// For wired mounting: 7 -> DIN, 20 -> LRCLK, 21 -> BCLK, 23 -> MCLK,
// 18 -> SDA, 19 -> SCL, plus 3.3 V and GND. SDA/SCL are shared with the MPR121.
// Keep the headphone jack sleeve isolated from Teensy GND.
//
// Optional local-audio pots: two B10K (10 kOhm linear) potentiometers.
// Pot                 Outer terminal 1    Center wiper       Outer terminal 3
// Master volume       Teensy 3.3 V        A0 (pin 14)        Teensy GND
// Drone level      Teensy 3.3 V        A1 (pin 15)        Teensy GND
// Use Teensy GND for both pots. Swap the two outer wires if a knob turns backwards.
// Master sets headphone level. A1 sets drone level.
// With the audio board and no pots, tie A0 to 3.3 V and A1 to GND.

#include <Arduino.h>
#include <EEPROM.h>
#if defined(ARDUINO_TEENSY40) || defined(ARDUINO_TEENSY41)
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
#define FINGERING FINGERING_OHMI_HIGHLAND                // E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE        // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES             // E5 = ON
//#define FINGERING FINGERING_GAITA_GALEGA               // Default. E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_SACKPIPA                   // E5 = ON, A tonic
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G // E5 = ON, G5 tonic
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC // E5 = ON, G4 tonic
//#define FINGERING FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES // E5 = T2, G tonic
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES // E5 = ON; partial holes open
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
BreathControl breath;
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
  OpenPipeConfig::configureBreathStorage(readBreathSetting, writeBreathSetting);
#if defined(ARDUINO_TEENSY41)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_41_AUDIO);
#elif defined(ARDUINO_TEENSY40)
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::TEENSY_AUDIO);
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
