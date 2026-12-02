# OpenPipe V26 for Seeed XIAO RP2040

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-v26-configurator) after flashing this firmware once. To set the firmware default in Arduino IDE, follow the steps below.

Open [`openpipe_V26_XIAO.ino`](openpipe_V26_XIAO.ino) in Arduino IDE.

1. Find `FINGERING`. Add `//` at the start of the active line to turn it off. Remove the leading `//` from the line you want. Leave **exactly one** fingering line active.
2. Compile and upload.

**Default:** OHMI Highland (A tonic) fingering.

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

## Build

In Arduino IDE, use the **Arduino-Pico** board package, select **Seeed XIAO RP2040**, then choose **Tools → USB Stack → Adafruit TinyUSB**. The Arduino-Pico package supplies Wire and TinyUSB.

## Flash a compiled UF2

Hold **BOOT** while plugging the XIAO into USB. When **RPI-RP2** appears in Finder, release **BOOT** and copy the XIAO build's `.uf2` file onto the drive. The board reboots automatically.

[Seeed XIAO RP2040 guide](https://wiki.seeedstudio.com/XIAO-RP2040/) · [Arduino-Pico USB documentation](https://arduino-pico.readthedocs.io/en/latest/usb.html)

The MPR121 driver and fingering generator are adapted from the [OpenPipe Arduino library](https://github.com/openpipelabs/OpenPipeLibrary) under GPLv3 or later. See the source notices and LICENSE.

See [CHANGELOG.md](CHANGELOG.md) for the revision history.
