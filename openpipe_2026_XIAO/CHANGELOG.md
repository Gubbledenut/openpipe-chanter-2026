# OpenPipe 2026 XIAO changelog

## 27.0.0 · XIAO RP2040 and ESP32-S3 buttons

Set BUTTON_COUNT to 0–3 before uploading. Default 0 disables button scans. Sequential wiring enables the first N switches. Legacy wiring supports one at most. Use Configurator 27.0.0 or Local 27.0.0-L for two switches.

## 26.3.28 · Chanter sensor calibration

- Add per-electrode touch and release thresholds, live readings, recalibration and saved defaults for legacy and sequential wiring. Keep switch assignments separate.

## 26.3.27 · XIAO RP2040

- Wait 100 ms after DAC reset, allow up to five attempts and scan the independent bus after failure. Send **i** at rest to rescan and restart the DAC without rebooting the chanter.

## 26.3.25 · XIAO RP2040 and ESP32-S3

XIAO uses programmable switches instead of pots for DAC volume. ESP32-S3 retains pot control unless overridden by assigned DAC actions. Report debounced switch activity to Configurator 26.2.73. Older clients still receive the original response sizes.

## 26.3.24 · XIAO RP2040 and ESP32-S3

New builds default to sequential electrodes and independent DAC control. For an existing instrument with original wiring set both ELECTRODE_LAYOUT and SEPARATE_DAC_I2C to 0 before upload. D10 on the XIAO becomes DAC reset with the split bus. Single Hole Recorder alone uses T2 as bell. Configurator 26.2.72 adds the bell chart and independent settings for three optional switches.

## 26.3.23 · XIAO RP2040 source only

Serial Monitor reports shared bus levels, MPR121 read health and touch mask, and DAC startup status every two seconds. Send i at rest to probe the active devices.

## 26.3.21 · XIAO RP2040 source only

Optional normally open momentary switch between D10 (GPIO3) and GND. The internal pull-up needs no external resistor. Tap to toggle the drone, double-tap for the next bank or hold for 2 seconds for MIDI panic. Assign gestures in Configurator 26.2.63 or Local Configurator 1.4.1-L. A switch held at startup must be released before use. Uploading is unchanged. The DAC drone now reaches B5. Touch mode restores CC2 to full level. Invalid breath baselines now trigger a warning.

## 26.3.20 · source only

Renamed OHMI Highland to 4-hole Highland. Preset 5 keeps its mapping and saved settings. OHMI Highland (7-hole) remains separate. Use the matching OPENPIPE2026 library and Configurator 26.2.57.

## 26.3.17 · source only

- Retired Cornemuse du Centre (16 pouces). Slot 9 stays reserved. Saved selections fall back to Gaita Galega on standard layouts.

- Select XGZP6847A or MPX5010GP calibration and optional DAC detection in the sketch. Updated the wiring sheet for both sensors and the ADC divider.

## 26.3.16 · source only

- Added five note stability presets and adjustable transition hold in Configurator 26.2.32. Settings reset on restart. Closing the playing gate releases the note immediately.

## 26.3.15 · source only

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

## 26.3.14 · source update (not published)

- Add optional MPX5010GP breath activation on XIAO D2/GPIO28, USB MIDI CC2 expression, and saved Touch/Breath mode.
- Add GET capability discovery so the Configurator shows breath controls only on compatible source firmware.
- Update Configurator 26.2.26 to discover the capability and label the tonic selector "Six-finger tonic".
- Firmware binaries and published downloads are unchanged.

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

## 26.3.7 · 10 December 2026

- Add OHMI Highland (7-hole) using T1 and holes 1–4; preserve the original preset.

## 26.3.6 · 10 December 2026

- Align the XIAO sketch and Configurator-reported firmware version with the 26.3.6 release.
- Bluetooth MIDI remains ESP32-only; no XIAO behavior changes in this version update.
- Published firmware downloads remain unchanged.

## 26.3.5 · 10 December 2026

- Align the XIAO sketch and Configurator-reported firmware version with the 26.3.5 release.
- No XIAO behavior changes in this version update.
- Published firmware downloads remain unchanged.

## Wiring documentation · 8 December 2026

- Added a component-side XIAO RP2040 pin locator showing the USB-C orientation and the pins used for touch, audio and pots.

## 26.2.4 · 7 December 2026

- Standardised the USB MIDI device name to OpenPipe2026.
- Added a Great Highland Bagpipe A5 fingering with holes 1–6 covered and condensed its chart to one row.

## 26.2.3 · 7 December 2026

- Updated Low G to half-open fingering and extended the range to C7 with T1 open.
- Revised Musette to F4–G6 with hole 7 covered only for low F4.
- Changed Soprano Recorder C♯6 to T1 only and added A6 on holes 1 and 2.
- Changed Grande Cornemuse to half-closed fingering and retained T2 for the flattened third.
- Built the XIAO release at 133 MHz with deferred DAC startup.

## XIAO cold startup · 7 December 2026

- Hold the DAC in reset during startup and initialise it automatically after USB MIDI and touch sensing are running.
- Bound I²C transaction waits and return the DAC to reset if detection or setup fails.

## Wiring · 7 December 2026

- Updated the XIAO pinout to use USB 5 V for DAC VIN, 3.3 V for the MPR121 and pots, and parallel I²C wiring with common ground.

## Configurator 26.2.3 · 7 December 2026

