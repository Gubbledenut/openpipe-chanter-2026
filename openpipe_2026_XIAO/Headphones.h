// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include "Samples.h"
#include <OpenPipeConfig.h>

#include <stddef.h>

#include <Wire.h>
void selectDacBus(bool split);
TwoWire &dacWire();
void holdHeadphonesInReset();
void releaseHeadphoneReset();
uint8_t dacStartupWireError();
OpenPipeConfig::AudioStatus beginHeadphones(uint8_t tonic, const AudioBank &bank);
void serviceHeadphones(uint8_t note, bool droneOn);
void setHeadphoneControls(uint16_t master, uint16_t expression);
void setHeadphoneBank(uint8_t tonic, const AudioBank &bank, int8_t transpose = 0, uint8_t droneNote = OpenPipeConfig::NONE);
