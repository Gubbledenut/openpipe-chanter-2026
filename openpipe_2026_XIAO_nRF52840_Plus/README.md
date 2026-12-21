# OpenPipe 2026 XIAO nRF52840 Plus

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

Firmware source **26.3.15** for Seeed XIAO nRF52840 Plus. It provides MPR121
touch input, USB MIDI and Bluetooth MIDI. This board is MIDI-only; audio is
provided by the connected computer or instrument.

## Shared library

Install this repository's [`OPENPIPE2026`](../libraries/OPENPIPE2026) library
in your Arduino sketchbook's `libraries` directory. The sketch uses its
shared fingering table, MPR121 driver and Configurator implementation.

## Build and upload

1. Install Seeed nRF52 Boards 1.1.13. Select **Seeed XIAO nRF52840 Plus** and
   **S140 7.3.0** under Tools > SoftDevice.
2. Install Adafruit TinyUSB Library 3.8.1 through Library Manager. The Seeed
   board package supplies Bluefruit and the internal filesystem.
3. Open `openpipe_2026_XIAO_nRF52840_Plus.ino`, connect the board with a USB
   data cable, select its serial port and click **Upload**.
4. If the port does not appear or upload fails, press RESET twice quickly to
   enter bootloader mode, then select the bootloader port and upload again.

The public Configurator recognizes this board over USB or BLE MIDI. On macOS,
pair BLE MIDI through **Audio MIDI Setup → Window → Show MIDI Studio →
Bluetooth Configuration**. No precompiled firmware download is published;
compile and upload this sketch. Board-level USB, BLE and storage behavior
still needs physical validation.

See [XIAO nRF52840 Plus wiring](XIAO-nRF52840-Plus-MIDI-wiring.svg) before
connecting the MPR121. Use 3.3 V logic and a shared ground.
