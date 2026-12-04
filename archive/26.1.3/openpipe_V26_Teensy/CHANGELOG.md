# OpenPipe V26 Teensy changelog

## M26.1.3 · 3 December 2026

- Enabled Teensy LC builds and board identification for the MPR121 MIDI sketch.
- Added Teensy 3.5, 3.6 and 4.1 support for MPR121 USB MIDI.
- Added USB entry to the firmware bootloader from the configurator.

## M26.1.2 · 3 December 2026

- Added a firmware version prefix for MIDI-only builds.
- The configurator identifies MIDI-only builds and displays fingering controls.

## 26.1.1 · 3 December 2026

- Renamed the legacy one-hand presets to OH 4 C and OH 4 D. Existing saved selections remain compatible.
- Added six fingering charts with simplified touch-pad labels.

## 26.1.0 · 3 December 2026

- Added USB MIDI fingering selection and saved startup presets through the OpenPipe V26 Configurator. Added firmware version and sketch identification.

## 2 December 2026

- Simplified preset selection and labelled the defaults.
- Added README pinout tables for the MPR121 and both touch-pad layouts.
- Aligned the sketch header and README with the OpenPipe V26 filename.

## 1 December 2026

- Renamed the sketch folder and main file to `openpipe_V26_Teensy` and added a Brisbane revision timestamp in the sketch.
- Moved the MPR121 driver, fingering generator and generated tables into the [shared OPENPIPEV26 library](../libraries/OPENPIPEV26). The sketch documents the shared paths.
- Verified compilation for Teensy 4.0 with USB Type set to MIDI.

## 28 November 2026 · V26 baseline

- Organised the OpenPipe-derived MPR121 driver and fingering tables into sketch tabs. Added an editable fingering generator, wiring notes for both electrode layouts, and HEX upload instructions.
- Included legacy fingerings and OHMI Highland (A tonic). E5 gates legacy presets and acts as a note sensor in OHMI Highland. Invalid patterns are silent.
- Set Gaita Galega as the default. Kept Teensy USB MIDI as the output and added attribution to OpenPipe Labs, Xulio Coira, and David Jacobs with ChatGPT.
