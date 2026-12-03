// ohmi_V26_XIAO_Audio: OHMI USB MIDI and headphone chanter for Seeed Studio XIAO RP2040.
// Revision timestamp: 2026-12-01 17:50:00 AEST (Australia/Brisbane).
// Further developed by David Jacobs with ChatGPT, 28 November 2026.
//
// OpenPipe acknowledgements
// Designed & Developed by OpenPipe (www.openpipe.cc).
// MPR121 driver adapted from OpenPipe Labs (copyright 2017).
// Fingering generator adapted from Xulio Coira (copyright 2017).
// Upstream: https://github.com/openpipelabs/OpenPipeLibrary
// Adapted for ohmi_V26_XIAO, 2026-11-28. The reused code is GPL-3.0-or-later.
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
// MPR121 to XIAO RP2040 (I2C address 0x5A)
// SDA                   -> D4 (GPIO6)   Yellow
// SCL                   -> D5 (GPIO7)   Blue
// 3.3 V power input     -> 3V3          Red
// GND                   -> GND          Black
// IRQ                   -> Leave unconnected.
//
// TLV320DAC3100: VIN=3V3 GND=GND SDA=D4 SCL=D5
// BCK=D6 WSEL=D7 DIN=D8 RST=D9. Use the DAC's 3.5 mm jack.
// Two B10K pots: outer lugs to 3V3 and GND. D1 sets drone or recorder attack.
// USB MIDI can use the same pots at the same time via SEND_MIDI_POTS.
// Master wiper to D0, drone/attack wiper to D1. See XIAO-Audio-Pinout.svg.
//
// Arduino-Pico board package: Seeed XIAO RP2040, USB Stack: Adafruit TinyUSB.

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

#include <Arduino.h>

#if !defined(ARDUINO_SEEED_XIAO_RP2040)
#error "Select Seeed XIAO RP2040 under Tools > Board."
#elif !defined(USE_TINYUSB)
#error "Select Adafruit TinyUSB under Tools > USB Stack."
#else

#include <Adafruit_TinyUSB.h>
// Shared OPENPIPEV26 files, relative to this sketch folder:
// MPR121 driver: ../libraries/OPENPIPEV26/src/Mpr121.cpp and Mpr121.h
// Fingering generator: ../libraries/OPENPIPEV26/fingerings.py
// Generated tables: ../libraries/OPENPIPEV26/src/Fingerings.h
#include <OPENPIPEV26.h>
#include <OpenPipeConfig.h>
#include "Headphones.h"

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;

// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// To edit custom fingerings, use ../libraries/OPENPIPEV26/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_GAITA_GALEGA               // E5 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_OH_4_C            // E5 = ON, C tonic
//#define FINGERING FINGERING_OH_4_D          // E5 = ON, D tonic
#define FINGERING FINGERING_OHMI_HIGHLAND                // Default. E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES // E5 = ON; partial holes open
#endif

enum AudioPreset { SMALLPIPES, TENOR_RECODER, CLASSIC_ECHANTER_HIGHLAND };

// Samples: add // to the active AUDIO_SAMPLES line and remove // from your choice.
// Leave one AUDIO_SAMPLES line active as the startup sound.
constexpr AudioPreset AUDIO_SAMPLES = SMALLPIPES;       // Default. Smallpipes with drones
//constexpr AudioPreset AUDIO_SAMPLES = TENOR_RECODER;   // Tenor Recoder without drones
//constexpr AudioPreset AUDIO_SAMPLES = CLASSIC_ECHANTER_HIGHLAND;  // Original v3.1 waves and drone

// Send both knobs over MIDI while they also control local headphones.
constexpr bool SEND_MIDI_POTS = true;
constexpr uint8_t MIDI_VOLUME_CC = 7;
constexpr uint8_t MIDI_SECOND_POT_CC = 1;  // 1: modulation, 73: attack on supported instruments.

