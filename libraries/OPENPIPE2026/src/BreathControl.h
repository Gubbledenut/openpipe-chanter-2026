#pragma once
#include <stdint.h>

class BreathControl {
 public:
  explicit BreathControl(uint8_t profile = 1) : xgz_(profile == 2) {}

  void reset() {
    count_ = 0;
    sum_ = 0;
    baseline_ = 0;
    filtered_ = 0;
    on_ = false;
    valid_ = false;
  }

  void update(uint16_t millivolts) {
    if (count_ < 32) {
      sum_ += millivolts;
      if (++count_ == 32) {
        baseline_ = sum_ / 32;
        // 10k series and 15k to ground give nominal rest levels of 300 or 120 mV.
        valid_ = xgz_ ? (baseline_ >= 180 && baseline_ <= 420)
                      : (baseline_ >= 30 && baseline_ <= 250);
        filtered_ = baseline_;
      }
      return;
    }
    if (!valid_) return;
    filtered_ = (3 * filtered_ + millivolts) / 4;
    const uint16_t delta = filtered_ > baseline_ ? filtered_ - baseline_ : 0;
    // Normalize 480 mV/kPa to the existing MPX scale of 270 mV/kPa.
    const uint16_t pressure = xgz_ ? (uint32_t(delta) * 9 + 8) / 16 : delta;
    if (on_) {
      if (pressure <= 12) on_ = false;
    } else if (pressure >= 25) {
      on_ = true;
    }
    expression_ = on_ ? (pressure >= 500 ? 127 : pressure * 127 / 500) : 0;
  }

  bool ready() const { return count_ == 32; }
  bool valid() const { return valid_; }
  bool on() const { return valid_ && on_; }
  uint8_t expression() const { return on() ? expression_ : 0; }

 private:
  const bool xgz_;
  uint32_t sum_ = 0;
  uint16_t baseline_ = 0;
  uint16_t filtered_ = 0;
  uint8_t count_ = 0;
  uint8_t expression_ = 0;
  bool on_ = false;
  bool valid_ = false;
};
