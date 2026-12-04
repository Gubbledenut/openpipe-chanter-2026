# OpenPipe V26 XIAO

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Arduino IDE loads it via the OPENPIPEV26 link in the sketchbook libraries folder. On another computer, install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

USB MIDI and standalone stereo headphone playback from the same fingering events. USB-C powers the XIAO from a computer or a power bank. The local headphone mix does not require a connected MIDI host.

USB MIDI runs with an MPR121 on the XIAO RP2040. The TLV320DAC3100 module is optional. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

## Choose a fingering and sound

Use the [USB configurator](../README.md#openpipe-v26-configurator) to choose a fingering and a sample set over USB. The sample set returns to the firmware default at startup.

**Defaults:** OHMI Highland (A tonic) fingering and Classic eChanter Highland v3.1 samples.

Firmware **26.2.0** supports USB MIDI with just the controller, MPR121 and touch pads. Local audio and its pots are optional. See the [A4 wiring SVG](XIAO-Audio-Pinout.svg) for the required and optional connections.

## Wiring pinout

### MPR121 to controller

Set the MPR121 I²C address to `0x5A`. Connect the controller to the computer with a USB data cable for power and MIDI.

| MPR121 pin | XIAO RP2040 |
| --- | --- |
| SDA | D4 (GPIO6) |
| SCL | D5 (GPIO7) |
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

The DAC shares SDA and SCL with the MPR121. Plug headphones into the DAC’s 3.5 mm jack. The current firmware disables the speaker output. [A4 wiring diagram](XIAO-Audio-Pinout.svg)

| TLV320DAC3100 pin | XIAO RP2040 |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | D4 (GPIO6) |
| SCL | D5 (GPIO7) |
| BCK | D6 (GPIO0) |
| WSEL | D7 (GPIO1) |
| DIN | D8 (GPIO2) |
| RST | D9 (GPIO4) |
| MCK | Leave unconnected |

### Optional local-audio controls

For adjustable headphone audio, fit two 10 kΩ linear potentiometers.

| Pot | Centre wiper | Outer terminals |
| --- | --- | --- |
| Master volume | D0 (GPIO26) | 3V3 and GND |
| Drone / attack | D1 (GPIO27) | 3V3 and GND |

If you fit the DAC without pots, tie D0 to 3V3 and D1 to GND.

## Wiring and controls

Open [XIAO Audio pinout](XIAO-Audio-Pinout.svg) for the XIAO, MPR121, TLV320DAC3100 and two B10K linear potentiometers. Use the DAC breakout's 3.5 mm jack. Turn the master knob down before the first test. The mix is mono on both channels. The second knob controls drone level for Smallpipes and Classic eChanter Highland or note attack (about 3–50 ms) for Tenor Recoder.

In the legacy presets, the E5 ON pad gates the drone and chanter. In OHMI Highland, a valid fingering starts the drone, which continues for up to 120 ms after the last valid fingering before fading. E5 is finger 4 in that preset.

## Build and upload

Use Arduino-Pico, select **Seeed XIAO RP2040**, and set **Tools → USB Stack → Adafruit TinyUSB**. Install **Adafruit TLV320 I2S** and **Adafruit BusIO** through Arduino Library Manager. Arduino-Pico supplies I²S, Wire and TinyUSB. This build uses Arduino-Pico 5.5.0 and Adafruit TLV320 I2S 1.0.1.

For the first Arduino upload, hold **BOOT** while connecting USB and select **UF2 Board** under **Tools → Port**. Subsequent Arduino uploads can use the board's USB serial port. To use the compiled UF2, hold BOOT while connecting USB and copy the file onto **RPI-RP2** in Finder. The board restarts automatically.

## Samples

A fresh checkout builds for MIDI-only use. Local audio requires generated sample banks in the sketch folder. The configurator’s compiled downloads are the archived 26.1.3 builds. Smallpipes recordings are credited to BlueIce Mike.

## Classic eChanter Highland

Choose Classic eChanter Highland in the configurator when that bank is included in the build. It uses the original eChanter v3.1 Highland chanter and drone loops. The single drone follows the chosen fingering preset’s tonic in octave 2. Use the second pot to set its level or turn it fully down to mute it. This option is independent of the selected fingering. The source waveforms are credited in `ClassicHighlandSamples.cpp`.
