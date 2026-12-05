# OpenPipe 2026 Teensy

Local Teensy 4.0 and 4.1 version with simultaneous USB MIDI and standalone headphone playback. It uses the shared OPENPIPE2026 MPR121 driver and fingering tables. The recorder preset plays without drones.

USB MIDI runs on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Local audio is optional on Teensy 4.0 and 4.1 with a Rev D or D2 shield. The firmware checks for the audio module at startup. Local playback and its optional volume controls are enabled after successful audio setup.

## Choose a fingering

Use the [USB configurator](../README.md#openpipe-2026-configurator) to choose a fingering over USB. With local audio enabled, it shows the installed Highland sound.

**Defaults:** Gaita Galega fingering and Great Highland Bagpipe samples.

Firmware **26.2.1** supports USB MIDI with just the controller, MPR121 and touch pads. Local audio and its pots are optional. See the [A4 wiring SVG](Teensy-Audio-Pinout.svg) for the required and optional connections.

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
