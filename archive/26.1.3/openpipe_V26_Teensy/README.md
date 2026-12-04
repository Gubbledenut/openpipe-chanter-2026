# Flash openpipe_V26_Teensy from a HEX file

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

Compatible boards are **Teensy LC, 3.5, 3.6, 4.0 and 4.1**. Use a HEX built for your exact board with **USB Type → MIDI** and the fingering preset you want. These settings are built into the HEX.

1. Connect the Teensy with a USB data cable. If other Teensy boards are connected, unplug them first.
2. Open **Teensy Loader**, choose **File → Open HEX File**, and select the compiled file.
3. Turn on **Auto**, then briefly press and release the Teensy's physical **Program** button.
4. Wait for Teensy Loader to finish programming and reboot the board.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-v26-configurator) after flashing this firmware once. To set the firmware default in Arduino IDE, follow the steps below.

Open [`openpipe_V26_Teensy.ino`](openpipe_V26_Teensy.ino) in Arduino IDE.

1. Find `FINGERING`. Add `//` at the start of the active line to turn it off. Remove the leading `//` from the line you want. Leave **exactly one** fingering line active.
2. Compile and upload.

**Default:** Gaita Galega fingering.

## Wiring pinout

### MPR121 to controller

Set the MPR121 I²C address to `0x5A`. Connect the controller to the computer with a USB data cable for power and MIDI.

| MPR121 pin | Compatible Teensy boards |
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

## Export a fresh HEX

In Arduino IDE, open `openpipe_V26_Teensy.ino`, select the desired fingering, and select your exact board under **Tools → Board** and set **USB Type → MIDI**. Choose **Sketch → Export Compiled Binary** to generate the HEX.

[PJRC Teensy Loader guide for Mac](https://www.pjrc.com/teensy/loader_mac.html)

See [CHANGELOG.md](CHANGELOG.md) for the revision history.
