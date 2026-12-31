#pragma once
#include <stdint.h>

// Active-low BOOT. Ignore startup until a stable release. Defer a single
// tap until the double-tap window ends. A hold consumes the entire gesture.
class FunctionButton {
 public:
  enum Event : uint8_t { Single, Double, Hold, Idle };
  // Stretch a debounced tap across the 100 ms browser polling interval.
  // This affects only the visual indicator, never the gesture timers.
  bool indicated(uint32_t now) const {
    return stable || (flashing && now - pressed < 170);
  }
  Event poll(bool down, uint32_t now) {
    if (now - pressed >= 170) flashing=false;
    if (down != raw) { raw = down; changed = now; }
    if (now - changed < 20) return Idle;
    if (!armed) { armed = !down; return Idle; }
    if (down != stable) {
      stable = down;
      if (down) {
        pressed = changed;
        flashing = true;
        held = false;
        if (pending && changed - released >= 300) {
          pending = false;
          return Single;
        }
      } else {
        if (held) return Idle;
        if (changed - pressed >= 2000) { pending = false; return Hold; }
        if (pending) { pending = false; return Double; }
        released = changed;
        pending = true;
      }
    }
    if (stable && !held && now - pressed >= 2000) {
      pending = false;
      held = true;
      return Hold;
    }
    if (!stable && pending && now - released >= 300) {
      pending = false;
      return Single;
    }
    return Idle;
  }
 private:
  bool flashing=false;
  bool armed=false, raw=false, stable=false, held=false, pending=false;
  uint32_t changed=0, pressed=0, released=0;
};
