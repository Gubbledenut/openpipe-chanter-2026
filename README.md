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

## Build an audio sketch

Smallpipes and Classic eChanter Highland can use the included WAVs. Supply your own Forte WAVs for Tenor Recoder. Generated sample banks and compiled firmware are kept local. From the repository root, use Python 3 to generate the bank matching `AUDIO_SAMPLES` in the chosen sketch.

| Setting | Bank argument | Source argument |
| --- | --- | --- |
| `SMALLPIPES` | `smallpipes` | [`samples/smallpipes`](samples/smallpipes) |
| `TENOR_RECODER` | `recorder` | Folder containing the Forte WAVs listed in `make_recorder_samples.py` |
| `CLASSIC_ECHANTER_HIGHLAND` | `classic` | [`samples/echanter-v3.1/highland`](samples/echanter-v3.1/highland) or the original `ghb.h` |

Run `python3 prepare_audio.py xiao smallpipes samples/smallpipes`, substituting `teensy` for the Teensy project and your selected bank and source. Then compile the corresponding sketch. Each project's README describes its board settings and wiring.
