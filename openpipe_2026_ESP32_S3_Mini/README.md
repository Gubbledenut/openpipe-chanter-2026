# OpenPipe 2026 ESP32 S3 Mini

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

For the Waveshare ESP32-S3-Zero development board (Core Electronics WS-25081). Capacitive touch uses an MPR121 at I²C address `0x5A` and the shared fingering driver used by the Teensy and XIAO sketches. The ESP32 sends MIDI simultaneously over USB-C and Bluetooth Low Energy (BLE MIDI). An optional Adafruit TLV320DAC3100 breakout adds 3.5 mm headphone audio and two optional potentiometers, like the XIAO. Without the DAC, USB and BLE MIDI still work; the Configurator's computer-speaker preview remains available. The default fingering is Gaita Galega.

This sketch reports firmware **27.0.0**. Use the matching OPENPIPE2026 library and Configurator **26.2.55** or later for the function button.

## BOOT and function button

Install this sketch once using the onboard BOOT button before trying the external shortcut.

1. Disconnect power. Wire a normally open momentary switch between **10 (GPIO10)** and **GND**. With USB-C at the bottom and components facing you, count four pads down the left edge (7, 8, 9, 10). GND is second up on the right. No diode or external resistor is needed.
2. Leave `USE_GPIO10_SWITCH 1` in the sketch, even if the switch is absent. Set it to `0` to leave pin 10 unused by the sketch.
3. For uploads, hold the switch while plugging the unpowered chanter into USB. Release after two seconds. If already powered, hold the switch and tap RESET instead. The sketch checks for a continuous 500 ms hold before starting MIDI and sensors.
4. Select the new USB serial port in Arduino IDE and upload. Restart with the switch released. This uses the ESP32 ROM downloader, not a UF2 drive. To cancel, power cycle with the switch released.

If the sketch cannot start, hold onboard **B** (GPIO0), tap RESET and release B for hardware recovery. Keep B accessible. During playing, both buttons use the same assignments.

For normal playing, start with the button released. Connect by USB or BLE MIDI and expand **Function button** below Fingering. Each gesture has its own menu.

| Gesture | Default | Timing |
| --- | --- | --- |
| Single press | Drone on/off | Waits 300 ms after release for a second tap |
| Double press | Next sound bank | Start the second press within 300 ms |
| Hold | MIDI Panic | Activates once after two seconds |

Choose **Apply** to try all three assignments until restart. **Save as default** applies and stores them separately from breath and fingering settings. Button presses change the current session only.

- **Drone on/off** mutes or restores the drone at the level set by the pot or browser. The usual playing gate still applies.
- **Next / previous sound bank** cycles through the six banks on the DAC or in the connected browser when no DAC is fitted. External MIDI instruments keep their own sounds.
- **Next / previous fingering** stays within the current layout, skips the retired preset and resets local tuning. The original OHMI layout has only one fingering.
- **Touch/Breath toggle** changes activation. Leave the sensor at rest when entering Breath. **Recalibrate breath sensor** restarts baseline measurement in Breath mode when not blowing. Keep the port at rest for about 160 ms. Onset and full breath settings are preserved.
- **Transpose up / down** shifts the melody one semitone per gesture, up to an octave in either direction. The drone keeps its tuning.
- **MIDI Panic** silences playback and sends All Sound Off, sustain off, All Notes Off and Reset All Controllers on channel 1. Release T2 or stop blowing before playing again. On touch layouts without T2, change fingering.
- **MIDI CC** sends 127 then 0 about 80 ms later over USB and BLE MIDI. Choose 0–119 separately per gesture. CC2 is reserved for breath.
- **Disabled** leaves the gesture unused.

Open **Settings** for the browser audio engine and sample rate. Latency appears directly below them on supported firmware.

