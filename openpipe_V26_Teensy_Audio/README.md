# Teensy Audio

Local Teensy 4.0 version with simultaneous USB MIDI and standalone headphone playback. It uses the shared OPENPIPEV26 MPR121 driver and fingering tables. The main sketch retains the Teensy touch wiring and default Gaita Galega preset. Select a different fingering or choose Smallpipes, Tenor Recoder or Classic eChanter Highland in the main sketch. The recorder preset plays without drones.

## Headphones with the Teensy Audio Adapter

Use a Teensy 4.x Audio Adapter marked **Rev D** or **Rev D2** and plug headphones into its onboard 3.5 mm socket. The same USB connection powers the setup and carries MIDI. A USB power bank can power standalone headphone playback.

If mounting the adapter separately, wire Teensy 7 to adapter DIN, 20 to LRCLK, 21 to BCLK and 23 to MCLK. Wire 18 (SDA), 19 (SCL), 3.3 V and GND to the matching adapter pins. The MPR121 stays on the same I²C bus. For a remote headphone socket, use an insulated stereo jack and keep its sleeve isolated from Teensy ground. See the [PJRC adapter pinout](https://www.pjrc.com/store/teensy3_audio.html).

## Volume controls

For the B10K master and drone pots, wire the outer terminals to Teensy 3.3 V and GND. Connect the master wiper to A0 (pin 14) and the drone/attack wiper to A1 (pin 15). If omitting the pots, tie A0 to 3.3 V and A1 to GND. A1 controls drone level for Smallpipes and Classic eChanter Highland and note attack for Tenor Recoder. In recorder mode, turn the knob up for a slower onset, from about 3 to 50 ms. Each new note takes the current setting. Start the first test with the master volume low.

## USB MIDI pot controls

By default, the master pot also sends CC7 (channel volume) and the second pot sends CC1 (modulation). The knob positions are sent when USB MIDI connects and again as values change. Set `MIDI_SECOND_POT_CC` to `73` for attack on supported instruments, or set `SEND_MIDI_POTS` to `false` for local controls only. The receiving software instrument determines how it responds.

## Build

In Arduino IDE, choose Teensy 4.0 and USB Type MIDI. The Teensy Audio Library comes with Teensyduino. Install the local library from `../libraries/OPENPIPEV26` in the Arduino sketchbook if it is not already linked. Audio comes from the adapter’s headphone socket.

Generate the selected bank locally before compiling. Follow the [sample preparation instructions](../README.md#build-an-audio-sketch). Smallpipes recordings are credited to BlueIce Mike.

- [PJRC Teensy 4.0 power and pinout](https://www.pjrc.com/store/teensy40.html)


## Classic eChanter Highland

Select `CLASSIC_ECHANTER_HIGHLAND` under `AUDIO_SAMPLES` in the main sketch. It uses the original eChanter v3.1 Highland chanter and drone loops. The single drone follows the chosen fingering preset’s tonic in octave 2. Use the second pot to set its level or turn it fully down to mute it. This option is independent of the selected fingering. The source waveforms are credited in `ClassicHighlandSamples.cpp`.
