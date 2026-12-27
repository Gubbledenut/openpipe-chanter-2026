# Release instructions

While downloads are paused, when the maintainer asks to change the firmware version, ask whether to rebuild and upload the seven firmware downloads before including them in the release. The set is five Teensy HEX files, one XIAO RP2040 UF2 and one ESP32-S3-Zero BIN. Wait for the maintainer’s confirmation before republishing the binaries or enabling the Configurator download choices.

## When firmware downloads resume

For the Waveshare ESP32-S3-Zero chanter, revisit TinyUF2 before publishing the current BIN. The preferred workflow is a one-time bootloader installation, then **Download UF2** and **Enter update mode** in Configurator over USB MIDI. The player copies the board-specific UF2 to the mounted drive and the chanter restarts.

- Check the [TinyUF2 board list](https://github.com/adafruit/tinyuf2/blob/master/supported_boards.md) for `waveshare_esp32_s3_zero`. Verify the partition layout and available space with the complete audio sample build.
- Test initial installation, software entry into UF2 mode, drag-and-drop updates, saved settings retention and USB MIDI reconnection on hardware. Document physical BOOT access and the BIN recovery procedure.
- Keep the ESP32 BIN release plan until the UF2 path is verified. Distinguish first-time installation from routine updates. Keep Teensy HEX and Teensy Loader support.

## Future consideration — ESP32-S3-Zero chanter BOOT button

Consider a normally open momentary switch wired in parallel with the onboard BOOT button (GPIO0 to GND). Holding it during power-up or reset enters the ESP32 ROM download mode for installation or recovery. Keep this hardware path independent of any TinyUF2 workflow and software assignments. See [Waveshare’s GPIO0 example](https://docs.waveshare.com/ESP32-ESPHome-Tutorials/Extending-Config).

After normal startup, consider a collapsible **Function button** panel in Configurator for compatible chanters. Proposed defaults are a single press to toggle the drone, a double press for the next sound bank and a two-second hold for MIDI Panic. Other possible assignments include previous bank, next or previous fingering, Touch/Breath toggle, transpose up or down, MIDI CC, breath recalibration and Disabled.

If implemented, debounce the switch, wait for release after startup and ensure each gesture fires only its assigned action. Verify saved assignments, standalone operation, browser playback and hardware recovery with the instrument assembled. These playing functions are proposals only.
