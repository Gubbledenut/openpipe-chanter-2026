# OpenPipe 2026 XIAO

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

The sketches share the local [OPENPIPE2026 Arduino library](../libraries/OPENPIPE2026). Arduino IDE loads it via the OPENPIPE2026 link in the sketchbook libraries folder. On another computer, install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPE2026/fingerings.py` before compiling.

USB MIDI and standalone stereo headphone playback from the same fingering events. USB-C powers the XIAO from a computer or a power bank. The local headphone mix does not require a connected MIDI host.

USB MIDI runs with an MPR121 on the XIAO RP2040. The TLV320DAC3100 module is optional. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

Use Configurator 26.2.46 or later to [adjust and save breath onset and full breath](../README.md#adjusting-breath-sensitivity). Install the matching OPENPIPE2026 library with this sketch.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-2026-configurator) to choose a fingering over USB. With local audio enabled, it shows the installed Highland sound.

**Defaults:** Gaita Galega fingering and Great Highland Bagpipe samples.

Optional normally open momentary switch between D10 (GPIO3) and GND. The internal pull-up needs no external resistor. Tap to toggle the drone, double-tap for the next bank or hold for 2 seconds for MIDI panic. Assign gestures in Configurator 26.2.63 or Local Configurator 1.4.1-L. A switch held at startup must be released before use. Uploading is unchanged.

Source version **26.3.21** supports optional XGZP6847A or MPX5010GP breath activation alongside USB MIDI and touch input. Local audio and its pots remain optional. See the [wiring SVG](XIAO-Audio-Pinout.svg) for the connections. Bluetooth MIDI is available on the ESP32 sketch only.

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

### One-hand touch pads

For 4-hole Highland, E5 selects notes.
The separate **OHMI Highland (7-hole)** preset instead uses T1 and holes 1–4 (E9, E10, E6, E7, E4); E5 is unused.

| Touch pad | MPR121 electrode | Wire colour |
| --- | --- | --- |
| Rear thumb | E9 | Blue |
| Finger 1 (top front) | E4 | Yellow |
| Finger 2 | E2 | Orange |
| Finger 3 | E1 | Red |
| Finger 4 (bottom) | E5 | Green |

### 7-hole chanter touch pads

For Gaita Galega, Gaita Asturiana and Great Highland Bagpipe.

| Touch pad | MPR121 electrode | Wire colour |
| --- | --- | --- |
| Left thumb (rear) | E9 | Grey |
| Left finger 1 | E10 | White |
| Left finger 2 | E6 | Violet |
| Left finger 3 | E7 | Blue |
| Right finger 1 | E4 | Yellow |
| Right thumb (ON) | E5 | Green |
| Right finger 2 | E2 | Orange |
| Right finger 3 | E1 | Red |
| Right finger 4 | E0 | Brown |

### Headphone audio board

Power the Adafruit DAC breakout’s VIN from the XIAO **5V (USB VBUS)** pin. Keep the **MPR121 and both pots on 3V3** and join all grounds. Wire D4 (SDA) to both boards’ SDA pins and D5 (SCL) to both boards’ SCL pins in parallel. All signal lines use 3.3 V logic. Plug headphones into the DAC’s 3.5 mm jack. The current firmware disables the speaker output. [A4 wiring diagram](XIAO-Audio-Pinout.svg)

| TLV320DAC3100 pin | XIAO RP2040 |
| --- | --- |
| VIN | 5V (USB VBUS) |
| GND | GND |
| SDA | D4 (GPIO6) |
| SCL | D5 (GPIO7) |
| BCK | D6 (GPIO0) |
| WSEL | D7 (GPIO1) |
| DIN | D8 (GPIO2) |
| RST | D9 (GPIO4) |
| MCK | Leave unconnected |

After plugging in USB, allow about two seconds for the DAC to start before connecting in the Configurator. If you connect during startup, reconnect once to refresh the audio-module status.

### Optional local-audio controls

For adjustable headphone audio, fit two 10 kΩ linear potentiometers.

| Pot | Centre wiper | Outer terminals |
| --- | --- | --- |
| Master volume | D0 (GPIO26) | 3V3 and GND |
| Drone level | D1 (GPIO27) | 3V3 and GND |

If you fit the DAC without pots, tie D0 to 3V3 and D1 to GND.

### Hardware options and breath wiring

Set the numbers at the top of the main sketch before compiling. See the [wiring SVG](XIAO-Audio-Pinout.svg) or [PDF](XIAO-Audio-Pinout.pdf).

- `USE_DAC 1` (default) detects the TLV320DAC3100 breakout. Choose `USE_DAC 0` to skip local audio and pot reads. MIDI and browser playback remain available.
- `PRESSURE_SENSOR 2` (default) selects the 5 V XGZP6847A module, 0–5 kPa, 0.5–4.5 V. Leave pin 1 open. Pins 2 and 4 are +5 V, 3 and 6 are common ground, and 5 is OUT. Verify the module pin 1 mark before wiring.
- `PRESSURE_SENSOR 1` selects MPX5010GP. Pin 1 is OUT, 2 is ground and 3 is +5 V.

For either sensor wire **OUT → 10 kΩ → D2 (GPIO28 / ADC2) → 15 kΩ → GND**. Use one divider only and share ground with the board. Measure the junction before attaching it to the ADC. Expect about 0.30–2.70 V for XGZP6847A or 0.12–2.82 V for MPX5010GP. Never connect OUT directly to the ADC.

Select Touch without a sensor. For Breath, keep the port at rest for the first 32 readings at startup or when switching modes. Switch to Touch and back to Breath to recalibrate.

## Wiring and controls

Open [XIAO Audio pinout](XIAO-Audio-Pinout.svg) for the XIAO, MPR121, TLV320DAC3100 and two B10K linear potentiometers. Use the DAC breakout's 3.5 mm jack. Turn the master knob down before the first test. The mix is mono on both channels. The second knob controls drone level.

In the legacy presets, the E5 ON pad gates the drone and chanter. In either OHMI preset, a valid fingering starts the drone, which continues for up to 120 ms after the last valid fingering before fading. E5 is finger 4 only in the original five-pad preset.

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
