#pragma once

#include <Arduino.h>

bool startBleMidi();
bool bleMidiReady();
bool bleMidiSubscribed();
bool sendBleMidi(uint8_t status, uint8_t first, uint8_t second);
