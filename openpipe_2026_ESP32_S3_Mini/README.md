# OpenPipe 2026 ESP32 S3 Mini

For the Waveshare ESP32-S3-Zero development board (Core Electronics WS-25081). The onboard USB-C port supplies power and carries USB MIDI. The default fingering is Gaita Galega. To choose a different compile-time default, comment out that line in the sketch’s fingering selector and uncomment one of the listed presets. The Configurator can apply and save a different fingering and adjust the sample bank and local tonic when the DAC is fitted.

## Build and upload

1. Install the **esp32 by Espressif Systems** Arduino board package and the repository's [OPENPIPE2026 library](../libraries/OPENPIPE2026). This sketch targets Arduino-ESP32 4.0.0.
2. Install **Adafruit TLV320 I2S** and its **Adafruit BusIO** dependency. The same firmware works with either hardware setup. The DAC is optional and is detected when the chanter powers up.
3. Select **Waveshare ESP32-S3-Zero** and **USB Mode → USB-OTG (TinyUSB)** and **USB CDC On Boot → Disabled**, so the sketch sets the product name before USB starts. Open [openpipe_2026_ESP32_S3_Mini.ino](openpipe_2026_ESP32_S3_Mini.ino) and upload over USB. If needed, hold **BOOT**, tap **RESET**, release **BOOT**, then select the programming port and retry.
4. Power up with all touch contacts released so the firmware can measure their baselines. In the Configurator, choose **OpenPipe2026**. Firmware uploads use Arduino IDE and the board's bootloader.

## Direct touch wiring

| Chanter contact | Waveshare pad | OHMI uses it as |
| --- | --- | --- |
| T1 upper thumb | GP1 | |
| T2 lower thumb | GP2 | Rear thumb |
| Front hole 1 | GP4 | |
| Front hole 2 | GP5 | |
| Front hole 3 | GP6 | |
| Front hole 4 | GP7 | Finger 1 |
| Front hole 5 | GP8 | Finger 2 |
| Front hole 6 | GP9 | Finger 3 |
| Front hole 7 | GP10 | Finger 4 |

Use an isolated brass contact at each hole. Fit all nine for standard fingerings, or fit T2 and holes 4–7 for OHMI Highland. Keep the bottom contact on a short flexible lead for rotation. The initial touch and release thresholds are in the sketch and may need adjustment for the final electrodes and enclosure.

## Optional Adafruit TLV320DAC3100

| DAC breakout pin | Waveshare pad |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | GP11 |
| SCL | GP12 |
| BCK | GP15 |
| WSEL | GP16 |
| DIN | GP17 |
| RST | GP18 |
| MCK | Leave open |

GP15 and GP16 are inner pads. GP17 and GP18 are on the reverse side. Use the DAC breakout's onboard 3.5 mm headphone socket. The DAC is detected at startup. With it fitted, USB MIDI and headphone audio run together. The six embedded OpenPipe banks start with Great Highland Bagpipe.

## Optional headphone controls

Fit two 10 kΩ linear pots (B10K). Connect each pot’s outer lugs to **3V3** and **GND**.

| Control | Centre wiper |
| --- | --- |
| Master headphone volume | GP13 |
| Drone level | GP14 (inner pad) |

The pots are enabled by default. For headphone audio without pots, set `USE_AUDIO_POTS` to `false` before uploading to use the fixed audio levels. A MIDI-only setup can leave the pot inputs unconnected.

[A4 wiring diagram](ESP32-S3-Mini-Audio-Pinout.svg) · [Waveshare board and pinout](https://docs.waveshare.com/ESP32-S3-Zero) · [Adafruit DAC pinout](https://learn.adafruit.com/adafruit-tlv320dac3100-i2s-dac/pinouts)
