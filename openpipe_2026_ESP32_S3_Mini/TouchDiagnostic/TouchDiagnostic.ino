// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#include <Arduino.h>

#if !defined(ARDUINO_WAVESHARE_ESP32_S3_ZERO)
#error "Select Waveshare ESP32-S3-Zero."
#endif

constexpr uint8_t TOUCH_RISE_PERMILLE = 10;
constexpr uint8_t RELEASE_RISE_PERMILLE = 5;
constexpr uint8_t CALIBRATION_SAMPLES = 32;
constexpr uint32_t REPORT_INTERVAL_MS = 500;

struct TouchPad {
  const char *label;
  uint8_t pin;
  uint8_t maskBit;
  uint32_t baseline = 0;
  uint32_t reading = 0;
  int8_t channel = -1;
  bool touched = false;
};

TouchPad pads[] = {
  {"T1", 1, 7},
  {"T2", 2, 10},
  {"H1", 4, 6},
  {"H2", 5, 5},
  {"H3", 6, 4},
  {"H4", 7, 3},
  {"H5", 8, 2},
  {"H6", 9, 1},
  {"H7", 10, 0},
};
constexpr uint8_t PAD_COUNT = sizeof(pads) / sizeof(pads[0]);

uint32_t lastReport = 0;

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
  Serial.println("Release all brass contacts; calibrating in 2 seconds.");
  delay(2000);

  for (auto &pad : pads) {
    pad.channel = digitalPinToTouchChannel(pad.pin);
    touchRead(pad.pin);
    delay(30);
  }

  uint32_t samples[PAD_COUNT][CALIBRATION_SAMPLES];
  for (uint8_t sample = 0; sample < CALIBRATION_SAMPLES; ++sample) {
    for (uint8_t i = 0; i < PAD_COUNT; ++i) {
      samples[i][sample] = touchRead(pads[i].pin);
    }
    delay(5);
  }

  for (uint8_t i = 0; i < PAD_COUNT; ++i) {
    TouchPad &pad = pads[i];
    pad.baseline = medianTouchReading(samples[i], CALIBRATION_SAMPLES);
    Serial.print(pad.label);
    Serial.print(" GPIO");
    Serial.print(pad.pin);
    Serial.print(" CH");
    Serial.print(pad.channel);
    Serial.print(" baseline=");
    Serial.println(pad.baseline);
  }
  Serial.println("Monitoring every 500 ms. ESP32-S3 touch readings should rise when touched.");
}

void reportPads() {
  uint16_t mask = 0;

  for (auto &pad : pads) {
    pad.reading = touchRead(pad.pin);
    const uint8_t rise = pad.touched ? RELEASE_RISE_PERMILLE : TOUCH_RISE_PERMILLE;
    const uint64_t threshold = (uint64_t(pad.baseline) * rise + 999) / 1000;
    pad.touched = pad.baseline != 0 &&
                  uint64_t(pad.reading) > uint64_t(pad.baseline) + threshold;
    if (pad.touched) {
      mask |= uint16_t(1) << pad.maskBit;
    }
  }

  for (uint8_t i = 0; i < sizeof(pads) / sizeof(pads[0]); ++i) {
    const TouchPad &pad = pads[i];
    const int64_t delta = int64_t(pad.reading) - pad.baseline;
    const int32_t risePermille = pad.baseline
      ? int32_t(delta * 1000 / pad.baseline)
      : 0;

    if (i) Serial.print(" | ");
    Serial.print(pad.label);
    Serial.print("(GPIO");
    Serial.print(pad.pin);
    Serial.print(",CH");
    Serial.print(pad.channel);
    Serial.print(") raw=");
    Serial.print(pad.reading);
    Serial.print(" base=");
    Serial.print(pad.baseline);
    Serial.print(" delta=");
    Serial.print(delta);
    Serial.print(" rise=");
    Serial.print(risePermille);
    Serial.print("permille ");
    Serial.print(pad.touched ? "TOUCH" : "open");
  }

  Serial.print(" | mask=0x");
  Serial.println(mask, HEX);
}

void setup() {
  Serial.begin(115200);
  const uint32_t waitStart = millis();
  while (!Serial && millis() - waitStart < 5000) {
    delay(10);
  }
  calibratePads();
}

void loop() {
  const uint32_t now = millis();
  if (now - lastReport >= REPORT_INTERVAL_MS) {
    lastReport = now;
    reportPads();
  }
}
