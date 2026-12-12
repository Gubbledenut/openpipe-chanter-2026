// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

constexpr int OUTPUT = 1;
constexpr int LOW = 0;
constexpr int HIGH = 1;
extern int resetLevel;
inline void pinMode(int, int) {}
inline void digitalWrite(int, int value) { resetLevel = value; }
inline void delay(int) {}
template <typename T> T constrain(T value, T low, T high) {
  return std::max(low, std::min(value, high));
}
