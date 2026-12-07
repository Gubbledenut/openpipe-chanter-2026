# OpenPipe Chanter 2026

David Jacobs’s continuation of the [original OpenPipe project](https://github.com/openpipelabs/OpenPipeLibrary). The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

| Sketch | Hardware and output |
| --- | --- |
| [OpenPipe 2026 Teensy](openpipe_2026_Teensy) | USB MIDI on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Optional Rev D/D2 audio on 4.0 and 4.1. |
| [OpenPipe 2026 XIAO](openpipe_2026_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 ESP32 S3 Mini](openpipe_2026_ESP32_S3_Mini) | USB MIDI on Waveshare ESP32-S3-Zero (WS-25081), with direct touch and optional TLV320DAC3100 headphone audio. |

Install [OPENPIPE2026](libraries/OPENPIPE2026) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

## Fingering charts

| Preset | PNG | PDF |
| --- | --- | --- |
| OHMI Highland | [PNG](fingering%20charts/Ohmi_Highland_fingering.png) | [PDF](fingering%20charts/Ohmi_Highland_fingering.pdf) |
| Great Highland Bagpipe | [PNG](fingering%20charts/Great_Highland_Bagpipe_fingering.png) | [PDF](fingering%20charts/Great_Highland_Bagpipe_fingering.pdf) |
| Uilleann Pipes | [PNG](fingering%20charts/Uilleann_Pipes_fingering.png) | [PDF](fingering%20charts/Uilleann_Pipes_fingering.pdf) |
| Gaita Galega | [PNG](fingering%20charts/Gaita_Galega_fingering.png) | [PDF](fingering%20charts/Gaita_Galega_fingering.pdf) |
| Gaita Asturiana | [PNG](fingering%20charts/Gaita_Asturiana_fingering.png) | [PDF](fingering%20charts/Gaita_Asturiana_fingering.pdf) |
| Säckpipa | [PNG](fingering%20charts/Sackpipa_fingering.png) | [PDF](fingering%20charts/Sackpipa_fingering.pdf) |
| Grande Cornemuse (20 pouces) | [PNG](fingering%20charts/Grande_Cornemuse_20_pouces.png) | [PDF](fingering%20charts/Grande_Cornemuse_20_pouces.pdf) |
| Low G Chanter (Seven-Finger Tonic) | [PNG](fingering%20charts/Low_G_Chanter_Seven_Finger_Tonic_fingering.png) | [PDF](fingering%20charts/Low_G_Chanter_Seven_Finger_Tonic_fingering.pdf) |
| Northumbrian Smallpipes (High G) | [PNG](fingering%20charts/Northumbrian_Smallpipes_High_G_fingering.png) | [PDF](fingering%20charts/Northumbrian_Smallpipes_High_G_fingering.pdf) |
| Musette de Cour (Six-Finger Tonic) | [PNG](fingering%20charts/Musette_de_Cour_Six_Finger_Tonic_fingering.png) | [PDF](fingering%20charts/Musette_de_Cour_Six_Finger_Tonic_fingering.pdf) |
| Soprano Recorder (Single Holes) | [PNG](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.png) | [PDF](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.pdf) |

**Low G Chanter (Seven-Finger Tonic)** spans G4–G6. Hold T2 (ON), cover T1 for the lower register, and lift T1 for A5–G6. The lower register includes forked accidentals.

**Northumbrian Smallpipes (High G)** has a sounding G5 tonic. Fully closed silences the chanter while T2 is held. The chart staff is written an octave below sounding pitch.

**Musette de Cour (Six-Finger Tonic)** has a G4 tonic and sounds F4 when fully closed with T2 held. Both presets use T1 plus one open front hole above the octave.

## OpenPipe 2026 Configurator

Web Configurator **26.2.3** supports English, Spanish, French and German. It follows the browser’s preferred languages by default. Use the **Language** menu to choose another language or return to **Automatic**. Firmware downloads remain at **26.2.2**.

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/)

