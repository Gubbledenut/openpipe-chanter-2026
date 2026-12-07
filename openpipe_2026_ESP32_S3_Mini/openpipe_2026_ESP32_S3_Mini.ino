// OpenPipe 2026 ESP32 S3 Mini for Waveshare ESP32-S3-Zero (WS-25081).
// Firmware version: 26.2.5
// Revision timestamp: 2026-12-07T22:24:49+10:00 (Australia/Brisbane)
// Developed by David Jacobs with ChatGPT, 7 December 2026.
// Uses OpenPipe fingering tables and sample loops. See LICENSE and OpenPipeSamples.cpp.
//
// Direct brass contacts, with no MPR121:
// T1=GPIO1, T2=GPIO2, holes 1–7=GPIO4–10 in order.
// Standard: fit all nine. OHMI: fit T2 and holes 4–7.
// T2 is ON for presets marked ON, and a note sensor for OHMI and the French presets.
// Optional TLV320DAC3100 breakout: VIN=3V3, GND=GND, SDA=11, SCL=12,
// BCK=15, WSEL=16, DIN=17, RST=18. Leave MCK open. Use its headphone socket.
// Optional B10K audio pots: outer lugs to 3V3 and GND.
// Master volume wiper to GP13, drone level wiper to GP14.
// The board's USB-C connector carries power and native USB MIDI.

#include <Arduino.h>
#if !defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || ARDUINO_USB_MODE != 0
#error "Select Waveshare ESP32-S3-Zero and USB-OTG (TinyUSB)."
#endif

#include <USB.h>
#include <USBMIDI.h>
#include <USBCDC.h>
#include <tusb.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include <FingeringMatch.h>
#include <Wire.h>
#include "Headphones.h"

// Fingering: comment out the active #define and uncomment your choice.
// Keep one active as the startup default. The USB Configurator can override it.
// Edit custom fingerings in ../libraries/OPENPIPE2026/fingerings.py.
#ifndef FINGERING
//#define FINGERING FINGERING_OHMI_HIGHLAND                        // Five-pad layout; T2 selects notes.
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE              // T2 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES                     // T2 = ON
#define FINGERING FINGERING_GAITA_GALEGA                       // Default. T2 = ON
//#define FINGERING FINGERING_GAITA_ASTURIANA                    // T2 = ON
//#define FINGERING FINGERING_SACKPIPA                           // T2 = ON
//#define FINGERING FINGERING_LOW_G_CHANTER_SEVEN_FINGER_TONIC   // T2 = ON
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G      // T2 = ON
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC    // T2 = ON
//#define FINGERING FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES       // T2 selects notes
//#define FINGERING FINGERING_GRANDE_CORNEMUSE_20_POUCES         // T2 selects notes
//#define FINGERING FINGERING_SOPRANO_RECORDER_SINGLE_HOLES      // T2 = ON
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
// Set false for a DAC build without pots. MIDI-only operation ignores these inputs.
constexpr bool USE_AUDIO_POTS = true;
constexpr uint8_t MASTER_POT_PIN = 13;
constexpr uint8_t DRONE_POT_PIN = 14;
constexpr uint32_t TOUCH_POLL_US = 1000;
constexpr uint8_t TOUCH_RISE_PERCENT = 12;
constexpr uint8_t RELEASE_RISE_PERCENT = 7;
static_assert(FINGERING < TOTAL_FINGERINGS, "Select a fingering from Fingerings.h.");

struct TouchPad {
  uint8_t pin;
  uint32_t baseline = 0;
  bool touched = false;
};

// Playing order: top thumb, lower thumb, then front holes 1 to 7.
TouchPad pads[] = {{1}, {2}, {4}, {5}, {6}, {7}, {8}, {9}, {10}};
constexpr uint8_t STANDARD_BITS[] = {7, 10, 6, 5, 4, 3, 2, 1, 0};
constexpr uint8_t OHMI_BITS[] = {0, 7, 0, 0, 0, 3, 2, 1, 10};

uint8_t soundingNote = NO_NOTE;
bool programSent = false;
uint32_t lastPoll = 0;
bool audioReady = false;
uint8_t activeSound = DEFAULT_SOUND_BANK;
uint8_t activeTonic = 0;
uint8_t audioPreset = OpenPipeConfig::NONE;
uint32_t lastValidNote = 0;
bool hasPlayed = false;

void calibrateTouch() {
  constexpr uint8_t readings = 24;
  for (auto &pad : pads) touchRead(pad.pin);
  for (uint8_t sample = 0; sample < readings; ++sample) {
    for (auto &pad : pads) pad.baseline += touchRead(pad.pin);
    delay(3);
  }
  for (auto &pad : pads) pad.baseline /= readings;
}

