// OpenPipe USB/BLE MIDI and headphone chanter for Raspberry Pi Pico 2 W.
// Firmware version: 26.3.12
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
// MPR121 to Pico 2 W (I2C address 0x5A)
// SDA                   -> GP4 (physical pin 6)
// SCL                   -> GP5 (physical pin 7)
// 3.3 V power input     -> 3V3          Red
// GND                   -> GND          Black
// IRQ                   -> Leave unconnected.
//
// TLV320DAC3100 breakout: VIN=Pico VBUS for USB-powered operation, GND=common GND.
// GP4 (SDA) goes to both DAC SDA and MPR121 SDA.
// GP5 (SCL) goes to both DAC SCL and MPR121 SCL.
// Power the MPR121 and pot outer lugs from 3V3. All signals use 3.3 V logic.
// BCK=GP6, WSEL=GP7, DIN=GP8, RST=GP9. Use the DAC's 3.5 mm jack.
// Optional local-audio pots (two B10K): outer lugs to 3V3 and GND.
// With the audio board and no pots, tie GP26 to 3V3 and GP27 to GND.
// Master wiper to GP26, drone level wiper to GP27.
//
// Arduino-Pico board: Raspberry Pi Pico 2W; USB Stack: Adafruit TinyUSB;
// IP/Bluetooth Stack: IPv4 + Bluetooth.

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

#if !defined(ARDUINO_RASPBERRY_PI_PICO_2W)
#error "Select Raspberry Pi Pico 2 W under Tools > Board."
#elif !defined(USE_TINYUSB)
#error "Select Adafruit TinyUSB under Tools > USB Stack."
#else

#include <Adafruit_TinyUSB.h>
#include <Wire.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>
#include "Headphones.h"
#include "BleMidi.h"

constexpr uint8_t MIDI_CHANNEL = 1;
constexpr uint8_t MIDI_PROGRAM = 66;  // Tenor sax, zero-based MIDI program
constexpr uint8_t NO_NOTE = 0xFF;

// Fingering: add // to the active #define and remove // from your choice.
// Leave one active as the firmware default. The USB Configurator can override it.
// For custom fingerings, use the OPENPIPE2026 fingering generator.
#ifndef FINGERING
//#define FINGERING FINGERING_OHMI_HIGHLAND                // E5 = note (finger 4), A tonic
//#define FINGERING FINGERING_OHMI_HIGHLAND_7_HOLE        // T1 and holes 1-4
//#define FINGERING FINGERING_GREAT_HIGHLAND_BAGPIPE     // E5 = ON
//#define FINGERING FINGERING_UILLEANN_PIPES             // E5 = ON
#define FINGERING FINGERING_GAITA_GALEGA               // Default. T2 selects notes.
//#define FINGERING FINGERING_GAITA_ASTURIANA            // E5 = ON
//#define FINGERING FINGERING_SACKPIPA                   // E5 = ON, A tonic
//#define FINGERING FINGERING_NORTHUMBRIAN_SMALLPIPES_HIGH_G // E5 = ON, G5 tonic
//#define FINGERING FINGERING_MUSETTE_DE_COUR_SIX_FINGER_TONIC // E5 = ON, G4 tonic
//#define FINGERING FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES // E5 = T2, G tonic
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
uint8_t bleSoundingNote = NO_NOTE;
bool bleProgramSent = false;
bool bleNotesCleared = false;
uint32_t bleGeneration = 0;
uint8_t bleResponse[OpenPipeConfig::MAX_FRAME];
size_t bleResponseLength = 0;
uint32_t lastValidNote = 0;
bool hasPlayed = false;
constexpr uint8_t MASTER_POT = 26;
constexpr uint8_t EXPRESSION_POT = 27;
uint32_t lastPotRead = 0;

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

