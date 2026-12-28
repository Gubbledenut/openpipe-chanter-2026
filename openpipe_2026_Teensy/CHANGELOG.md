# OpenPipe 2026 Teensy changelog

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

- Add optional MPX5010GP breath activation on A2/pin 16, USB MIDI CC2 expression, and saved Touch/Breath mode.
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

- Align the Teensy sketch and Configurator-reported firmware version with the 26.3.6 release.
- Bluetooth MIDI remains ESP32-only; no Teensy behavior changes in this version update.
- Published firmware downloads remain unchanged.

## 26.3.5 · 10 December 2026

- Align the Teensy sketch and Configurator-reported firmware version with the 26.3.5 release.
- No Teensy behavior changes in this version update.
- Published firmware downloads remain unchanged.

## Wiring documentation · 8 December 2026

- Added a component-side Teensy 4.0 pin locator showing the USB orientation and the pins used for touch, audio and pots.

## 26.2.4 · 7 December 2026

- Standardised the USB MIDI device name to OpenPipe2026.
- Added a Great Highland Bagpipe A5 fingering with holes 1–6 covered and condensed its chart to one row.

## 26.2.3 · 7 December 2026

- Updated Low G to half-open fingering and extended the range to C7 with T1 open.
- Revised Musette to F4–G6 with hole 7 covered only for low F4.
- Changed Soprano Recorder C♯6 to T1 only and added A6 on holes 1 and 2.
- Changed Grande Cornemuse to half-closed fingering and retained T2 for the flattened third.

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

- Added Teensy 4.1 support with PJRC Audio Adapter Rev D and D2.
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
- Renamed the folder and main Arduino file to `openpipe_2026_Teensy_Audio`. Verified compilation with the matching names.
- Added Classic eChanter Highland as a third sample option, with the original v3.1 chanter and drone waveforms. The second pot controls the drone level.

## 1 December 2026

- Created the local Teensy 4.0 audio sketch using the Teensy MIDI fingering logic and the [shared OPENPIPE2026 library](../libraries/OPENPIPE2026). It sends USB MIDI and plays local audio simultaneously.
- Moved from a proposed PCM5102 and Duinotech speaker arrangement to a socketed Teensy Audio Adapter Rev D or D2. The sketch initialises the SGTL5000 codec for 3.5 mm headphone playback.
- Added compile-time Smallpipes and Tenor Recoder banks, with PCM stored in flash. Tenor Recorder was the startup bank for that build. The default fingering is Gaita Galega.
- Added local volume on A0 and drone level on A1 for Smallpipes. In Tenor Recoder, A1 adjusts each new note's attack from about 3 to 50 ms. The same pots send CC7 and CC1 over USB MIDI by default. The sketch can send CC73 on the second pot or disable MIDI knob messages.
- Added the [stacked Audio Adapter pinout](Teensy-Audio-Pinout.svg) and documented both B10K pots in the sketch and README.
- Both sample modes compiled for Teensy 4.0 with USB Type set to MIDI. Playback and host MIDI control response still need a hardware check.
