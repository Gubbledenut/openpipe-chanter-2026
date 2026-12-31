# OpenPipe Chanter firmware history

[Chanter guide](README.md) · [Configurator history](docs/CHANGELOG.md) · [Full project history](https://github.com/Gubbledenut/openpipe-chanter-2026/commits/main/)

These are source milestones. Firmware downloads remain paused. For detailed changes and earlier releases see [Teensy](openpipe_2026_Teensy/CHANGELOG.md), [XIAO RP2040](openpipe_2026_XIAO/CHANGELOG.md) and [ESP32-S3](openpipe_2026_ESP32_S3_Mini/CHANGELOG.md). The [Pico 2 W guide](pico2w_openpipe_wifi/README.md) covers its onboard Wi-Fi page and BLE MIDI.

## 27.0.0 · XIAO RP2040 and ESP32-S3 buttons

Set BUTTON_COUNT to 0–3 before uploading. Default 0 disables button scans. Sequential wiring enables the first N switches. Legacy wiring supports one at most. Use Configurator 27.0.0 or Local 27.0.0-L for two switches.

## 26.3.25 · XIAO RP2040 and ESP32-S3

XIAO uses programmable switches instead of pots for DAC volume. ESP32-S3 retains pot control unless overridden by assigned DAC actions. Report debounced switch activity to Configurator 26.2.73. Older clients still receive the original response sizes.

## 26.3.24 · XIAO RP2040 and ESP32-S3

New builds default to sequential electrodes and independent DAC control. For an existing instrument with original wiring set both ELECTRODE_LAYOUT and SEPARATE_DAC_I2C to 0 before upload. D10 on the XIAO becomes DAC reset with the split bus. Single Hole Recorder alone uses T2 as bell. Configurator 26.2.72 adds the bell chart and independent settings for three optional switches.

## 26.3.23 · XIAO RP2040 source only

Serial Monitor reports shared bus levels, MPR121 read health and touch mask, and DAC startup status every two seconds. Send i at rest to probe the active devices.

## 26.3.22 · all four chanter sketches

Preset 6 now uses Single Hole Recorder at C4. Saved selections keep their slot. T1 is binary, half-thumb maps to open and T2 is unused. The alternate C♯5 yields to A5. Bell-dependent notes are unavailable.

ESP32-S3 now reports MPR121 read errors and DAC startup status in Serial Monitor. Send i at rest to check the running DAC.

## 26.3.21 · XIAO RP2040 source only

Optional normally open momentary switch between D10 (GPIO3) and GND. The internal pull-up needs no external resistor. Tap to toggle the drone, double-tap for the next bank or hold for 2 seconds for MIDI panic. Assign gestures in Configurator 26.2.63 or Local Configurator 1.4.1-L. A switch held at startup must be released before use. Uploading is unchanged. The DAC drone now reaches B5. Touch mode restores CC2 to full level. Invalid breath baselines now trigger a warning.

## 26.3.20 · source only

Renamed OHMI Highland to 4-hole Highland. Preset 5 keeps its mapping and saved settings. OHMI Highland (7-hole) remains separate. Use the matching OPENPIPE2026 library and Configurator 26.2.57.

## 26.3.19 · ESP32-S3-Zero only

Added [programmable BOOT button gestures](openpipe_2026_ESP32_S3_Mini/README.md#boot-and-function-button) with separate saved assignments. Use the matching OPENPIPE2026 library. Other chanter boards retain their firmware versions.

## 26.3.18

Teensy, XIAO RP2040, ESP32-S3 and Pico 2 W gained adjustable breath onset and full breath. Configurator 26.2.46 or later can apply or save both values independently of activation mode. See [breath setup](README.md#adjusting-breath-sensitivity).

## 26.3.17

Firmware 26.3.17 retires Cornemuse du Centre (16 pouces). Preset ID 9 remains reserved. Existing Standard instruments with this preset saved start on Gaita Galega. The Configurator retains the historical Gaita chart for Teensy 26.3.11.

Added sensor selection and optional DAC detection to supported sketches. The wiring guides cover both pressure sensors and the ADC divider.

## 26.3.16

Added five latency presets and an adjustable transition hold. Closing the playing gate releases the note immediately.

## 26.3.15

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

## 26.3.14

Added breath support on compatible builds. ESP32 infers the layout from the active fingering until a layout is saved.

## 26.3.12 and 26.3.11

Firmware 26.3.12 corrects the octave-high E4 Traverso sample across the audio boards. Firmware 26.3.11 replaced the local **Sine Wave** bank with Traverso loops recorded by Itai Weissman of [Dgtal Revival](https://www.dgtalrevival.com/), used with permission. Select **Traverso** to hear it through the board's optional audio hardware or the computer speaker, including with MIDI-only boards. On older audio firmware, an already active Sine Wave remains correctly identified but is not offered in the sample list. The other banks retain their existing levels.

The Low G Chanter (Seven-Finger Tonic) and Grande Cornemuse (20 pouces) presets were removed in 26.3.11. If either was saved as the startup preset, the firmware falls back to the sketch's default fingering, or the layout's default if that is incompatible.

## 26.3.9

With firmware 26.3.9, select and **Save layout** as Standard or OHMI before choosing a fingering. Standard offers the usual fingerings plus OHMI Highland (7-hole). OHMI offers the original OHMI Highland mapping. Saving a layout also saves the current compatible fingering as the startup preset. If it is incompatible, the firmware selects and saves Gaita Galega for Standard or OHMI Highland for OHMI. Earlier saved settings are preserved on upgrade until a layout is saved. Until then the full list remains available. ESP32 firmware 26.3.14 displays an inferred layout based on the loaded fingering until a layout is explicitly saved. Older firmware cannot enforce layouts.
