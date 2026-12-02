#pragma once

#include "Samples.h"

#include <stddef.h>

bool beginHeadphones(uint8_t tonic, const AudioSample *samples,
                     size_t sampleCount, const AudioSample *droneBank,
                     bool classicHighland);
void serviceHeadphones(uint8_t note, bool droneOn);
void setHeadphoneControls(uint16_t master, uint16_t expression);
void setHeadphoneDroneTonic(uint8_t tonic, const AudioSample *droneBank, bool classicHighland);