Select **Traverso** for board audio in firmware 26.3.11 and later. The Configurator's browser audio preview also uses the Traverso recordings, regardless of board firmware. Firmware 26.3.12 corrects the E4 sample's octave; earlier firmware only offers **Sine Wave** for board audio. Traverso samples are by Itai Weissman, [Dgtal Revival](https://www.dgtalrevival.com/), used with permission.

Use Configurator 26.2.46 or later to [adjust and save breath onset and full breath](../README.md#adjusting-breath-sensitivity). Install the matching OPENPIPE2026 library with this sketch.

## Build and upload

1. Install **esp32 by Espressif Systems** 4.0.0, **Adafruit TLV320 I2S**, **Adafruit BusIO**, and the repository's [OPENPIPE2026 library](../libraries/OPENPIPE2026).
2. In Arduino IDE, choose these **Tools** settings:

   | Setting | Value |
   | --- | --- |
   | Board | Waveshare ESP32-S3-Zero |
   | USB Mode | USB-OTG (TinyUSB) |
   | USB CDC On Boot | Disabled |
   | USB Firmware MSC On Boot | Disabled |
   | USB DFU On Boot | Disabled |
   | Upload Speed | 921600 |
   | Port | Select the ESP32's current USB port |

   Keep the other board settings at their defaults. All three USB On Boot options must be disabled: otherwise USB may start before the sketch registers MIDI, and the chanter won't appear in the Configurator.

   Open [openpipe_2026_ESP32_S3_Mini.ino](openpipe_2026_ESP32_S3_Mini.ino) and upload over USB. If needed, hold **BOOT**, tap **RESET**, release **BOOT**, then select the current programming port and retry. Close Serial Monitor before uploading.
3. Power the MPR121 and ESP32, then connect to the Configurator over USB MIDI (**OpenPipe2026**) or BLE MIDI (**OpenPipe**). Allow SysEx MIDI access when prompted. Firmware uploads use Arduino IDE and the board's bootloader.
4. To use BLE MIDI, connect to **OpenPipe** from a compatible app or instrument. On macOS, connect through **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration**, not System Settings → Bluetooth. Refresh the Configurator after pairing.

## MPR121 wiring

Connect the MPR121 to the ESP32-S3-Zero as shown. The sketch configures these I²C pins explicitly. Set the MPR121 address to `0x5A`; leave IRQ unconnected.

| MPR121 pin | ESP32-S3-Zero pin |
| --- | --- |
| SDA | GPIO8 (SDA) |
| SCL (I²C clock) | GPIO9 (SCL) |
| 3.3 V / VCC | 3V3 |
| GND / 0 V | GND |
| IRQ | Leave unconnected |

## Wiring options in the main sketch

**Existing builds** — set both `ELECTRODE_LAYOUT` and `SEPARATE_DAC_I2C` to **0** for original wiring. Both default to **1** for new builds. Disconnect power before changing connections.

The separate DAC bus uses GPIO11 SDA and GPIO12 SCL. Shared wiring uses GPIO8 and GPIO9. GPIO10 and onboard BOOT retain their upload functions and mirror SW1 during play.

| Contact | Sequential 4-hole | Sequential 7-hole | Original 4-hole | Original 7-hole |
|---|---|---|---|---|
| T1 | E0 | E0 | E9 | E9 |
| Finger 1 | E1 | E1 | E4 | E10 |
| Finger 2 | E2 | E2 | E2 | E6 |
| Finger 3 | E3 | E3 | E1 | E7 |
| Finger 4 | E4 | E4 | E5 | E4 |
| Finger 5 | — | E5 | — | E2 |
| Finger 6 | — | E6 | — | E1 |
| Finger 7 | — | E7 | — | E0 |
| T2 | — | E8 | — | E5 |

On the four-hole body select **4-hole Highland** and leave E5–E8 unconnected with sequential wiring. **OHMI Highland (7-hole)** uses T1 and fingers 1–4. Only **Single Hole Recorder** uses T2 as the [bell](../docs/fingering-charts/OpenPipe_Single_Hole_Bell.pdf). Cover T1 and 1–7 for C4, then add T2 for B3. A half-thumb fingering uses T1 open.

### Optional switches on either sequential layout

Connect each normally open switch individually to GND. The MPR121 supplies internal pull-ups. Leave unused contacts open. No diodes are needed. In Configurator 26.2.72 expand **Function button**, select the switch and apply or save before changing switches.

| Switch | Single press | Double press | Hold 2 seconds |
|---|---|---|---|
| SW1 · E9 | Drone toggle | Next bank | MIDI panic |
| SW2 · E10 | Next bank | Previous bank | Touch/Breath |
| SW3 · E11 | Next fingering | Previous fingering | Disabled |

Previously saved SW1 assignments take precedence. Configurator 26.2.73 shows a brief highlight on each press, including disabled actions. The indicators show activity only. An open switch and an unfitted one look identical.

[Waveshare board and pinout](https://docs.waveshare.com/ESP32-S3-Zero)

## Optional headphone audio

See the wiring diagram as [SVG](ESP32-S3-Audio-Pinout.svg) or [PDF](ESP32-S3-Audio-Pinout.pdf). Connect the Adafruit TLV320DAC3100 breakout as below. Its I²C address is `0x18`, on GPIO11/GPIO12 by default. Use the breakout's 3.5 mm headphone jack, not a direct connection to an ESP32 pin.

| TLV320DAC3100 | ESP32-S3-Zero |
| --- | --- |
| VIN | 5V (USB VBUS) |
| GND | GND |
| SDA | GPIO11 |
| SCL | GPIO12 |
| BCK | GPIO4 |
| WSEL | GPIO5 |
| DIN | GPIO6 |
| RST | GPIO7 |
| MCK | Leave unconnected |

Use two optional 10 kΩ linear potentiometers: connect both outer terminals to **3V3** and GND, the master-volume wiper to **GPIO1**, and the drone-level wiper to **GPIO2**. Never connect either wiper to 5V. With no pots set USE_VOLUME_POTS to 0 and leave GPIO1 and GPIO2 open. With pots fitted leave it at 1. Assigning either DAC up or down action takes over that level from its pot. Remove both actions for that level to return to the pot, first turning it down. Levels change by 5 percentage points. Save stores assignments, not levels. All grounds must be common. The DAC VIN is powered from USB 5V; the MPR121 and potentiometers use 3V3. Turn volume down before connecting headphones.

On startup the firmware checks for the DAC; if absent or setup fails, it continues with MIDI and touch. If fitted, allow about two seconds before connecting the Configurator so it can report the audio status. The headphone mix is mono on both channels; the two controls adjust master and drone levels. Sample set and tonic follow the XIAO's Configurator controls. MIDI pitches are unchanged.

## Hardware options and breath wiring

Set the numbers at the top of the main sketch before compiling. See the [wiring SVG](ESP32-S3-Audio-Pinout.svg) or [PDF](ESP32-S3-Audio-Pinout.pdf).

- `USE_DAC 1` (default) detects the TLV320DAC3100 breakout. Choose `USE_DAC 0` to skip local audio and pot reads. MIDI and browser playback remain available.
- `PRESSURE_SENSOR 2` (default) selects the 5 V XGZP6847A module, 0–5 kPa, 0.5–4.5 V. Leave pin 1 open. Pins 2 and 4 are +5 V, 3 and 6 are common ground, and 5 is OUT. Verify the module pin 1 mark before wiring.
- `PRESSURE_SENSOR 1` selects MPX5010GP. Pin 1 is OUT, 2 is ground and 3 is +5 V.

For either sensor wire **OUT → 10 kΩ → GPIO3 → 15 kΩ → GND**. Use one divider only and share ground with the board. Measure the junction before attaching it to the ADC. Expect about 0.30–2.70 V for XGZP6847A or 0.12–2.82 V for MPX5010GP. Never connect OUT directly to the ADC. GPIO3 is a strapping pin. Check startup with the divider connected.

Select Touch without a sensor. For Breath, keep the port at rest for the first 32 readings at startup or when switching modes. Switch to Touch and back to Breath to recalibrate.

In the updated Configurator choose **Touch** or **Breath** for any fingering and either layout. **Apply activation** changes the current mode; **Save activation** separately saves the applied mode for startup. With no valid saved mode, startup uses Touch. Older firmware without the Save control still resets to Touch. Breath gates all fingerings independently of the touch pads, which continue to select notes normally. In Touch mode, fingerings with a dedicated T2 ON sensor use T2 as before; 4-hole Highland uses E5 to select notes, while OHMI Highland (7-hole) has no separate ON sensor. These fingerings retain their existing touch-playing behavior rather than requiring an additional pad. Leave the sensor at rest for the initial 32 readings (about 160 ms) when entering Breath, including startup with saved Breath; an invalid baseline disables breath notes and reports a serial diagnostic. Return to Touch and select Breath again to retry. Gaita Galega is the default fingering unless a different startup fingering was saved; Gaita Galega is also the default DAC sample bank.

Breath gates MIDI notes and the optional DAC chanter and drone; MIDI CC2 carries pressure on USB and BLE. DAC volume is not pressure-controlled. On returning to Touch, CC2 is restored to full scale. On the MPX scale, provisional thresholds are 25 mV above the baseline for on, 12 mV for off and 500 mV for maximum CC2, after smoothing. The XGZP profile scales the signal by 9/16 before these comparisons. Sensitivity has been reported as low and these values have not been calibrated for every sensor or player.

The Configurator shows **7-hole chanter** or **4-hole chanter** based on the loaded fingering when no layout was saved, without changing stored settings. **Save layout** makes the selection persistent and restricts fingerings to that layout. The 7-hole chanter includes OHMI Highland (7-hole). The 4-hole chanter uses the original five-pad 4-hole Highland. Existing explicitly saved layouts remain in effect.

## Checking the I²C buses

Open Serial Monitor at 115200 baud. With I2C_DIAGNOSTICS set to 1, a report appears every two seconds. Leave the holes clear and stop blowing. The DAC starts about 1.2 seconds after touch setup.

- SDA8 and SCL9 should normally read 1 at rest. A persistent 0 suggests a line held low. Check the shared wiring and power with USB disconnected before changing connections.
- MPR121 0x5A reports the most recent touch read. Errors count failed or short reads since startup.
- DAC 0x18 reports startup status. Wire is the startup address probe result (0 means success when probed). A setup/audio failure after a successful probe can involve codec configuration or I²S.
- Send **i** with no note playing to probe a running DAC once. Look for ACK. The immediate line shows the new Wire result. probeErrors counts failed manual checks. A failed DAC stays in reset until restart. Normal reports add no I²C traffic.

Set I2C_DIAGNOSTICS to 0 to disable reporting. USB MIDI continues independently.

## Sensor calibration in Configurator

Connect by USB MIDI and open **Sensor calibration** above **Function button**. The panel reads the wiring layout from firmware 27.0.0 and shows the pads for the active fingering. E numbers are physical MPR121 electrodes. An unwired pad can still appear. Mechanical switches remain under **Function button**.

1. Leave all touch pads clear and select **Recalibrate** to restart baseline tracking. This keeps the applied thresholds.
2. Compare each pad's resting and lightly touched readings. The meter shows the drop from baseline in counts. The bar tops out at 40 and the number at 127.
3. **Try 5 / 3** temporarily sets the visible pads to touch 5, release 3. These are PicoRecorder starting values. The chanter uses hardware touch detection, so test light touches and fast lifts before saving.
4. Set touch above resting fluctuations and below the lightest reliable touch. Set release lower than touch. The allowed range is 1–127 counts with release no higher than touch.
5. **Apply** tests changes until restart. **Save as default** applies and stores the thresholds on the instrument. **Restore sensor defaults** applies 1 / 1 to all pads. Save again to keep that reset.

Settings follow physical electrodes across fingerings. Recheck them if changing between legacy and sequential wiring. Close the panel when finished to stop extra meter reads.

### Optional programmable buttons

Set `BUTTON_COUNT` in the main sketch before uploading. The default 0 hides Function button. Choose 1 for SW1, 2 for SW1–SW2 or 3 for all three. Sequential wiring uses ELE9, ELE10 and ELE11 in order, each switched to ground. Legacy wiring supports 0 or 1 only, as shown in Wiring.h. Configurator 27.0.0 or Local 27.0.0-L reads the configured count over MIDI. It cannot test which switches are physically connected. Save each button separately.