// Descriptor indices match the USB sound IDs. Missing generated banks are omitted.
constexpr AudioBank audioBanks[] = {
#if __has_include("Samples.cpp")
    {chanterSamples, sizeof(chanterSamples) / sizeof(AudioSample), droneSamples, false},
#else
    {},
#endif
#if __has_include("TenorRecoderSamples.cpp")
    {tenorRecoderSamples, sizeof(tenorRecoderSamples) / sizeof(AudioSample), nullptr, false},
#else
    {},
#endif
#if __has_include("ClassicHighlandSamples.cpp")
    {classicHighlandSamples, sizeof(classicHighlandSamples) / sizeof(AudioSample),
     &classicHighlandDrone, true},
#else
    {},
#endif
};
constexpr uint8_t availableSounds = (audioBanks[0].count ? 1 : 0)
    | (audioBanks[1].count ? 2 : 0) | (audioBanks[2].count ? 4 : 0);
static_assert(audioBanks[AUDIO_SAMPLES].count != 0,
              "Generate the selected startup sample bank before compiling.");
uint8_t activeSound = AUDIO_SAMPLES;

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
uint32_t lastPotRead = 0;
uint8_t potValues[2] = {0, 0};
uint8_t sentPotValues[2] = {0xFF, 0xFF};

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
  potValues[0] = master >> 3;
  potValues[1] = expression >> 3;
}

void sendMidiPots() {
  if (!SEND_MIDI_POTS) {
    return;
  }
  constexpr uint8_t controls[] = {MIDI_VOLUME_CC, MIDI_SECOND_POT_CC};
  for (unsigned i = 0; i < 2; ++i) {
    const uint8_t value = potValues[i];
    const uint8_t previous = sentPotValues[i];
    if (value == previous ||
        (value != 0 && value != 127 && abs(int(value) - previous) < 2)) {
      continue;  // Suppress one-step jitter and still send both endpoints.
    }
    if (sendMidi(0xB0, controls[i], value)) {
      sentPotValues[i] = value;
    }
  }
}

void setup() {
  analogReadResolution(10);
  Serial.begin(115200);  // USB serial allows later auto-reboot for Arduino uploads.
  usbMidi.begin();
  delay(500);
  // Arduino-Pico's XIAO variant uses D4 and D5 for the default Wire bus.
  Mpr121.config();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::XIAO_AUDIO);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  OpenPipeConfig::registerSounds(availableSounds, AUDIO_SAMPLES);
  if (!beginHeadphones(fingerings[activeFingering].table[1], audioBanks[activeSound])) {
    Serial.println("Headphone DAC setup failed. USB MIDI remains available.");
  }
}

void loop() {
  OpenPipeConfig::poll();
  const bool fingeringChanged = activeFingering != OpenPipeConfig::current();
  if (fingeringChanged) {
    activeFingering = OpenPipeConfig::current();
    Mpr121.setFingering(activeFingering);
    hasPlayed = false;
  }
  const uint8_t tonic = fingerings[activeFingering].table[1];
  if (activeSound != OpenPipeConfig::currentSound()) {
    activeSound = OpenPipeConfig::currentSound();
    setHeadphoneBank(tonic, audioBanks[activeSound]);
  } else if (fingeringChanged) {
    setHeadphoneDroneTonic(tonic, audioBanks[activeSound]);
  }
  readPots(millis());
  Mpr121.readFingers();
  const bool on = Mpr121.isON();
  const bool useOnSensor = FINGERING_USES_ON_SENSOR[activeFingering];
  const uint8_t note = useOnSensor && !on ? NO_NOTE : Mpr121.note;
  if (note != NO_NOTE) {
    hasPlayed = true;
    lastValidNote = millis();
  }
  const bool droneOn = useOnSensor ? on : hasPlayed && millis() - lastValidNote < 120;
  serviceHeadphones(note, droneOn);

  if (!TinyUSBDevice.mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    sentPotValues[0] = sentPotValues[1] = 0xFF;
    return;
  }

  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) {
      return;
    }
  }

  sendMidiPots();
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
