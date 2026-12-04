# OpenPipe Chanter V26

David Jacobs’s continuation of the [original OpenPipe project](https://github.com/openpipelabs/OpenPipeLibrary). The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

| Sketch | Hardware and output |
| --- | --- |
| [OpenPipe V26 Teensy](openpipe_V26_Teensy) | USB MIDI on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Optional Rev D/D2 audio on 4.0 and 4.1. |
| [OpenPipe V26 XIAO](openpipe_V26_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |

The four previous sketches and their shared library are in the [26.1.3 archive](archive/26.1.3).

Install [OPENPIPEV26](libraries/OPENPIPEV26) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

## Fingering charts

| Preset | SVG | A4 PDF |
| --- | --- | --- |
| Gaita Galega | [SVG](fingering%20charts/Gaita_Galega_fingering.svg) | [PDF](fingering%20charts/Gaita_Galega_fingering.pdf) |
| Gaita Asturiana | [SVG](fingering%20charts/Gaita_Asturiana_fingering.svg) | [PDF](fingering%20charts/Gaita_Asturiana_fingering.pdf) |
| Great Highland Bagpipe | [SVG](fingering%20charts/Great_Highland_Bagpipe_fingering.svg) | [PDF](fingering%20charts/Great_Highland_Bagpipe_fingering.pdf) |
| OH 4 C | [SVG](fingering%20charts/OH_4_C_fingering.svg) | [PDF](fingering%20charts/OH_4_C_fingering.pdf) |
| OH 4 D | [SVG](fingering%20charts/OH_4_D_fingering.svg) | [PDF](fingering%20charts/OH_4_D_fingering.pdf) |
| OHMI Highland | [SVG](fingering%20charts/Ohmi_Highland_fingering.svg) | [PDF](fingering%20charts/Ohmi_Highland_fingering.pdf) |
| Soprano Recorder (Single Holes) | [SVG](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.svg) | [PDF](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.pdf) |

## OpenPipe V26 Configurator

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-v26/)

Flash the configuration-enabled sketch once. Then open the configurator in desktop Chrome or Edge, connect the chanter by USB and allow MIDI access. Select its MIDI port. The page shows the connected sketch and its firmware version. Choose a fingering. **Apply** changes the active fingering. **Save as startup preset** stores the applied fingering on the board. Until you save a preset, the active line in the sketch is the startup default.

Settings travel directly between the browser and chanter over USB MIDI. Version 26.2 detects the audio module at startup. The configurator reports the board, firmware version, and either **MIDI** or **MIDI + audio**. When audio is ready, **Local audio** lists the built-in sample banks. **Apply sample set** changes headphone playback immediately. Restarting restores the sample set selected in the sketch. MIDI-only firmware offers fingering controls. Changing fingering also updates the drone tonic for audio banks with drones.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge.

### Firmware update mode

The published 26.1.3 HEX and UF2 downloads are available in the [configurator](https://gubbledenut.github.io/openpipe-chanter-v26/) under **Firmware downloads**. A connected chanter selects its matching build automatically. For a first flash, choose the board and firmware type manually. The audio downloads include Smallpipes, Tenor Recorder and Classic eChanter Highland.

After flashing firmware with USB update support once, connect the chanter in the configurator and select **Enter update mode**. Confirm the prompt to reboot into the board’s bootloader. For XIAO, copy the matching `.uf2` onto **RPI-RP2**. For Teensy, program the matching `.hex` using **Teensy Loader**. Use the file for your board and MIDI or audio build. The physical boot or program button remains available for recovery.

### Firmware numbering

Both sketches use firmware version **26.2**, declared as 26.2.0 in [OpenPipeConfig.h](libraries/OPENPIPEV26/src/OpenPipeConfig.h). The A or M label identifies the firmware’s audio capability. The mode on the next line reports what is active on the connected chanter. This source release supports MIDI-only builds from a fresh checkout. Local headphone audio requires the generated sample banks, which are kept locally. The configurator’s compiled downloads are the archived 26.1.3 builds.
