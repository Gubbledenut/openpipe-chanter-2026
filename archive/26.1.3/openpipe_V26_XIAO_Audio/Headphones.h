#pragma once

#include "Samples.h"

#include <stddef.h>

bool beginHeadphones(uint8_t tonic, const AudioBank &bank);
void serviceHeadphones(uint8_t note, bool droneOn);
void setHeadphoneControls(uint16_t master, uint16_t expression);
void setHeadphoneDroneTonic(uint8_t tonic, const AudioBank &bank);
void setHeadphoneBank(uint8_t tonic, const AudioBank &bank);
