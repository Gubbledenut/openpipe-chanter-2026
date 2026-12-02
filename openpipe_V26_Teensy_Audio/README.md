# Teensy Audio

Local Teensy 4.0 version with simultaneous USB MIDI and standalone headphone playback. It uses the shared OPENPIPEV26 MPR121 driver and fingering tables. The recorder preset plays without drones.

## Choose a fingering and sound

Use the [USB configurator](../README.md#openpipe-v26-configurator) after flashing this firmware once. To set the firmware default in Arduino IDE, follow the steps below.

Open [`openpipe_V26_Teensy_Audio.ino`](openpipe_V26_Teensy_Audio.ino) in Arduino IDE.

1. Find `FINGERING`. Add `//` at the start of the active line to turn it off. Remove the leading `//` from the line you want. Leave **exactly one** fingering line active.
2. Do the same under `AUDIO_SAMPLES`. Leave **exactly one** sample line active.
3. Compile and upload.

**Defaults:** Gaita Galega fingering and Tenor Recoder samples.

## Wiring pinout

### MPR121 to controller

Set the MPR121 I²C address to `0x5A`. Connect the controller to the computer with a USB data cable for power and MIDI.

| MPR121 pin | Teensy 4.0 |
| --- | --- |
| SDA | 18 (A4) |
| SCL | 19 (A5) |
| 3.3 V power input | 3.3 V |
| GND | GND |
| IRQ | Leave unconnected |

See the [fingering charts](../README.md#fingering-charts) for note patterns.

### One-hand touch pads

For OHMI Highland and legacy OH 4 C and OH 4 D. E5 selects notes in OHMI Highland and acts as ON in legacy OH 4 C and OH 4 D.

| Touch pad | MPR121 electrode | Wire colour |
| --- | --- | --- |
| Rear thumb | E9 | Blue |
| Finger 1 (top front) | E4 | Yellow |
| Finger 2 | E2 | Orange |
| Finger 3 | E1 | Red |
| Finger 4 (bottom) | E5 | Green |

### Legacy standard touch pads

For Gaita Galega, Gaita Asturiana and Great Highland Bagpipe.

| Touch pad | MPR121 electrode | Wire colour |
| --- | --- | --- |
| Left thumb (rear) | E9 | Grey |
| Left finger 1 | E10 | White |
| Left finger 2 | E6 | Violet |
| Left finger 3 | E7 | Blue |
| Right finger 1 | E4 | Yellow |
| Right thumb (ON) | E5 | Green |
| Right finger 2 | E2 | Orange |
| Right finger 3 | E1 | Red |
| Right finger 4 | E0 | Brown |

### Headphone audio board

The socketed Rev D/D2 adapter connects through its headers. Use this table if wiring the adapter separately. Plug headphones into the adapter’s 3.5 mm socket. [A4 wiring diagram](Teensy-Audio-Pinout.svg)

| Audio Adapter pin | Teensy 4.0 |
| --- | --- |
| DIN | 7 |
| LRCLK | 20 |
| BCLK | 21 |
| MCLK | 23 |
| SDA | 18 (A4) |
| SCL | 19 (A5) |
| 3.3 V | 3.3 V |
| GND | GND |

### Volume controls

Use two 10 kΩ linear potentiometers.

| Pot | Centre wiper | Outer terminals |
| --- | --- | --- |
| Master volume | A0 (pin 14) | 3.3 V and GND |
| Drone / attack | A1 (pin 15) | 3.3 V and GND |

## Headphones with the Teensy Audio Adapter

Use a Teensy 4.x Audio Adapter marked **Rev D** or **Rev D2** and plug headphones into its onboard 3.5 mm socket. The same USB connection powers the setup and carries MIDI. A USB power bank can power standalone headphone playback.

The adapter and MPR121 share the I²C bus. For a remote headphone socket, use an insulated stereo jack and keep its sleeve isolated from Teensy ground. See the [PJRC adapter pinout](https://www.pjrc.com/store/teensy3_audio.html).

## Using the volume controls

For the B10K master and drone pots, wire the outer terminals to Teensy 3.3 V and GND. Connect the master wiper to A0 (pin 14) and the drone/attack wiper to A1 (pin 15). If omitting the pots, tie A0 to 3.3 V and A1 to GND. A1 controls drone level for Smallpipes and Classic eChanter Highland and note attack for Tenor Recoder. In recorder mode, turn the knob up for a slower onset, from about 3 to 50 ms. Each new note takes the current setting. Start the first test with the master volume low.

## USB MIDI pot controls

By default, the master pot also sends CC7 (channel volume) and the second pot sends CC1 (modulation). The knob positions are sent when USB MIDI connects and again as values change. Set `MIDI_SECOND_POT_CC` to `73` for attack on supported instruments, or set `SEND_MIDI_POTS` to `false` for local controls only. The receiving software instrument determines how it responds.

## Build

In Arduino IDE, choose Teensy 4.0 and USB Type MIDI. The Teensy Audio Library comes with Teensyduino. Install the local library from `../libraries/OPENPIPEV26` in the Arduino sketchbook if it is not already linked. Audio comes from the adapter’s headphone socket.

Generate the selected bank locally before compiling. Follow the [sample preparation instructions](../README.md#build-an-audio-sketch). Smallpipes recordings are credited to BlueIce Mike.

- [PJRC Teensy 4.0 power and pinout](https://www.pjrc.com/store/teensy40.html)


## Classic eChanter Highland

Select `CLASSIC_ECHANTER_HIGHLAND` under `AUDIO_SAMPLES` in the main sketch. It uses the original eChanter v3.1 Highland chanter and drone loops. The single drone follows the chosen fingering preset’s tonic in octave 2. Use the second pot to set its level or turn it fully down to mute it. This option is independent of the selected fingering. The source waveforms are credited in `ClassicHighlandSamples.cpp`.
