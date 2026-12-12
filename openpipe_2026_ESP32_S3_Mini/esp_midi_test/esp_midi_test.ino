// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <Arduino.h>
#include <USB.h>
#include <USBMIDI.h>
#include <tusb.h>
#include <OPENPIPE2026.h>
#include <OpenPipeConfig.h>

#ifndef ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
#define ESP_MIDI_TEST_SERIAL_DIAGNOSTICS 0
#endif

#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
#include <USBCDC.h>
#endif

#if !defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO) || ARDUINO_USB_MODE != 0
#error "Select Waveshare ESP32-S3-Zero and USB-OTG (TinyUSB)."
#endif

constexpr char USB_MIDI_NAME[] = "OpenPipe2026";
constexpr uint8_t TOUCH_RISE_PERMILLE = 10;
constexpr uint8_t RELEASE_RISE_PERMILLE = 5;
constexpr uint8_t CALIBRATION_SAMPLES = 32;
constexpr uint32_t SAMPLE_INTERVAL_MS = 1;
constexpr uint32_t REPORT_INTERVAL_MS = 5000;
constexpr uint8_t MIDI_CHANNEL = 0;
constexpr uint8_t MIDI_VELOCITY = 100;
constexpr uint8_t NO_NOTE = 0xFF;

struct TouchPad {
  const char *label;
  uint8_t pin;
  uint8_t maskBit;
  uint32_t baseline = 0;
  uint32_t reading = 0;
  int8_t channel = -1;
  bool touched = false;
  bool stateReported = false;
  bool reportedTouched = false;
};

TouchPad pads[] = {
  {"H1", 4, 6},
  {"H2", 5, 5},
  {"H3", 6, 4},
  {"H4", 7, 3},
  {"H5", 8, 2},
  {"H6", 9, 1},
  {"H7", 10, 0},
};
constexpr uint8_t PAD_COUNT = sizeof(pads) / sizeof(pads[0]);

USBMIDI usbMidi(USB_MIDI_NAME);
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
USBCDC usbSerial;
#endif
uint32_t lastSample = 0;
uint32_t lastReport = 0;
uint8_t touchMask = 0;
uint8_t soundingNote = NO_NOTE;
bool scaleStarted = false;
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
const char *midiTxStatus = "not sampled";
#endif

void pollConfiguratorFor(uint32_t durationMs);

uint8_t noteForFrontMask(uint8_t frontMask) {
  static constexpr uint8_t notes[] = {60, 62, 64, 65, 67, 69, 71, 72};

  if (frontMask == 0x7F) scaleStarted = true;
  if (!scaleStarted) return NO_NOTE;

  uint8_t covered = 0;
  for (uint8_t bit = 0; bit < 7; ++bit) {
    if (frontMask & (1U << bit)) ++covered;
  }
  return notes[7 - covered];
}

uint32_t medianTouchReading(uint32_t *samples, uint8_t count) {
  for (uint8_t i = 1; i < count; ++i) {
    const uint32_t value = samples[i];
    uint8_t j = i;
    while (j > 0 && samples[j - 1] > value) {
      samples[j] = samples[j - 1];
      --j;
    }
    samples[j] = value;
  }

  if (count % 2) return samples[count / 2];
  return uint32_t((uint64_t(samples[count / 2 - 1]) + samples[count / 2]) / 2);
}

void calibratePads() {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
  usbSerial.println("Release H1-H7. Calibration starts in 2 seconds.");
#endif
  pollConfiguratorFor(2000);

  for (auto &pad : pads) {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
    pad.channel = digitalPinToTouchChannel(pad.pin);
#endif
    touchRead(pad.pin);
    pollConfiguratorFor(30);
  }

  uint32_t samples[PAD_COUNT][CALIBRATION_SAMPLES];
  for (uint8_t sample = 0; sample < CALIBRATION_SAMPLES; ++sample) {
    for (uint8_t i = 0; i < PAD_COUNT; ++i) {
      samples[i][sample] = touchRead(pads[i].pin);
    }
    pollConfiguratorFor(5);
  }

  for (uint8_t i = 0; i < PAD_COUNT; ++i) {
    TouchPad &pad = pads[i];
    pad.baseline = medianTouchReading(samples[i], CALIBRATION_SAMPLES);
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
    usbSerial.print(pad.label);
    usbSerial.print(" GPIO");
    usbSerial.print(pad.pin);
    usbSerial.print(" CH");
    usbSerial.print(pad.channel);
    usbSerial.print(" baseline=");
    usbSerial.println(pad.baseline);
#endif
  }
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
  usbSerial.println("T1 and T2 are ignored. Cover H1-H7 to start at C4.");
  usbSerial.println("Each additional lifted hole advances one C-major step, regardless of which hole is lifted.");
#endif
}

