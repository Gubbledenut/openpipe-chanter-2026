// Original OpenPipe by Xulio Coira / OpenPipe Labs; see project README for credits.
#pragma once

#include <OpenPipeConfig.h>
#include "OpenPipeSamples.h"

#include <Wire.h>
void selectDacBus(bool split);
TwoWire &dacWire();
void holdHeadphonesInReset();
uint8_t dacStartupWireError();
OpenPipeConfig::AudioStatus beginHeadphones(uint8_t tonic, const AudioBank &bank);
bool serviceHeadphones(uint8_t note, bool droneOn);
void setHeadphoneControls(uint16_t master, uint16_t drone);
void setHeadphoneBank(uint8_t tonic, const AudioBank &bank, int8_t transpose, uint8_t droneNote = OpenPipeConfig::NONE);
