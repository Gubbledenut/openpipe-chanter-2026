# ESP32-S3 changelog

## 27.0.0 · XIAO RP2040 and ESP32-S3 buttons

Set BUTTON_COUNT to 0–3 before uploading. Default 0 disables button scans. Sequential wiring enables the first N switches. Legacy wiring supports one at most. Use Configurator 27.0.0 or Local 27.0.0-L for two switches.

## 26.3.28 · Chanter sensor calibration

- Add per-electrode touch and release thresholds, live readings, recalibration and saved defaults for legacy and sequential wiring. Keep switch assignments separate.

## 26.3.25 · XIAO RP2040 and ESP32-S3

XIAO uses programmable switches instead of pots for DAC volume. ESP32-S3 retains pot control unless overridden by assigned DAC actions. Report debounced switch activity to Configurator 26.2.73. Older clients still receive the original response sizes.

## 26.3.24 · XIAO RP2040 and ESP32-S3

New builds default to sequential electrodes and independent DAC control. For an existing instrument with original wiring set both ELECTRODE_LAYOUT and SEPARATE_DAC_I2C to 0 before upload. D10 on the XIAO becomes DAC reset with the split bus. Single Hole Recorder alone uses T2 as bell. Configurator 26.2.72 adds the bell chart and independent settings for three optional switches.

## 26.3.20 · source only

Renamed OHMI Highland to 4-hole Highland. Preset 5 keeps its mapping and saved settings. OHMI Highland (7-hole) remains separate. Use the matching OPENPIPE2026 library and Configurator 26.2.57.

## 26.3.19 · source only

- Added optional GPIO10 switch for the same gestures and startup entry into the ROM USB downloader. Requires a working sketch.
- Added single press, double press and hold on GPIO0 after startup. Configurator 26.2.55 supports temporary and saved assignments over USB and BLE MIDI.
- Preserved BOOT recovery, the MPR121, breath calibration, optional TLV320DAC3100 and both 10 kΩ level controls.

## 26.3.18 · source only

- Added adjustable onset and full breath settings with live millivolt readings.

## 26.3.17 · source only

- Retired Cornemuse du Centre (16 pouces). Slot 9 stays reserved. Saved selections fall back to Gaita Galega on standard layouts.

- Select XGZP6847A or MPX5010GP calibration and optional DAC detection in the sketch. Updated the wiring sheet for both sensors and the ADC divider.

## 26.3.16 · source only

- Added five note stability presets and adjustable transition hold in Configurator 26.2.32. Settings reset on restart. Closing the playing gate releases the note immediately.

## 26.3.15 · source only

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

## 26.3.14 · 18 December 2026

- Add a separate Save activation control for remembering Touch or Breath at startup; Apply alone remains temporary.
- Extend Touch/Breath selection to all fingerings and both chanter layouts; preserve note-selecting touch pads.
- Report the layout inferred from the loaded fingering until a layout is explicitly saved.
- Leave other boards and published firmware downloads unchanged.

## 26.3.13 · 17 December 2026

- Add optional MPX5010GP breath activation for Gaita Galega, with MIDI CC2 over USB and BLE.
- Default to T2 activation and the Gaita Galega audio sample bank; keep saved fingering settings.
- Published firmware downloads remain unchanged at 26.3.7. Breath thresholds and wiring need further hardware validation.

## 26.3.12 · 16 December 2026

- Correct the octave-high E4 recording's playback pitch in the shared Traverso bank.
- Published firmware downloads remain unchanged at 26.3.7.

## 26.3.11 · 14 December 2026

- Replace the sine bank with Traverso loops by Itai Weissman of Dgtal Revival, used with permission.
- Remove Low G Chanter (Seven-Finger Tonic) and Grande Cornemuse (20 pouces).
- Firmware downloads remain paused.

## 26.3.10 · 13 December 2026

- Add independent local drone tuning and reset both tonic and drone together.
- Published firmware downloads remain unchanged.

## 26.3.9 · 12 December 2026

- Add persistent Standard and OHMI layouts and reject incompatible fingerings. Existing settings remain unchanged until a layout is saved.
- Published firmware downloads remain at 26.3.7.

## 26.3.8 · 11 December 2026

- Add optional TLV320DAC3100 headphone audio and master/drone potentiometers.
- Keep USB and BLE MIDI available without the DAC; retain the existing MPR121 wiring.
- The published 26.3.7 MIDI-only download is unchanged.

## 26.3.7 · 10 December 2026

- Add OHMI Highland (7-hole) using T1 and holes 1–4; preserve the original preset.

## 26.3.6 · 10 December 2026

- Add BLE MIDI SysEx receive and reply support for Configurator commands, including fragmented responses.
- Keep USB-C MIDI and Configurator support unchanged; commands receive replies over the transport they arrived on.
- Keep Bluetooth MIDI ESP32-only and retain the MIDI-only firmware without DAC/audio support.
- Published firmware downloads and Configurator download choices remain unchanged.

## 26.3.5 · 10 December 2026

