# OpenPipe 2026 Pico 2 W

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

Firmware source **26.3.15** for Raspberry Pi Pico 2 W. It provides MPR121
touch input, USB MIDI, Bluetooth MIDI and optional TLV320DAC3100 headphone
audio. The Gaita Galega preset uses the shared B4–C8 fingering map.

## Shared library

Install this repository's [`OPENPIPE2026`](../libraries/OPENPIPE2026) library
in your Arduino sketchbook's `libraries` directory. Do not copy a board-local
`Fingerings.h` or `OpenPipeConfig` implementation into the sketch; this sketch
uses the common library.

## Build and upload

1. Install Raspberry Pi Pico/RP2040/RP2350 by Earle Philhower, version 6.5.0.
2. Install Adafruit TLV320 I2S 1.0.1, Adafruit BusIO 1.17.4 and Adafruit
   TinyUSB Library 3.8.1 through Library Manager.
3. Open `openpipe_2026_Pico_2W.ino` in Arduino IDE. Select **Raspberry Pi Pico
   2W**, **Adafruit TinyUSB** for USB Stack, **IPv4 + Bluetooth** for
   IP/Bluetooth Stack, and **Default (UF2)** for Upload Method.
4. Connect with a USB data cable. For the first upload, hold BOOTSEL while
   reconnecting the board, then release it. Select **UF2 Board** as the port
   and click **Upload**. Later uploads may reset the board automatically.

The public Configurator recognizes this board over USB or BLE MIDI. No
precompiled firmware download is published; compile and upload this sketch.
Board-level USB, BLE and optional-audio behavior still needs physical
validation.

See [Pico 2 W wiring](Pico-2W-wiring.svg) before connecting the MPR121 or
optional DAC. Use 3.3 V logic and a shared ground.