uint16_t readTouch(bool ohmi) {
  const uint8_t first = ohmi ? 1 : 0;
  uint16_t mask = 0;
  for (uint8_t i = first; i < sizeof(STANDARD_BITS); ++i) {
    if (ohmi && i >= 2 && i <= 4) continue;
    TouchPad &pad = pads[i];
    const uint32_t value = touchRead(pad.pin);
    const uint8_t rise = pad.touched ? RELEASE_RISE_PERCENT : TOUCH_RISE_PERCENT;
    pad.touched = pad.baseline && value > pad.baseline + pad.baseline * rise / 100;
    if (pad.touched) mask |= uint16_t(1) << (ohmi ? OHMI_BITS[i] : STANDARD_BITS[i]);
  }
  return mask;
}

bool sendMidi(uint8_t status, uint8_t first, uint8_t second) {
  midiEventPacket_t packet{uint8_t(status >> 4), status, first, second};
  return usbMidi.writePacket(&packet);
}

void serviceMidi(uint8_t note) {
  if (!tud_mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    return;
  }
  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) return;
  }
  if (note == soundingNote) return;
  if (soundingNote != NO_NOTE) {
    if (!sendMidi(0x80, soundingNote, 0)) return;
    soundingNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendMidi(0x90, note, 127)) soundingNote = note;
}

void setup() {
  USB.productName(USB_MIDI_NAME);
  usbMidi.begin();
#if !ARDUINO_USB_CDC_ON_BOOT
  usbSerial.begin(115200);
#endif
  USB.begin();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::ESP32S3_AUDIO);
  Wire.begin(11, 12, 100000);
  Wire.setTimeOut(15);
  activeTonic = OpenPipeConfig::audioTonic();
  const auto status = beginHeadphones(activeTonic, audioBank(activeSound));
  OpenPipeConfig::setAudioStatus(status);
  audioReady = status == OpenPipeConfig::AUDIO_READY;
  if (audioReady) {
    OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, DEFAULT_SOUND_BANK);
    if (USE_AUDIO_POTS) {
      analogReadResolution(10);
      analogSetPinAttenuation(MASTER_POT_PIN, ADC_11db);
      analogSetPinAttenuation(DRONE_POT_PIN, ADC_11db);
      setHeadphoneControls(analogRead(MASTER_POT_PIN), analogRead(DRONE_POT_PIN));
    }
  }
  calibrateTouch();
}

void loop() {
  static uint8_t note = NO_NOTE;
  static bool droneOn = false;
  OpenPipeConfig::poll();

  const uint32_t now = micros();
  if (now - lastPoll >= TOUCH_POLL_US) {
    lastPoll = now;
    const uint8_t preset = OpenPipeConfig::current();
    const bool ohmi = preset == FINGERING_OHMI_HIGHLAND;
    const uint16_t touch = readTouch(ohmi);
    OpenPipeConfig::setTouchMask(touch);
    const bool useOn = FINGERING_USES_ON_SENSOR[preset];
    const bool on = touch & (1U << 10);
    note = useOn && !on ? NO_NOTE : openPipeNoteForTouch(fingerings[preset].table, touch);
    if (audioReady) {
      const uint8_t requestedSound = OpenPipeConfig::currentSound();
      const uint8_t requestedTonic = OpenPipeConfig::audioTonic();
      if (preset != audioPreset || activeSound != requestedSound || activeTonic != requestedTonic) {
        if (preset != audioPreset) hasPlayed = false;
        audioPreset = preset;
        activeSound = requestedSound;
        activeTonic = requestedTonic;
        const int8_t transpose = int(activeTonic) - int(fingerings[preset].table[1]);
        setHeadphoneBank(activeTonic, audioBank(activeSound), transpose);
      }
      if (note != NO_NOTE) {
        hasPlayed = true;
        lastValidNote = millis();
      }
      droneOn = useOn ? on : hasPlayed && millis() - lastValidNote < 120;
    }
  }

  serviceMidi(note);
  if (audioReady) {
    static uint32_t lastPotRead = 0;
    const uint32_t nowMs = millis();
    if (USE_AUDIO_POTS && nowMs - lastPotRead >= 10) {
      lastPotRead = nowMs;
      setHeadphoneControls(analogRead(MASTER_POT_PIN), analogRead(DRONE_POT_PIN));
    }
    serviceHeadphones(note, droneOn);
  }
}
