# OpenPipe Chanter V26

David Jacobs’s continuation of the [original OpenPipe project](https://github.com/openpipelabs/OpenPipeLibrary). The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

| Sketch | Hardware and output |
| --- | --- |
| [Teensy](openpipe_V26_Teensy) | Teensy LC, 3.5, 3.6, 4.0 or 4.1 with MPR121 and USB MIDI |
| [XIAO](openpipe_V26_XIAO) | Seeed XIAO RP2040 with MPR121 and USB MIDI |
| [Teensy Audio](openpipe_V26_Teensy_Audio) | Teensy 4.0 or 4.1 with Audio Adapter Rev D or D2, headphones and USB MIDI |
| [XIAO Audio](openpipe_V26_XIAO_Audio) | XIAO RP2040 with TLV320DAC3100, headphones and USB MIDI |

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

Settings travel directly between the browser and chanter over USB MIDI. On audio firmware, **Local audio** lists the sample banks included in that build. **Apply sample set** changes headphone and speaker playback immediately. Restarting restores the sample set selected in the sketch. MIDI-only firmware offers fingering controls. Changing fingering also updates the drone tonic for audio banks with drones.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge.

### Firmware update mode

Compiled HEX and UF2 downloads are available in the [configurator](https://gubbledenut.github.io/openpipe-chanter-v26/) under **Firmware downloads**. A connected chanter selects its matching build automatically. For a first flash, choose the board and firmware type manually. The audio downloads include Smallpipes, Tenor Recorder and Classic eChanter Highland.

After flashing 26.1.3 once, connect the chanter in the configurator and select **Enter update mode**. Confirm the prompt to reboot into the board’s bootloader. For XIAO, copy the matching `.uf2` onto **RPI-RP2**. For Teensy, program the matching `.hex` using **Teensy Loader**. Use the file for your board and MIDI or audio build. The physical boot or program button remains available for recovery.

### Firmware numbering

All four sketches share a firmware version declared in [`OpenPipeConfig.h`](libraries/OPENPIPEV26/src/OpenPipeConfig.h). **26.1.3** is the current firmware version. The firmware reports **M26.1.3** for MIDI-only or **A26.1.3** for MIDI plus local audio. The configurator also displays the board name. USB configuration was introduced in 26.1.0. The first number identifies the major firmware generation, the second adds features, and the third tracks fixes. The sketch variant is reported separately, as is the USB configuration protocol revision. Keep the protocol revision stable for compatible releases.
