# Teensy Audio changelog

## 2 December 2026

- Added Classic eChanter Highland as a third sample option, with the original v3.1 chanter and drone waveforms. The second pot controls the drone level.

## 1 December 2026

- Created the local Teensy 4.0 audio sketch using the Teensy MIDI fingering logic and the [shared OPENPIPEV26 library](../libraries/OPENPIPEV26). It sends USB MIDI and plays local audio simultaneously.
- Moved from a proposed PCM5102 and Duinotech speaker arrangement to a socketed Teensy Audio Adapter Rev D or D2. The sketch initialises the SGTL5000 codec for 3.5 mm headphone playback.
- Added compile-time Smallpipes and Tenor Recoder banks, with PCM stored in flash. Tenor Recoder is selected in the current sketch. The default fingering is Gaita Galega.
- Added local volume on A0 and drone level on A1 for Smallpipes. In Tenor Recoder, A1 adjusts each new note's attack from about 3 to 50 ms. The same pots send CC7 and CC1 over USB MIDI by default. The sketch can send CC73 on the second pot or disable MIDI knob messages.
- Added the [stacked Audio Adapter pinout](Teensy-Audio-Pinout.svg) and documented both B10K pots in the sketch and README.
- Both sample modes compiled for Teensy 4.0 with USB Type set to MIDI. Playback and host MIDI control response still need a hardware check.
