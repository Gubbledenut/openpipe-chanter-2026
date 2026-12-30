# OpenPipe 2026 Teensy

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

Local Teensy 4.0 and 4.1 version with simultaneous USB MIDI and standalone headphone playback. It uses the shared OPENPIPE2026 MPR121 driver and fingering tables.

USB MIDI runs on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Local audio is optional on Teensy 4.0 and 4.1 with a Rev D or D2 shield. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

Use Configurator 26.2.46 or later to [adjust and save breath onset and full breath](../README.md#adjusting-breath-sensitivity). Install the matching OPENPIPE2026 library with this sketch.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-2026-configurator) to choose a fingering over USB. With local audio enabled, it shows the installed Highland sound.

**Defaults:** 4-hole Highland (A tonic) fingering and Great Highland Bagpipe samples.

Source version **26.3.22** supports optional XGZP6847A or MPX5010GP breath activation alongside USB MIDI and touch input. Local audio and its pots remain optional. See the [wiring SVG](Teensy-Audio-Pinout.svg) for the connections. Bluetooth MIDI is available on the ESP32 sketch only.

## Wiring pinout

### MPR121 to controller

Set the MPR121 I²C address to `0x5A`. Connect the controller to the computer with a USB data cable for power and MIDI.

| MPR121 pin | Teensy 4.0 or 4.1 |
| --- | --- |
| SDA | 18 (A4) |
| SCL | 19 (A5) |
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

The socketed Rev D/D2 adapter connects through its headers. Use this table if wiring the adapter separately. Plug headphones into the adapter’s 3.5 mm socket. [A4 wiring diagram](Teensy-Audio-Pinout.svg)

| Audio Adapter pin | Teensy 4.0 or 4.1 |
| --- | --- |
| DIN | 7 |
| LRCLK | 20 |
| BCLK | 21 |
| MCLK | 23 |
| SDA | 18 (A4) |
| SCL | 19 (A5) |
| 3.3 V | 3.3 V |
| GND | GND |

### Optional local-audio controls

For adjustable headphone audio, fit two 10 kΩ linear potentiometers.

| Pot | Centre wiper | Outer terminals |
| --- | --- | --- |
| Master volume | A0 (pin 14) | 3.3 V and GND |
| Drone level | A1 (pin 15) | 3.3 V and GND |

### Hardware options and breath wiring

Set the numbers at the top of the main sketch before compiling. See the [wiring SVG](Teensy-Audio-Pinout.svg) or [PDF](Teensy-Audio-Pinout.pdf).

- `USE_DAC 1` (default) detects the SGTL5000 shield on Teensy 4.0 and 4.1. LC, 3.5 and 3.6 always use MIDI only. Choose `USE_DAC 0` to skip local audio and pot reads. MIDI and browser playback remain available.
- `PRESSURE_SENSOR 2` (default) selects the 5 V XGZP6847A module, 0–5 kPa, 0.5–4.5 V. Leave pin 1 open. Pins 2 and 4 are +5 V, 3 and 6 are common ground, and 5 is OUT. Verify the module pin 1 mark before wiring.
- `PRESSURE_SENSOR 1` selects MPX5010GP. Pin 1 is OUT, 2 is ground and 3 is +5 V.

For either sensor wire **OUT → 10 kΩ → A2 (pin 16) → 15 kΩ → GND**. Use one divider only and share ground with the board. Measure the junction before attaching it to the ADC. Expect about 0.30–2.70 V for XGZP6847A or 0.12–2.82 V for MPX5010GP. Never connect OUT directly to the ADC. Keep `USE_LEGACY_GPIO_POWER` false with a sensor attached because A2 is the ADC input.

Select Touch without a sensor. For Breath, keep the port at rest for the first 32 readings at startup or when switching modes. Switch to Touch and back to Breath to recalibrate.

## Headphones with the Teensy Audio Adapter

Use a Teensy 4.x Audio Adapter marked **Rev D** or **Rev D2** and plug headphones into its onboard 3.5 mm socket. The same USB connection powers the setup and carries MIDI. A USB power bank can power standalone headphone playback.

The adapter and MPR121 share the I²C bus. For a remote headphone socket, use an insulated stereo jack and keep its sleeve isolated from Teensy ground. See the [PJRC adapter pinout](https://www.pjrc.com/store/teensy3_audio.html).

## Using the volume controls

For the B10K master and drone pots, wire the outer terminals to Teensy 3.3 V and GND. Connect the master wiper to A0 (pin 14) and the drone level wiper to A1 (pin 15). If you fit the audio shield without pots, tie A0 to 3.3 V and A1 to GND. A1 controls drone level. Start the first test with the master volume low.

## Build

In Arduino IDE, choose your exact board (**Teensy LC, 3.5, 3.6, 4.0 or 4.1**) and **USB Type → MIDI**. The [PJRC Audio Adapter Rev D and D2](https://www.pjrc.com/store/teensy3_audio.html) use the same wiring on both boards. PJRC pairs the Teensy 3.x series with the Rev C adapter. The Teensy Audio Library comes with Teensyduino. Install the local library from `../libraries/OPENPIPE2026` in the Arduino sketchbook if it is not already linked. Audio comes from the adapter’s headphone socket.

All audio banks are embedded in the sketch, with Great Highland Bagpipe as the default. The sketch builds with those samples from a fresh checkout and runs in MIDI mode if the audio hardware is absent. The [configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) offers the published firmware for this board.

- [PJRC Teensy 4.0 power and pinout](https://www.pjrc.com/store/teensy40.html)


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