void pollConfiguratorFor(uint32_t durationMs) {
  const uint32_t started = millis();
  while (millis() - started < durationMs) {
    OpenPipeConfig::poll();
    delay(1);
  }
}

uint16_t readTouchMask() {
  uint16_t mask = 0;
  for (auto &pad : pads) {
    pad.reading = touchRead(pad.pin);
    const uint8_t rise = pad.touched ? RELEASE_RISE_PERMILLE : TOUCH_RISE_PERMILLE;
    const uint64_t threshold = (uint64_t(pad.baseline) * rise + 999) / 1000;
    pad.touched = pad.baseline != 0 &&
                  uint64_t(pad.reading) > uint64_t(pad.baseline) + threshold;
    if (pad.touched) mask |= uint16_t(1) << pad.maskBit;
  }
  return mask;
}

void sendNote(uint8_t note) {
  if (!tud_midi_mounted()) {
    soundingNote = NO_NOTE;
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
    midiTxStatus = "USB MIDI interface not mounted";
#endif
    return;
  }
  if (note == soundingNote) {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
    midiTxStatus = note == NO_NOTE ? "silent" : "note held";
#endif
    return;
  }

  if (soundingNote != NO_NOTE) {
    midiEventPacket_t off{0x08, uint8_t(0x80 | MIDI_CHANNEL), soundingNote, 0};
    if (!usbMidi.writePacket(&off)) {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
      midiTxStatus = "MIDI note-off queue failed";
#endif
      return;
    }
    soundingNote = NO_NOTE;
  }

  if (note != NO_NOTE) {
    midiEventPacket_t on{0x09, uint8_t(0x90 | MIDI_CHANNEL), note, MIDI_VELOCITY};
    if (usbMidi.writePacket(&on)) {
      soundingNote = note;
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
      midiTxStatus = "MIDI note-on queued";
#endif
    } else {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
      midiTxStatus = "MIDI note-on queue failed";
#endif
    }
  } else {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
    midiTxStatus = "MIDI note-off queued";
#endif
  }
}

#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
void reportState(uint8_t note) {
  bool changed = false;
  const uint32_t now = millis();
  const bool snapshotDue = now - lastReport >= REPORT_INTERVAL_MS;

  for (uint8_t i = 0; i < sizeof(pads) / sizeof(pads[0]); ++i) {
    TouchPad &pad = pads[i];
    const bool stateChanged = !pad.stateReported || pad.touched != pad.reportedTouched;
    if (!snapshotDue && !stateChanged) continue;

    const int64_t delta = int64_t(pad.reading) - pad.baseline;
    const int32_t risePermille = pad.baseline
      ? int32_t(delta * 1000 / pad.baseline)
      : 0;

    usbSerial.print(pad.label);
    usbSerial.print("(GPIO");
    usbSerial.print(pad.pin);
    usbSerial.print(",CH");
    usbSerial.print(pad.channel);
    usbSerial.print(") raw=");
    usbSerial.print(pad.reading);
    usbSerial.print(" base=");
    usbSerial.print(pad.baseline);
    usbSerial.print(" rise=");
    usbSerial.print(risePermille);
    usbSerial.print("permille ");
    usbSerial.print(pad.touched ? "TOUCH" : "open");
    usbSerial.println();
    changed = changed || stateChanged;
    pad.stateReported = true;
    pad.reportedTouched = pad.touched;
  }

  if (!changed && !snapshotDue) return;
  lastReport = now;
  usbSerial.print("mask=0x");
  usbSerial.print(touchMask, HEX);
  usbSerial.print(" | ");
  if (note == NO_NOTE && !scaleStarted) {
    usbSerial.println("idle; cover all seven holes to start at C4");
  } else {
    usbSerial.print("MIDI note ");
    usbSerial.println(note);
  }
  usbSerial.print("USB status: ");
  usbSerial.println(midiTxStatus);
}
#endif

void setup() {
#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
  usbSerial.begin(115200);
#endif
  USB.productName(USB_MIDI_NAME);
  usbMidi.begin();
  USB.begin();
  OpenPipeConfig::begin(FINGERING_GAITA_GALEGA, OpenPipeConfig::ESP32S3_MIDI);
  calibratePads();
}

void loop() {
  OpenPipeConfig::poll();

  const uint32_t now = millis();
  if (now - lastSample < SAMPLE_INTERVAL_MS) return;
  lastSample = now;

  touchMask = readTouchMask();
  OpenPipeConfig::setTouchMask(touchMask);
  const uint8_t note = noteForFrontMask(touchMask);
  sendNote(note);

#if ESP_MIDI_TEST_SERIAL_DIAGNOSTICS
  reportState(note);
#endif
}
