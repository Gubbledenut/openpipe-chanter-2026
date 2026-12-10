# OpenPipe 2026 ESP32 S3 Mini

For the Waveshare ESP32-S3-Zero development board (Core Electronics WS-25081). Capacitive touch uses an MPR121 at I²C address `0x5A` and the shared fingering driver used by the Teensy and XIAO sketches, so electrode assignments and fingering behavior are consistent across all three boards. The ESP32 sends MIDI simultaneously over USB-C and Bluetooth Low Energy (BLE MIDI). The Configurator supports either connection; USB remains available while BLE is connected to an instrument. No DAC or local audio is used. The Configurator's speaker preview plays through the computer's browser audio, independent of the board. The default fingering is Gaita Galega. To choose a different compile-time default, comment out that line in the sketch’s fingering selector and uncomment one of the listed presets.

This ESP32-S3 MIDI sketch reports firmware **26.3.7**; the published ESP32 MIDI-only download is version 26.3.7.

## Build and upload

1. Install the **esp32 by Espressif Systems** Arduino board package and the repository's [OPENPIPE2026 library](../libraries/OPENPIPE2026). This sketch targets Arduino-ESP32 4.0.0.
2. Select **Waveshare ESP32-S3-Zero** and **USB Mode → USB-OTG (TinyUSB)** and **USB CDC On Boot → Disabled**, so the sketch sets the product name before USB starts. Open [openpipe_2026_ESP32_S3_Mini.ino](openpipe_2026_ESP32_S3_Mini.ino) and upload over USB. If needed, hold **BOOT**, tap **RESET**, release **BOOT**, then select the programming port and retry.
3. Power the MPR121 and ESP32, then connect to the Configurator over USB MIDI (**OpenPipe2026**) or BLE MIDI (**OpenPipe**). On macOS, pair BLE MIDI through **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration**, not System Settings → Bluetooth; refresh the Configurator after pairing. BLE MIDI Configurator support is ESP32-only. Firmware uploads use Arduino IDE and the board's bootloader.
4. The board keeps USB-C MIDI and BLE MIDI available simultaneously. Choose **OpenPipe2026** or **OpenPipe** in the Configurator and allow SysEx MIDI access when prompted.

## MPR121 wiring

Connect the MPR121 to the ESP32-S3-Zero as shown. The sketch configures these I²C pins explicitly. Set the MPR121 address to `0x5A`; leave IRQ unconnected.

| MPR121 pin | ESP32-S3-Zero pin |
| --- | --- |
| SDA | GPIO8 (SDA) |
| SCL (I²C clock) | GPIO9 (SCL) |
| 3.3 V / VCC | 3V3 |
| GND / 0 V | GND |
| IRQ | Leave unconnected |

| Chanter contact | MPR121 electrode | OHMI Highland |
| --- | --- | --- |
| Left thumb (rear) | E9 | Rear thumb |
| Left finger 1 | E10 | — |
| Left finger 2 | E6 | — |
| Left finger 3 | E7 | — |
| Right finger 1 | E4 | Finger 1 |
| Right thumb | E5 | ON switch |
| Right finger 2 | E2 | Finger 2 |
| Right finger 3 | E1 | Finger 3 |
| Right finger 4 | E0 | Finger 4 |

Use the same brass contacts and electrode assignments as the Teensy and XIAO. Standard fingerings use all nine contacts. The original OHMI Highland keeps its five-pad mapping, with E5 as finger 4. **OHMI Highland (7-hole)** uses T1 and front holes 1–4 (E9, E4, E2, E1 and E0); E5 is unused by this profile. E5 remains the ON switch for presets that require one.

[Waveshare board and pinout](https://docs.waveshare.com/ESP32-S3-Zero)