- Added Spanish, French and German with automatic browser-language selection and a manual override. Firmware remains at 26.2.2.
- Placed the Language selector in the top-right of the Configurator header, with the web version below the title.
- Added a reconnect prompt when changing language with a chanter connected.

## 26.2.2 · 5 December 2026

- Added a browser drone level slider and a fingering-specific Sensors used diagram with an OHMI Highland compatibility message.

- Set the drone two octaves below the active tonic in onboard and browser audio.
- Updated the Configurator drone readout and four fingering charts to match the new tuning.
- Rebuilt the firmware downloads for all six supported boards.

## 26.2.1 · 5 December 2026

- Added Reset to default tuning to restore the active fingering’s default and retune the drone.

- Added a compact web Configurator with live MIDI notes, browser playback, and optional sensor monitoring.

- Added Northumbrian Smallpipes (High G) and Musette de Cour (Six-Finger Tonic) presets and fingering charts.

- Extended Low G Chanter to G6 and added forked lower-register accidentals.

- Added the Low G Chanter seven-finger tonic preset and its fingering chart.
- Added the Chanter tonic control for local audio and drone tuning.
- Standardised Configurator dropdown styling and preset names.
- Listed Grande Cornemuse (20 pouces) below Säckpipa and hid the 16-pouces preset from the Configurator and README chart list.
- Moved OH 4 C and OH 4 D chart exports out of the active chart folder.
- Matched the embedded chanter and drone loop levels to Gaita Galega with shared peak headroom.

- Renamed the active sketches, library, and Configurator to OpenPipe 2026.
- Replaced the eChanter v3.1 bank with all six original OpenPipe sound banks.
- Made Great Highland Bagpipe the startup audio bank.
- Added live sample-bank switching in the USB Configurator.
- Added Säckpipa, Uilleann Pipes, and both French cornemuse presets and fingering charts.
- Reordered the fingering and sound menus and hid OH 4 C and OH 4 D from the Configurator.
- Level-matched the Gaita Asturiana chanter samples to Gaita Galega.
- Rebuilt the six 26.2.1 HEX and UF2 downloads.

## 26.2.0 · 4 December 2026

- Combined USB MIDI and optional local audio into one sketch.
- Added audio hardware status reporting over USB MIDI.
- Restricted the optional pots to local headphone audio controls.
- Kept Classic eChanter Highland v3.1 as the sole local audio sample set.
- Redrew the A4 wiring diagram with shared sensor pinouts above the optional audio wiring.
- Embedded the Highland waveforms in the sketch source for builds from a fresh checkout.
- Replaced the 26.1.3 firmware downloads with 26.2.0 builds.

## A26.1.3 · 3 December 2026

- Added USB entry to the firmware bootloader from the configurator.

## A26.1.2 · 3 December 2026

- Added a firmware version prefix for MIDI plus local audio builds.
- Added USB selection of the sample banks built into the firmware.

## 26.1.1 · 3 December 2026

- Renamed the legacy one-hand presets to OH 4 C and OH 4 D. Existing saved selections remain compatible.
- Added six fingering charts with simplified touch-pad labels.

## 26.1.0 · 3 December 2026

- Added USB MIDI fingering selection and saved startup presets through the OpenPipe 2026 Configurator. Added firmware version and sketch identification. Changing the active fingering retunes the drone.

## 2 December 2026

- Simplified preset selection and labelled the defaults.
- Added README pinout tables for the MPR121 and both touch-pad layouts, plus the audio board and both pots.
- Formatted the point-to-point wiring diagram for A4 portrait printing.
- Published the audio sketch source and sample preparation instructions. Recordings, generated sample banks and firmware binaries remain local.
- Documented optional passive speaker wiring in the pinout. The current sketch enables headphone output.
- Added Classic eChanter Highland as a third sample option, with the original v3.1 chanter and drone waveforms. The second pot controls the drone level.

## 1 December 2026

- Added Tenor Recoder as a compile-time sample option alongside Smallpipes, which was the startup bank for that build. Included 27 recorder sustain loops and a generator. The recorder has no drones. Removed the local exported firmware folder.
- Added simultaneous headphone and USB MIDI pot control. D0 controls local volume and sends CC7. D1 controls local drone level in Smallpipes or note attack of about 3–50 ms in Tenor Recoder, and sends CC1 by default. The sketch can send CC73 instead or disable MIDI knob messages.
- Renamed the sketch folder and main file to `openpipe_2026_XIAO_Audio`, added a Brisbane revision timestamp, and switched to the [shared OPENPIPE2026 library](../libraries/OPENPIPE2026).
- Updated the [wiring diagram](XIAO-Audio-Pinout.svg) to label the second pot's dual role. The SolidCraft cap gained a screw-secured XIAO carrier and audio-board mounting posts, with side access to the headphone jack and BOOT button and a 25 mm tenon socket.
- Both sample modes compiled with Arduino-Pico and Adafruit TinyUSB. Playback and host MIDI control response still need a hardware check.

## 30 November 2026 · XIAO Audio baseline

- Added standalone 3.5 mm headphone playback through the TLV320DAC3100 alongside USB MIDI. Used looped BlueIce Mike Smallpipes samples and tonic-matched drones.
- Added two 10 kΩ linear pots for master and drone level, kept the MPR121 touch presets, and documented the MIDI-only and audio wiring layouts.
