# OpenPipe Pico 2W

OpenPipe chanter firmware **26.3.18** for Raspberry Pi Pico 2 W. Open [pico2w_openpipe_wifi.ino](pico2w_openpipe_wifi.ino) with its companion files. This build uses the OpenPipe electrode map, presets and playing gate. Audio plays in a browser. No DAC, display, SD card or separate filesystem upload is required.

Use Configurator 26.2.46 or later to [adjust and save breath onset and full breath](../README.md#adjusting-breath-sensitivity). Install the matching OPENPIPE2026 library with this sketch.

## Build and wire

1. Install the [OPENPIPE2026 library from this revision](../libraries/OPENPIPE2026) in the Arduino sketchbook libraries folder. Earlier copies lack the new wireless board ID. Install Control Surface by Pieter P and WebSockets by Markus Sattler (tested with 2.7.2).
2. Use Arduino-Pico by Earle Philhower (tested with 6.5.0). Choose **Raspberry Pi Pico 2 W**, **Adafruit TinyUSB** and **IPv4 + Bluetooth**. Keep the Bluetooth stack enabled at compile time even for USB-only operation.
3. Follow [Wiring.h](Wiring.h). The MPR121 uses address 0x5A, SDA GP4 and SCL GP5 at 3.3 V. For standard Gaita Galega, E5 is the right thumb ON contact in Touch mode. See the separate OHMI electrode map for one-hand layouts.
4. Set PRESSURE_SENSOR to **2** for the 5 V XGZP6847A 0–5 kPa module (default) or **1** for MPX5010GP. Both use a 10 kΩ series resistor from OUT to GP26 and 15 kΩ from GP26 to AGND. Use Touch if the sensor is absent. Leave the sensor at rest during startup and when selecting Breath.
5. Upload by USB. New settings start with Gaita Galega, Touch and all connections. USB configuration remains available without the MPR121. Connect the sensor for playing.

## Select a connection

Use [OpenPipe Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) **26.2.41** or later. Allow MIDI and SysEx access in desktop Chrome or Edge, click **Connect MIDI** and choose the OpenPipe Pico 2W port. The transport appears beside the firmware version.

- **USB MIDI** stays enabled in every mode. Open **Wireless** to view the device-specific Wi-Fi password. Only USB returns the password.
- **Wi-Fi** works without internet or Web MIDI. Join **OpenPipe Pico 2W**, stay connected if prompted about internet access and open **http://192.168.4.1/**. The page connects automatically. Tap the speaker to play and keep the page visible. Reload after a disconnect. Anyone with network access can change settings, so keep the key private.
- **Offline Bluetooth MIDI** uses the published Configurator. Visit it online first, wait for **Offline ready** and bookmark or install it. On Mac, connect **OpenPipe Pico 2W BLE MIDI** in Audio MIDI Setup under MIDI Studio. Open Configurator in the same browser profile, connect MIDI, select the BLE port and enable the speaker. Browser and OS MIDI support are required.

Use **Wireless** over USB or on the chanter page to save All connections, USB + Wi-Fi, USB + Bluetooth or USB only. Power cycle once after a change. All connections keeps both radios available with USB. Enable just one browser speaker to avoid doubled sound. Use one configuration window at a time. Reconnect other windows to refresh settings.

## Playing

The six browser banks are Great Highland Bagpipe, Gaita Galega, Gaita Asturiana, Uilleann Pipes, Säckpipa and Traverso. Choose the sound separately from the fingering. Master and drone levels, bank, tonic and drone tuning apply to browser playback. External MIDI uses channel 1, breath CC2 and the original fingering pitches.

Use the save buttons for layout, startup fingering and Touch or Breath. Latency starts at 64 sample equivalents with a 30 ms transition hold. It controls fingering stability. Wireless and browser delays are additional. Compare with USB MIDI using the same speakers before choosing a wireless mode.

## Maintaining the embedded page

The checked-in WebAssets.h contains compressed local assets generated from the Configurator, charts and sample data. After editing them run `python3 pico2w_openpipe_wifi/extras/embed.py` from the repository root before rebuilding. The Wi-Fi adapter in extras/wifi.js is only loaded by the chanter. Published Configurator uses the browser MIDI API.

Original OpenPipe code and samples by Xulio Coira / OpenPipe Labs. Traverso recordings by Itai Weissman of Dgtal Revival, used with permission. See [project credits](../README.md), [library licence](../libraries/OPENPIPE2026/LICENSE) and [sample credits](../samples/README.md).
