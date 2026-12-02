# OpenPipe Chanter V26

David Jacobs’s continuation of the [original OpenPipe project](https://github.com/openpipelabs/OpenPipeLibrary). The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

The [samples folder](samples) contains the Smallpipes recordings and the original eChanter v3.1 Highland and Practice Chanter waveform loops.

| Sketch | Hardware and output |
| --- | --- |
| [Teensy](openpipe_V26_Teensy) | Teensy 4.0 with MPR121 and USB MIDI |
| [XIAO](openpipe_V26_XIAO) | Seeed XIAO RP2040 with MPR121 and USB MIDI |
| [Teensy Audio](openpipe_V26_Teensy_Audio) | Teensy 4.0 Audio Adapter, headphones and USB MIDI |
| [XIAO Audio](openpipe_V26_XIAO_Audio) | XIAO RP2040 with TLV320DAC3100, headphones and USB MIDI |

Install [OPENPIPEV26](libraries/OPENPIPEV26) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

## Fingering charts

[Gaita Galega](charts/Gaita_Galega_fingering.svg) · [Gaita Asturiana](charts/Gaita_Asturiana_fingering.svg) · [Great Highland Bagpipe](charts/Great_Highland_Bagpipe_fingering.svg) · [OH 4 C](charts/OH_4_C_fingering.svg) · [OH 4 D](charts/OH_4_D_fingering.svg) · [OHMI Highland](charts/Ohmi_Highland_fingering.svg)

## OpenPipe V26 Configurator

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-v26/)

Flash the configuration-enabled sketch once. Then open the configurator in desktop Chrome or Edge, connect the chanter by USB and allow MIDI access. Select its MIDI port. The page shows the connected sketch and its firmware version. Choose a fingering. **Apply** changes the active fingering. **Save as startup preset** stores the applied fingering on the board. Until you save a preset, the active line in the sketch is the startup default.

Settings travel directly between the browser and chanter over USB MIDI. The sound bank remains selected in the audio sketch. Changing fingering also updates the drone tonic for audio banks with drones.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge.

### Firmware numbering

All four sketches share a firmware version declared in [`OpenPipeConfig.h`](libraries/OPENPIPEV26/src/OpenPipeConfig.h). **26.1.1** is the current firmware version. USB configuration was introduced in 26.1.0. The first number identifies the major firmware generation, the second adds features, and the third tracks fixes. The sketch variant is reported separately, as is the USB configuration protocol revision. Keep the protocol revision stable for compatible releases.

## Build an audio sketch

Smallpipes and Classic eChanter Highland can use the included WAVs. Supply your own Forte WAVs for Tenor Recoder. Generated sample banks and compiled firmware are kept local. From the repository root, use Python 3 to generate the bank matching `AUDIO_SAMPLES` in the chosen sketch.

| Setting | Bank argument | Source argument |
| --- | --- | --- |
| `SMALLPIPES` | `smallpipes` | [`samples/smallpipes`](samples/smallpipes) |
| `TENOR_RECODER` | `recorder` | Folder containing the Forte WAVs listed in `make_recorder_samples.py` |
| `CLASSIC_ECHANTER_HIGHLAND` | `classic` | [`samples/echanter-v3.1/highland`](samples/echanter-v3.1/highland) or the original `ghb.h` |

Run `python3 prepare_audio.py xiao smallpipes samples/smallpipes`, substituting `teensy` for the Teensy project and your selected bank and source. Then compile the corresponding sketch. Each project's README describes its board settings and wiring.