void serviceBle(uint8_t note) {
  reportBleMidiErrors();
  const uint32_t generation = bleMidiGeneration();
  if (generation != bleGeneration) {
    bleGeneration = generation;
    bleSoundingNote = NO_NOTE;
    bleProgramSent = false;
    bleNotesCleared = false;
    bleResponseLength = 0;
  }
  if (!bleMidiSubscribed()) {
    bleSoundingNote = NO_NOTE;
    bleProgramSent = false;
    bleNotesCleared = false;
    bleResponseLength = 0;
    return;
  }
  if (bleResponseLength && sendBleMidiSysEx(bleResponse, bleResponseLength)) {
    bleResponseLength = 0;
  }
  if (!bleResponseLength) {
    uint8_t request[OpenPipeConfig::MAX_FRAME];
    size_t requestLength = 0;
    if (readBleMidiSysEx(request, sizeof(request), requestLength)) {
      OpenPipeConfig::processBleSysEx(request, requestLength, bleResponse,
                                     sizeof(bleResponse), bleResponseLength);
    }
  }
  if (!bleProgramSent) {
    if (!sendBleMidi(0xC0, MIDI_PROGRAM, 0)) return;
    bleProgramSent = true;
  }
  if (!bleNotesCleared) {
    if (!sendBleMidi(0xB0, 123, 0)) return;
    bleNotesCleared = true;
  }
  if (note == bleSoundingNote) return;
  if (bleSoundingNote != NO_NOTE) {
    if (!sendBleMidi(0x80, bleSoundingNote, 0)) return;
    bleSoundingNote = NO_NOTE;
  }
  if (note != NO_NOTE && sendBleMidi(0x90, note, 127)) bleSoundingNote = note;
}

void setup() {
  // Hold the powered DAC in reset before starting the shared I²C bus.
  holdHeadphonesInReset();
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
  // Pico 2 W uses GP4 and GP5 for the default Wire bus.
  Mpr121.config();
  OpenPipeConfig::begin(FINGERING, OpenPipeConfig::PICO2W_AUDIO);
  activeFingering = OpenPipeConfig::current();
  Mpr121.setFingering(activeFingering);
  OpenPipeConfig::setAudioStatus(OpenPipeConfig::AUDIO_NOT_DETECTED);
  touchStartedAt = millis();
  startBleMidi();
}

void startHeadphonesWhenReady() {
  if (!audioStartupPending || millis() - touchStartedAt < DAC_START_DELAY_MS) return;
  audioStartupPending = false;
  activeAudioTonic = OpenPipeConfig::audioTonic();
  const auto audioStatus = beginHeadphones(activeAudioTonic, audioBank(activeSound));
  audioReady = audioStatus == OpenPipeConfig::AUDIO_READY;
  OpenPipeConfig::setAudioStatus(audioStatus);
  if (audioReady) {
    OpenPipeConfig::registerSounds(AUDIO_BANK_MASK, DEFAULT_SOUND_BANK);
  } else {
    holdHeadphonesInReset();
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
      setHeadphoneBank(activeAudioTonic, audioBank(activeSound), transpose, activeDrone);
    }
    readPots(millis());
  }
  OpenPipeConfig::setTouchMask(Mpr121.readFingers());
  const bool on = Mpr121.isON();
  const bool useOnSensor = FINGERING_USES_ON_SENSOR[activeFingering];
  const uint8_t note = useOnSensor && !on ? NO_NOTE : Mpr121.note;
  serviceBle(note);
  startHeadphonesWhenReady();
  if (audioReady) {
    if (note != NO_NOTE) {
      hasPlayed = true;
      lastValidNote = millis();
    }
    const bool droneOn = useOnSensor ? on : hasPlayed && millis() - lastValidNote < 120;
    serviceHeadphones(note, droneOn);
  }

  if (!TinyUSBDevice.mounted()) {
    programSent = false;
    soundingNote = NO_NOTE;
    return;
  }

  if (!programSent) {
    programSent = sendMidi(0xC0, MIDI_PROGRAM, 0);
    if (!programSent) {
      return;
    }
  }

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
