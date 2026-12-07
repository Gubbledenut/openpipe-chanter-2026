#pragma once

#include "Samples.h"
#include <OpenPipeConfig.h>

#include <stddef.h>

OpenPipeConfig::AudioStatus beginHeadphones(uint8_t tonic, const AudioBank &bank);
void setHeadphoneControls(uint16_t master, uint16_t drone);
void serviceHeadphones(uint8_t note, bool droneOn);
void setHeadphoneBank(uint8_t tonic, const AudioBank &bank, int8_t transpose = 0);
