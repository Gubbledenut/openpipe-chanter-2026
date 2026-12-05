# OpenPipe 2026 XIAO

The sketches share the local [OPENPIPE2026 Arduino library](../libraries/OPENPIPE2026). Arduino IDE loads it via the OPENPIPE2026 link in the sketchbook libraries folder. On another computer, install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPE2026/fingerings.py` before compiling.

USB MIDI and standalone stereo headphone playback from the same fingering events. USB-C powers the XIAO from a computer or a power bank. The local headphone mix does not require a connected MIDI host.

USB MIDI runs with an MPR121 on the XIAO RP2040. The TLV320DAC3100 module is optional. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-2026-configurator) to choose a fingering over USB. With local audio enabled, it shows the installed Highland sound.

**Defaults:** OHMI Highland (A tonic) fingering and Great Highland Bagpipe samples.

Firmware **26.2.1** supports USB MIDI with just the controller, MPR121 and touch pads. Local audio and its pots are optional. See the [A4 wiring SVG](XIAO-Audio-Pinout.svg) for the required and optional connections.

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

For OHMI Highland, E5 selects notes.

| Touch pad | MPR121 electrode | Wire colour |
| --- | --- | --- |
| Rear thumb | E9 | Blue |
| Finger 1 (top front) | E4 | Yellow |
| Finger 2 | E2 | Orange |
| Finger 3 | E1 | Red |
| Finger 4 (bottom) | E5 | Green |

### Legacy standard touch pads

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

The DAC shares SDA and SCL with the MPR121. Plug headphones into the DAC’s 3.5 mm jack. The current firmware disables the speaker output. [A4 wiring diagram](XIAO-Audio-Pinout.svg)

| TLV320DAC3100 pin | XIAO RP2040 |
| --- | --- |
| VIN | 3V3 |
| GND | GND |
| SDA | D4 (GPIO6) |
| SCL | D5 (GPIO7) |
| BCK | D6 (GPIO0) |
| WSEL | D7 (GPIO1) |
| DIN | D8 (GPIO2) |
| RST | D9 (GPIO4) |
| MCK | Leave unconnected |

### Optional local-audio controls

For adjustable headphone audio, fit two 10 kΩ linear potentiometers.

| Pot | Centre wiper | Outer terminals |
| --- | --- | --- |
| Master volume | D0 (GPIO26) | 3V3 and GND |
| Drone level | D1 (GPIO27) | 3V3 and GND |

If you fit the DAC without pots, tie D0 to 3V3 and D1 to GND.

## Wiring and controls

Open [XIAO Audio pinout](XIAO-Audio-Pinout.svg) for the XIAO, MPR121, TLV320DAC3100 and two B10K linear potentiometers. Use the DAC breakout's 3.5 mm jack. Turn the master knob down before the first test. The mix is mono on both channels. The second knob controls drone level.

In the legacy presets, the E5 ON pad gates the drone and chanter. In OHMI Highland, a valid fingering starts the drone, which continues for up to 120 ms after the last valid fingering before fading. E5 is finger 4 in that preset.

## Build and upload

Use Arduino-Pico, select **Seeed XIAO RP2040**, and set **Tools → USB Stack → Adafruit TinyUSB**. Install **Adafruit TLV320 I2S** and **Adafruit BusIO** through Arduino Library Manager. Arduino-Pico supplies I²S, Wire and TinyUSB. This build uses Arduino-Pico 5.5.0 and Adafruit TLV320 I2S 1.0.1.

For the first Arduino upload, hold **BOOT** while connecting USB and select **UF2 Board** under **Tools → Port**. Subsequent Arduino uploads can use the board's USB serial port. To use the compiled UF2, hold BOOT while connecting USB and copy the file onto **RPI-RP2** in Finder. The board restarts automatically.

## Samples

All audio banks are embedded in the sketch, with Great Highland Bagpipe as the default. The sketch builds with those samples from a fresh checkout and runs in MIDI mode if the audio hardware is absent. The [configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) offers the published firmware for this board.

## Säckpipa and Uilleann fingerings

Both use the eight standard pads and the separate right-thumb ON pad.
Säckpipa plays D4–E5 with an A tonic. Uilleann Pipes plays D4–D6 with a D tonic.
For Uilleann Pipes, cover the rear thumb for the first octave and lift it for the second.
The top D6 uses the separate pattern shown in the chart.

- [Säckpipa PNG](../fingering%20charts/Sackpipa_fingering.png) and [PDF](../fingering%20charts/Sackpipa_fingering.pdf)
- [Uilleann Pipes PNG](../fingering%20charts/Uilleann_Pipes_fingering.png) and [PDF](../fingering%20charts/Uilleann_Pipes_fingering.pdf)

## French cornemuse fingerings

| Fingering | Range | Tonic | Local drone |
|---|---|---|---|
| Cornemuse du Centre (16 pouces) · [PNG](../fingering%20charts/Cornemuse_du_Centre_16_pouces.png) · [PDF](../fingering%20charts/Cornemuse_du_Centre_16_pouces.pdf) | F4–E6 | G4 | G2 |
| Grande Cornemuse (20 pouces) · [PNG](../fingering%20charts/Grande_Cornemuse_20_pouces.png) · [PDF](../fingering%20charts/Grande_Cornemuse_20_pouces.pdf) | C4–B5 | D4 | D2 |

For both presets, E9 is the upper thumb T1. E5 is the lower thumb T2 and
selects the flattened third. Releasing T1 selects the upper register.
The firmware plays the listed patterns as you touch them, so these
presets use all nine pads for notes. Unlisted patterns are silent.
For local audio, try the **Gaita Galega** sound bank. The player
pitch-shifts its loops to the MIDI notes from either French fingering and
retunes the drone to that fingering’s tonic in octave 2. Select the sound
bank separately under **Local audio** in the Configurator.

## Audio banks

### Bagpipe sound banks

**Great Highland Bagpipe** is the startup sound. Choose a different bank under **Local audio** in the Configurator. The sound bank changes the tone, while the selected fingering determines which notes you can play.

| Sound bank | Instrument | Chanter sample range | Reference tonic | Drone source |
|---|---|---|---|---|
| Great Highland Bagpipe | Scottish Highland pipes | G4–A5 | A4, the Highland low A | A4 chanter loop |
| Gaita Galega | Galician bagpipe from northwestern Spain | C4–F♯6 | C5 | C3 drone loop |
| Gaita Asturiana | Asturian bagpipe from northern Spain | B4–G6 | C5 | C3 drone loop |
| Uilleann Pipes | Irish bellows-blown pipes | E4–C6 | D4 | Low D4 loop |
| Säckpipa | Swedish bagpipe | D4–F5 | A4 | A2 drone loop |

The ranges show the lowest and highest **embedded chanter samples**. The firmware pitch-shifts the nearest available sample to play the requested note. The **sounding drone** follows the selected fingering’s tonic in octave 2, so an A fingering gives A2, a C fingering gives C2, and a D fingering gives D2. Use the drone pot to set its level or turn it off.

Sine Wave is also available as a plain electronic sound.

Switching banks applies immediately and lasts until restart. See the waveform source notice in `OpenPipeSamples.cpp`.
