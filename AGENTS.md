# Release instructions

While downloads are paused, when the maintainer asks to change the firmware version, ask whether to rebuild and upload the seven firmware downloads before including them in the release. The set is five Teensy HEX files, one XIAO RP2040 UF2 and one ESP32-S3-Zero BIN. Wait for the maintainer’s confirmation before republishing the binaries or enabling the Configurator download choices.

## When firmware downloads resume

For the Waveshare ESP32-S3-Zero chanter, revisit TinyUF2 before publishing the current BIN. The preferred workflow is a one-time bootloader installation, then **Download UF2** and **Enter update mode** in Configurator over USB MIDI. The player copies the board-specific UF2 to the mounted drive and the chanter restarts.

- Check the [TinyUF2 board list](https://github.com/adafruit/tinyuf2/blob/master/supported_boards.md) for `waveshare_esp32_s3_zero`. Verify the partition layout and available space with the complete audio sample build.
- Test initial installation, software entry into UF2 mode, drag-and-drop updates, saved settings retention and USB MIDI reconnection on hardware. Document physical BOOT access and the BIN recovery procedure.
- Keep the ESP32 BIN release plan until the UF2 path is verified. Distinguish first-time installation from routine updates. Keep Teensy HEX and Teensy Loader support.

## ESP32-S3-Zero chanter BOOT button

Source 26.3.19 uses GPIO0 for configurable gestures after startup. Keep physical BOOT recovery independent of the saved actions. See [setup](openpipe_2026_ESP32_S3_Mini/README.md#boot-and-function-button) and [Waveshare’s GPIO0 example](https://docs.waveshare.com/ESP32-ESPHome-Tutorials/Extending-Config).

Before a hardware release, check the assembled switch, startup release, saved assignments, standalone and browser playback, and physical download recovery. Preserve the two 10 kΩ pots and the breath input.