- Use the shared OPENPIPE2026 MPR121 driver and matching electrode mapping used by the Teensy and XIAO sketches.
- Keep USB-C MIDI and BLE MIDI, advertise the BLE device as **OpenPipe**, and omit local DAC/audio support.
- Expose BLE MIDI characteristic reads for improved host compatibility.
- Align the firmware version reported by the ESP32 and Configurator with 26.3.5.
- Published firmware downloads and Configurator download choices remain unchanged.

## MPR121 touch input · 10 December 2026 · local MIDI build

- Replace direct ESP32 GPIO touch sensing with the shared OPENPIPE2026 MPR121 driver used by the Teensy and XIAO sketches.
- Keep USB MIDI, BLE MIDI, Configurator fingering selection, and touch-mask reporting; do not add local DAC/audio support.
- Advertise the BLE MIDI device as **OpenPipe**; keep **OpenPipe2026** as the USB-C MIDI name.
- Published firmware downloads and Configurator download choices remain unchanged.

## 26.3C.1 · 10 December 2026 · local USB/BLE MIDI build

- Use median touch calibration to reject transient outliers, including the faulty H7 startup baseline found during testing.
- Keep USB CDC diagnostics opt-in by default to reduce MIDI latency.
- Report the local firmware version as 26.3C.1 in the Configurator.
- Published firmware downloads and Configurator download choices remain unchanged.

## Local robust touch calibration · 10 December 2026

- Replace averaged startup touch baselines with medians so transient high readings cannot mask later touches; H7's observed baseline was far above its idle raw reading.
- Apply the same calibration to the main firmware, MIDI test, and touch diagnostic.
- Published firmware downloads and firmware versions remain unchanged.

## Local threshold follow-up · 10 December 2026

- Supersede the 26.2.10 local 4%/2% thresholds with 1% activation and 0.5% release; hardware testing showed H4 rising only about 1.2% above baseline.
- The user verified the complete C4–C5 MIDI test sequence with these thresholds. Keep Serial Monitor closed during play because USB CDC diagnostics add noticeable lag.
- Published firmware downloads and firmware versions remain unchanged.

## 26.2.10 · 9 December 2026 · local false-touch test

- Raise touch activation/release thresholds to 4%/2% after the repaired channel mapping revealed idle false touches.
- Published firmware downloads remain unchanged.

## 26.2.9 · 9 December 2026 · local touch fix

- Fix Arduino-ESP32 4.0.0 S3 touch-channel lookup by defining the missing touch-channel count fallback in the locally installed core.
- Published firmware downloads remain unchanged.

## 26.2.8 · 9 December 2026 · local touch diagnostic build

- Include the Arduino core touch-channel mapping in each raw touch diagnostic line.
- Published firmware downloads remain unchanged.

## 26.2.7 · 9 December 2026 · local touch diagnostic build

- Report raw touch readings and calibrated baselines over USB CDC for troubleshooting.
- Published firmware downloads remain unchanged.

## 26.2.6 · 9 December 2026 · local test build

- Give the ESP32-S3 test firmware a distinct version in the Configurator.
- Lower the direct-touch activation threshold to 1.5%, with 0.7% release hysteresis, to match ESP32-S3 touch benchmark sensitivity.
- Published firmware downloads remain unchanged.

## Local USB/BLE MIDI-only test

- Removed the ESP32 DAC/audio output, embedded sample banks, and audio-pot handling.
- Added standard BLE MIDI output alongside USB MIDI. The Configurator continues to use USB MIDI.
- Kept the Configurator's browser-side speaker preview; it does not depend on firmware audio hardware.
- Firmware version and published downloads are unchanged.

## Local touch test

- Lowered the touch/release thresholds from 12%/7% to 4%/2% to recognize smaller capacitance changes on the direct-contact ESP32-S3 inputs.
- This is a local test change; the firmware version and published downloads are unchanged.

## Wiring documentation · 8 December 2026

- Added front and rear ESP32-S3-Zero pin locators showing the USB-C orientation and the inner and rear pads.

## 26.2.5 · 7 December 2026

- Added two optional 10 kΩ headphone controls on GP13 and GP14, enabled by default.
- Added an A4 pinout for direct touch, optional DAC and both pots.

## 26.2.4 · 7 December 2026

- Standardised the USB MIDI device name to OpenPipe2026.
- Added a Great Highland Bagpipe A5 fingering with holes 1–6 covered and condensed its chart to one row.

## 26.2.3 · 7 December 2026

- Updated Low G to half-open fingering and extended the range to C7 with T1 open.
- Revised Musette to F4–G6 with hole 7 covered only for low F4.
- Changed Soprano Recorder C♯6 to T1 only and added A6 on holes 1 and 2.
- Changed Grande Cornemuse to half-closed fingering and retained T2 for the flattened third.

## 26.2.2 · 7 December 2026

- Added Waveshare ESP32-S3-Zero firmware with direct capacitive touch for standard and OHMI chanters.
- Added native USB MIDI and Configurator support for fingering selection, saved presets and touch display.
- Added optional TLV320DAC3100 headphone output with embedded OpenPipe sample banks and local tuning.
