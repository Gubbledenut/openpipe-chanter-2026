#pragma once

inline bool playingGate(bool breathMode, bool breathOn, bool usesOnSensor, bool touchOn) {
  return breathMode ? breathOn : !usesOnSensor || touchOn;
}