Flash the configuration-enabled sketch once. Then open the configurator in desktop Chrome or Edge, connect the chanter by USB and allow MIDI access. Select its MIDI port. The page shows the connected sketch and its firmware version. Choose a fingering. **Apply** changes the active fingering. **Save as startup preset** stores the applied fingering on the board. Until you save a preset, the active line in the sketch is the startup default.

Settings travel directly between the browser and chanter over USB MIDI. Version 26.2 detects the audio module at startup. The configurator reports the board, firmware version, and either **MIDI** or **MIDI + audio**. When audio is ready, **Local audio** lets you select one of the six embedded OpenPipe audio banks. MIDI-only firmware offers fingering controls. Changing fingering also updates the drone tonic for audio banks with drones.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge.

### Bagpipe sound banks

**Great Highland Bagpipe** is the startup sound. Choose a different bank under **Local audio** in the Configurator. The sound bank changes the tone, while the selected fingering determines which notes you can play.

| Sound bank | Instrument | Chanter sample range | Reference tonic | Drone source |
|---|---|---|---|---|
| Great Highland Bagpipe | Scottish Highland pipes | G4–A5 | A4, the Highland low A | A4 chanter loop |
| Gaita Galega | Galician bagpipe from northwestern Spain | C4–F♯6 | C5 | C3 drone loop |
| Gaita Asturiana | Asturian bagpipe from northern Spain | B4–G6 | C5 | C3 drone loop |
| Uilleann Pipes | Irish bellows-blown pipes | E4–C6 | D4 | Low D4 loop |
| Säckpipa | Swedish bagpipe | D4–F5 | A4 | A2 drone loop |

The ranges show the lowest and highest **embedded chanter samples**. The firmware pitch-shifts the nearest available sample to play the requested note. The **sounding drone** sounds two octaves below the active tonic, so A4 gives A2, C5 gives C3, and G5 gives G3. On builds with a drone pot, use it to set the drone level or turn it off.

Sine Wave is also available as a plain electronic sound. Chanter loops match the RMS level of the nearest Gaita Galega note, and drone loops match the Gaita Galega drone. All banks share peak headroom to avoid clipping.

### Local chanter tonic

Choose an **Chanter tonic** from C4 through B5 beside the sample-bank selector.
This transposes the local chanter and retunes the drone to two octaves below it.
Choose **Reset to default tuning** to clear the override and restore the active fingering’s tonic and its matching drone. The chosen value also resets on restart. USB MIDI pitch follows the fingering.

### Live note and speaker preview

With your chanter connected by USB, **Playing now** shows the sounding note. The speaker toggle plays the selected sample bank through your computer. It starts muted. A MIDI-only board can use browser audio and its sample and tonic settings are local to the page. With working onboard audio, the preview follows the board’s current sample set and tonic.

Expand **Show touched sensors** for raw touch indicators, including touches that produce silence. This display needs the current firmware.

### Firmware update mode

The latest 26.2.2 HEX and UF2 downloads are available in the [configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) under **Firmware downloads**. A connected chanter selects its matching build automatically. For a first flash, choose your board manually. Each board has one firmware download labelled **MIDI only** or **MIDI and audio**. Audio-capable builds start with the Great Highland Bagpipe bank.

After flashing firmware with USB update support once, connect the chanter in the configurator and select **Enter update mode**. Confirm the prompt to reboot into the board’s bootloader. For XIAO, copy the matching `.uf2` onto **RPI-RP2**. For Teensy, program the matching `.hex` using **Teensy Loader**. Use the file for your exact board model. The physical boot or program button remains available for recovery.

### Firmware numbering

The sketches use firmware version **26.2.2**, declared as 26.2.2 in [OpenPipeConfig.h](libraries/OPENPIPE2026/src/OpenPipeConfig.h). The A or M label identifies the firmware’s audio capability. The mode on the next line reports what is active on the connected chanter. The audio-capable builds embed the six OpenPipe waveform banks. The original headers, generator and licence are in [samples](samples). The configurator provides HEX and UF2 downloads for Teensy and XIAO. Use Arduino IDE to upload the ESP32-S3 sketch.
