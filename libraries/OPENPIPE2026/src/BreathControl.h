#pragma once
#include <stdint.h>

class BreathControl {
 public:
  explicit BreathControl(uint8_t profile = 1) : xgz_(profile == 2) {
    setRange(defaultOnset(), defaultFull());
  }

  // All thresholds are in millivolts above the calibrated ADC idle voltage.
  uint8_t sensor() const { return xgz_ ? 2 : 1; }
  uint16_t defaultOnset() const { return xgz_ ? 44 : 25; }
  uint16_t defaultFull() const { return xgz_ ? 889 : 500; }
  uint16_t onset() const { return onset_; }
  uint16_t full() const { return full_; }
  uint16_t level() const { return filtered_ > baseline_ ? filtered_ - baseline_ : 0; }
  bool setRange(uint16_t low, uint16_t high) {
    if (low < 5 || high <= low || high > 2500) return false;
    onset_ = low;
    full_ = high;
    return true;
  }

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
    const uint16_t delta = level();
    if (on_) {
      if (delta <= onset_ / 2) on_ = false;
    } else if (delta >= onset_) {
      on_ = true;
    }
    uint16_t cc = uint32_t(delta) * 127 / full_;
    expression_ = !on_ ? 0 : cc >= 127 ? 127 : cc ? cc : 1;
  }

  bool ready() const { return count_ == 32; }
  bool valid() const { return valid_; }
  bool on() const { return valid_ && on_; }
  uint8_t expression() const { return on() ? expression_ : 0; }

 private:
  const bool xgz_;
  uint16_t onset_, full_;
  uint32_t sum_ = 0;
  uint16_t baseline_ = 0;
  uint16_t filtered_ = 0;
  uint8_t count_ = 0;
  uint8_t expression_ = 0;
  bool on_ = false;
  bool valid_ = false;
};
