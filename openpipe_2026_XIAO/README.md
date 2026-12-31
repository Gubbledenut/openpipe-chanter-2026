# OpenPipe 2026 XIAO

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

The sketches share the local [OPENPIPE2026 Arduino library](../libraries/OPENPIPE2026). Arduino IDE loads it via the OPENPIPE2026 link in the sketchbook libraries folder. On another computer, install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPE2026/fingerings.py` before compiling.

USB MIDI and standalone stereo headphone playback from the same fingering events. USB-C powers the XIAO from a computer or a power bank. The local headphone mix does not require a connected MIDI host.

USB MIDI runs with an MPR121 on the XIAO RP2040. The TLV320DAC3100 module is optional. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

Use Configurator 26.2.46 or later to [adjust and save breath onset and full breath](../README.md#adjusting-breath-sensitivity). Install the matching OPENPIPE2026 library with this sketch.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-2026-configurator) to choose a fingering over USB. With local audio enabled, it shows the installed Highland sound.

**Defaults:** Gaita Galega fingering and Great Highland Bagpipe samples.

See the wiring options below before connecting any switches.

Source version **27.0.0** supports optional XGZP6847A or MPX5010GP breath activation alongside USB MIDI and touch input. Local audio is optional. D0 and D1 are unused. See the [wiring SVG](XIAO-Audio-Pinout.svg) for the connections. Bluetooth MIDI is available on the ESP32 sketch only.

## Wiring pinout

### MPR121 to controller

Set the MPR121 I²C address to `0x5A`. Connect the controller to the computer with a USB data cable for power and MIDI.

| MPR121 pin | XIAO RP2040 |
| --- | --- |
| SDA | D4 (GPIO6) |
| SCL | D5 (GPIO7) |
| 3.3 V power input | 3.3 V |
| GND | GND |
| IRQ | Leave unconnected |

See the [fingering charts](../README.md#fingering-charts) for note patterns.

## Wiring options in the main sketch

**Existing builds** — set both `ELECTRODE_LAYOUT` and `SEPARATE_DAC_I2C` to **0** for original wiring. Both default to **1** for new builds. Disconnect power before changing connections.

**Remove any D10 switch before using split DAC wiring.** D10 becomes an output for DAC reset. Move DAC SDA to D9, SCL to D3 and RST to D10. With shared wiring use D4, D5 and D9 respectively. With legacy electrodes SW1 uses ELE11 for split audio and D10 otherwise. With sequential electrodes always use ELE9 for SW1.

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
| SW2 · E10 | DAC master down | DAC master up | Touch/Breath |
| SW3 · E11 | DAC drone down | DAC drone up | Disabled |

Previously saved switch assignments take precedence. Configurator 26.2.73 shows a brief highlight on each press, including disabled actions. The indicators show activity only. An open switch and an unfitted one look identical.

### Headphone audio board

Power the Adafruit DAC breakout’s VIN from the XIAO **5V (USB VBUS)** pin. Keep the **MPR121 on 3V3** and join all grounds. Use D9 and D3 for DAC control by default. All signal lines use 3.3 V logic. Plug headphones into the DAC’s 3.5 mm jack. The current firmware disables the speaker output. [Wiring diagram](XIAO-Audio-Pinout.svg)

| TLV320DAC3100 pin | XIAO RP2040 |
| --- | --- |
| VIN | 5V (USB VBUS) |
| GND | GND |
| SDA | D9 (GPIO4) |
| SCL | D3 (GPIO29) |
| BCK | D6 (GPIO0) |
| WSEL | D7 (GPIO1) |
| DIN | D8 (GPIO2) |
| RST | D10 (GPIO3) |
| MCK | Leave unconnected |

After plugging in USB, allow about two seconds for the DAC to start before connecting in the Configurator. If you connect during startup, reconnect once to refresh the audio-module status.

### Optional local-audio controls

Leave D0 and D1 disconnected. The XIAO no longer reads volume pots. With USE_DAC 1, SW2 controls master volume and SW3 controls drone level. A tap lowers the level by 5 percentage points. Double-tap within 300 ms to raise it by 5. The two-second holds remain programmable. Drone mute preserves its level.

Master starts at 30% and drone at 35% on each power-up. Save as default stores the assignments only. Check the live levels in Configurator before putting on headphones. These controls affect only the onboard audio. With USE_DAC 0, the factory tap/double-tap choices are next/previous bank on SW2 and next/previous fingering on SW3.

### Hardware options and breath wiring

Set the numbers at the top of the main sketch before compiling. See the [wiring SVG](XIAO-Audio-Pinout.svg) or [PDF](XIAO-Audio-Pinout.pdf).

- `USE_DAC 1` (default) detects the TLV320DAC3100 breakout. Choose `USE_DAC 0` to skip local audio. MIDI and browser playback remain available.
- `PRESSURE_SENSOR 2` (default) selects the 5 V XGZP6847A module, 0–5 kPa, 0.5–4.5 V. Leave pin 1 open. Pins 2 and 4 are +5 V, 3 and 6 are common ground, and 5 is OUT. Verify the module pin 1 mark before wiring.
- `PRESSURE_SENSOR 1` selects MPX5010GP. Pin 1 is OUT, 2 is ground and 3 is +5 V.

For either sensor wire **OUT → 10 kΩ → D2 (GPIO28 / ADC2) → 15 kΩ → GND**. Use one divider only and share ground with the board. Measure the junction before attaching it to the ADC. Expect about 0.30–2.70 V for XGZP6847A or 0.12–2.82 V for MPX5010GP. Never connect OUT directly to the ADC.

Select Touch without a sensor. For Breath, keep the port at rest for the first 32 readings at startup or when switching modes. Switch to Touch and back to Breath to recalibrate.

## Wiring and controls

Open [XIAO Audio pinout](XIAO-Audio-Pinout.svg) for the DAC and optional switches. The headphone mix is mono on both channels.

In presets with an ON pad, T2 gates the drone and chanter. In either OHMI preset, a valid fingering starts the drone, which continues for up to 120 ms after the last valid fingering before fading. The four-hole preset has no separate ON pad.

## Build and upload

Use Arduino-Pico, select **Seeed XIAO RP2040**, set **Tools → USB Stack → Adafruit TinyUSB**, and set **Tools → CPU Speed → 133 MHz**. Install **Adafruit TLV320 I2S** and **Adafruit BusIO** through Arduino Library Manager. Arduino-Pico supplies I²S, Wire and TinyUSB. This build uses Arduino-Pico 6.4.0 and Adafruit TLV320 I2S 1.0.1.

For the first Arduino upload, hold **BOOT** while connecting USB and select **UF2 Board** under **Tools → Port**. Subsequent Arduino uploads can use the board's USB serial port. To use the compiled UF2, hold BOOT while connecting USB and copy the file onto **RPI-RP2** in Finder. The board restarts automatically.

## Samples

All audio banks are embedded in the sketch, with Great Highland Bagpipe as the default. The sketch builds with those samples from a fresh checkout and runs in MIDI mode if the audio hardware is absent. The [configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) offers the published firmware for this board.

## Säckpipa and Uilleann fingerings

Both use the seven front pads and T1 and the separate right-thumb ON pad.
Säckpipa plays D4–E5 with an A tonic. Uilleann Pipes plays D4–D6 with a D tonic.
For Uilleann Pipes, cover the rear thumb for the first octave and lift it for the second.
The top D6 uses the separate pattern shown in the chart.

- [Säckpipa SVG](../docs/fingering-charts/Sackpipa_fingering.svg) and [PDF](../docs/fingering-charts/Sackpipa_fingering.pdf)
- [Uilleann Pipes SVG](../docs/fingering-charts/Uilleann_Pipes_fingering.svg) and [PDF](../docs/fingering-charts/Uilleann_Pipes_fingering.pdf)

## Audio banks

### Bagpipe sound banks

**Great Highland Bagpipe** is the startup sound. Choose a different bank under **Local audio** in the Configurator. The sound bank changes the tone, while the selected fingering determines which notes you can play.

| Sound bank | Instrument | Chanter sample range | Reference tonic | Drone source |
|---|---|---|---|---|
| Great Highland Bagpipe | Scottish Highland pipes | G4–A5 | A4, the Highland low A | A4 chanter loop |
| Gaita Galega | Galician bagpipe from northwestern Spain | B4–C8 | C5 | C3 drone loop |
| Gaita Asturiana | Asturian bagpipe from northern Spain | B4–G6 | C5 | C3 drone loop |
| Uilleann Pipes | Irish bellows-blown pipes | E4–C6 | D4 | Low D4 loop |
| Säckpipa | Swedish bagpipe | D4–F5 | A4 | A2 drone loop |

The ranges show the lowest and highest **embedded chanter samples**. The firmware pitch-shifts the nearest available sample to play the requested note. The **sounding drone** sounds two octaves below the active tonic, so A4 gives A2, C5 gives C3, and G5 gives G3. Use the drone pot to set its level or turn it off.

Select **Traverso** for board audio in firmware 26.3.11 and later. The Configurator's browser audio preview also uses the Traverso recordings, regardless of board firmware. Firmware 26.3.12 corrects the E4 sample's octave; earlier firmware only offers **Sine Wave** for board audio. Traverso samples are by Itai Weissman, [Dgtal Revival](https://www.dgtalrevival.com/), used with permission.

Switching banks applies immediately and lasts until restart. See the waveform source notice in `OpenPipeSamples.cpp`.

**Chanter tonic** is next to the sample set in the web Configurator. Choose a
MIDI note from C4 through B5. The local chanter transposes to that tonic
and the drone sounds two octaves below the selected tonic. USB MIDI pitches stay
the same. The audio tonic resets to the fingering’s tonic on restart.

## Checking touch and DAC wiring

Set `I2C_DIAGNOSTICS 1` in the main sketch and open Serial Monitor at **115200 baud**. Wait for DAC startup. Read the report every two seconds, first with the holes clear and then while holding several pads.

- SDA (D4, GPIO6) and SCL (D5, GPIO7) normally read 1 at rest. A persistent 0 suggests a held line. Disconnect power before changing wiring.
- **MPR121 0x5A ready** means the last two-byte read succeeded. **read failed** means the register write or read failed. Errors accumulate until restart. A zero mask during a failed read does not establish whether the holes are covered.
- **touch=0x000** with successful reads means no mapped pads are registering. The mask should change as you cover holes, even without a sounding note.
- **DAC 0x18** shows the startup result. Wire=2 means no address acknowledgement. Wire=0 after a probe means the address responded. Setup can still fail later. Off and starting have no probe result.
- The XIAO releases DAC reset and waits 100 ms before each of up to five attempts. The periodic report shows **tries**. If all attempts fail, it scans the separate DAC bus before holding the DAC in reset.
- Stop playing and send **i** to check the MPR121 and restart the DAC, even if the previous attempt failed. This briefly interrupts working headphone audio. Wait for the next full report. The scan runs only on the separate bus, D9 SDA and D3 SCL. Legacy shared wiring skips the scan.
- **scan=0x18** means the codec address responded during the scan. **scan=none** means no address responded. **scan=bus low** means at least one line was low. **scan=not run** is normal on a successful automatic start. Look for **DAC 0x18 started** to confirm setup.


Set `I2C_DIAGNOSTICS 0` to disable reports. Close Serial Monitor before uploading.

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
