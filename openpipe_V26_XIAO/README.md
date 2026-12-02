# OpenPipe V26 for Seeed XIAO RP2040

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

Connect the MPR121 to **D4 (GPIO6)** for SDA, **D5 (GPIO7)** for SCL, **3V3** for power, and **GND**. Keep its I²C address at `0x5A` and leave IRQ unconnected. The main sketch documents the touch-pad connections for each layout.

## Build

In Arduino IDE, use the **Arduino-Pico** board package, select **Seeed XIAO RP2040**, then choose **Tools → USB Stack → Adafruit TinyUSB**. The Arduino-Pico package supplies Wire and TinyUSB. OHMI Highland is selected by default.

## Flash a compiled UF2

Hold **BOOT** while plugging the XIAO into USB. When **RPI-RP2** appears in Finder, release **BOOT** and copy the XIAO build's `.uf2` file onto the drive. The board reboots automatically.

[Seeed XIAO RP2040 guide](https://wiki.seeedstudio.com/XIAO-RP2040/) · [Arduino-Pico USB documentation](https://arduino-pico.readthedocs.io/en/latest/usb.html)

The MPR121 driver and fingering generator are adapted from the [OpenPipe Arduino library](https://github.com/openpipelabs/OpenPipeLibrary) under GPLv3 or later. See the source notices and LICENSE.

See [CHANGELOG.md](CHANGELOG.md) for the revision history.
