# OpenPipe Chanter 2026

David Jacobs’s continuation of the original OpenPipe project. The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

## Credits and contributors

- **Xulio Coira** — original OpenPipe developer; fingering generator and original sound samples used by this continuation.
- **Itai Weissman**, [Dgtal Revival](https://www.dgtalrevival.com/) — Traverso (ca. 1740) recordings, used with permission.
- [Teensycorder](https://www.koopinstruments.com/instrument-projects/teensycorder) was developed by **Michael Koopman of KOOP Instruments**. The original Teensy 3.2 sketch is © 2020 Michael Koopman, licensed under the [GNU GPL version 3 or later](https://www.gnu.org/licenses/gpl-3.0.html). The Picocorder’s Original Teensycorder profile and live chart use his Baroque recorder fingerings.
- **David Jacobs** — further development and maintenance of OpenPipe Chanter 2026.

Existing source copyright notices and licences remain in place; see the library and sample licence files for their terms.

| Sketch | Hardware and output |
| --- | --- |
| [OpenPipe 2026 Teensy](openpipe_2026_Teensy) | USB MIDI on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Optional Rev D/D2 audio on 4.0 and 4.1. |
| [OpenPipe 2026 XIAO](openpipe_2026_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 ESP32 S3 Mini](openpipe_2026_ESP32_S3_Mini) | USB and BLE MIDI on Waveshare ESP32-S3-Zero (WS-25081), with MPR121 touch, optional MPX5010GP breath sensor and optional TLV320DAC3100 headphone audio. |
| [OpenPipe 2026 Pico 2 W](openpipe_2026_Pico_2W) | USB and BLE MIDI on Raspberry Pi Pico 2 W, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 XIAO nRF52840 Plus](openpipe_2026_XIAO_nRF52840_Plus) | USB and BLE MIDI on Seeed XIAO nRF52840 Plus; MIDI-only, no onboard audio. |

Install [OPENPIPE2026](libraries/OPENPIPE2026) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

## Fingering charts

● Closed · ○ Open · ⊖ Either. The note and treble staff appear above the holes. Repeated pitches show alternate fingerings.

| Preset | SVG | PNG | PDF |
| --- | --- | --- | --- |
| Gaita Galega | [SVG](fingering%20charts/Gaita_Galega_fingering.svg) | [PNG](fingering%20charts/Gaita_Galega_fingering.png) | [PDF](fingering%20charts/Gaita_Galega_fingering.pdf) |
| Gaita Galega · 26.3.12–14 | [SVG](fingering%20charts/Gaita_Galega_pre_26_3_15.svg) | [PNG](fingering%20charts/Gaita_Galega_pre_26_3_15.png) | [PDF](fingering%20charts/Gaita_Galega_pre_26_3_15.pdf) |
| Gaita Galega · through 26.3.11 | [SVG](fingering%20charts/Gaita_Galega_through_26_3_11.svg) | [PNG](fingering%20charts/Gaita_Galega_through_26_3_11.png) | [PDF](fingering%20charts/Gaita_Galega_through_26_3_11.pdf) |
| Gaita Asturiana | [SVG](fingering%20charts/Gaita_Asturiana_fingering.svg) | [PNG](fingering%20charts/Gaita_Asturiana_fingering.png) | [PDF](fingering%20charts/Gaita_Asturiana_fingering.pdf) |
| Great Highland Bagpipe | [SVG](fingering%20charts/Great_Highland_Bagpipe_fingering.svg) | [PNG](fingering%20charts/Great_Highland_Bagpipe_fingering.png) | [PDF](fingering%20charts/Great_Highland_Bagpipe_fingering.pdf) |
| OH 4 C | [SVG](fingering%20charts/OH_4_C_fingering.svg) | [PNG](fingering%20charts/OH_4_C_fingering.png) | [PDF](fingering%20charts/OH_4_C_fingering.pdf) |
| OH 4 D | [SVG](fingering%20charts/OH_4_D_fingering.svg) | [PNG](fingering%20charts/OH_4_D_fingering.png) | [PDF](fingering%20charts/OH_4_D_fingering.pdf) |
| OHMI Highland | [SVG](fingering%20charts/Ohmi_Highland_fingering.svg) | [PNG](fingering%20charts/Ohmi_Highland_fingering.png) | [PDF](fingering%20charts/Ohmi_Highland_fingering.pdf) |
| Soprano Recorder (Single Holes) | [SVG](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.svg) | [PNG](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.png) | [PDF](fingering%20charts/Soprano_Recorder_Single_Holes_fingering.pdf) |
| Säckpipa | [SVG](fingering%20charts/Sackpipa_fingering.svg) | [PNG](fingering%20charts/Sackpipa_fingering.png) | [PDF](fingering%20charts/Sackpipa_fingering.pdf) |
| Uilleann Pipes | [SVG](fingering%20charts/Uilleann_Pipes_fingering.svg) | [PNG](fingering%20charts/Uilleann_Pipes_fingering.png) | [PDF](fingering%20charts/Uilleann_Pipes_fingering.pdf) |
| Northumbrian Smallpipes (High G) | [SVG](fingering%20charts/Northumbrian_Smallpipes_High_G_fingering.svg) | [PNG](fingering%20charts/Northumbrian_Smallpipes_High_G_fingering.png) | [PDF](fingering%20charts/Northumbrian_Smallpipes_High_G_fingering.pdf) |
| Musette de Cour (Six-Finger Tonic) | [SVG](fingering%20charts/Musette_de_Cour_Six_Finger_Tonic_fingering.svg) | [PNG](fingering%20charts/Musette_de_Cour_Six_Finger_Tonic_fingering.png) | [PDF](fingering%20charts/Musette_de_Cour_Six_Finger_Tonic_fingering.pdf) |
| OHMI Highland (7-hole) | [SVG](fingering%20charts/Ohmi_Highland_7_Hole_fingering.svg) | [PNG](fingering%20charts/Ohmi_Highland_7_Hole_fingering.png) | [PDF](fingering%20charts/Ohmi_Highland_7_Hole_fingering.pdf) |
| Picocorder V8 | [SVG](fingering%20charts/Picocorder_V8_fingering.svg) | [PNG](fingering%20charts/Picocorder_V8_fingering.png) | [PDF](fingering%20charts/Picocorder_V8_fingering.pdf) |
| Original Teensycorder | [SVG](fingering%20charts/Teensycorder_Original_fingering.svg) | [PNG](fingering%20charts/Teensycorder_Original_fingering.png) | [PDF](fingering%20charts/Teensycorder_Original_fingering.pdf) |
| Single Hole Recorder | [SVG](fingering%20charts/Teensycorder_single_fingering.svg) | [PNG](fingering%20charts/Teensycorder_single_fingering.png) | [PDF](fingering%20charts/Teensycorder_single_fingering.pdf) |

Gaita Galega keeps its original B4–C7 fingerings. The added C#7–C8 patterns use T1 and hole 1 open; T2 remains the ON switch.

**OHMI Highland (7-hole)** uses the original OHMI notes with T1 and front holes 1–4 (MPR121 E9, E10, E6, E7 and E4). The original OHMI Highland mapping remains unchanged.

**Northumbrian Smallpipes (High G)** has a sounding G5 tonic. Fully closed silences the chanter while T2 is held. The chart staff is written an octave below sounding pitch.

**Musette de Cour (Six-Finger Tonic)** spans F4–G6 with a G4 tonic and G2 drone. Hold T2 to play. Cover hole 7 only for low F4. Lift T1 for G5 and keep it open through G6.

## OpenPipe 2026 Configurator

Web Configurator **26.2.34** supports English, Spanish, French and German. It follows the browser’s preferred languages by default. Use the **Language** menu to choose another language or return to **Automatic**.

**Apply all changes** appears when recorder edits are pending. It sends them together for the current session. Use **Save as startup** to keep them after power-off.

In **Fingering Setup**, **Apply** changes the profile until restart. **Set as default** saves it together with the recorder’s currently applied settings. To see the live chart, expand **Fingering Chart**. In the contact strip, the upper dot of a pair is the left pad and the lower dot is the right pad. The chart highlights the matched fingering.

Recorder firmware v14 adds Single Hole Recorder. Each lower hole accepts either pad or both. The recorder uses MIDI channel 1. In recorder settings, assign SW5 through SW8 to the existing actions, momentary MIDI CC or MIDI Panic. Choose Save as startup to keep assignments after power down. Earlier recorder firmware keeps its original controls.

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/)

Flash the configuration-enabled sketch once. Open the configurator in desktop Chrome or Edge and allow MIDI access. Connect by USB and select **OpenPipe2026**; the ESP32 can also use its **OpenPipe** BLE MIDI port. On macOS, pair BLE MIDI from **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration** before refreshing the Configurator. **Apply** changes the active fingering; **Save as startup preset** stores it on the board.

The live chart follows the active preset and highlights every matching column, including alternatives that overlap. It shows finger positions independently of breath or T2 activation. The reference image follows the selected preset before it is applied. Open it at full size to see more detail. Both OHMI presets share the same notes but use different physical sensor mappings.

With firmware 26.3.9, select and **Save layout** as Standard or OHMI before choosing a fingering. Standard offers the usual fingerings plus OHMI Highland (7-hole); OHMI offers the original OHMI Highland mapping. Saving a layout also saves the current compatible fingering as the startup preset; if it is incompatible, the firmware selects and saves Gaita Galega for Standard or OHMI Highland for OHMI. Earlier saved settings are preserved on upgrade until a layout is saved; until then the full list remains available. ESP32 firmware 26.3.14 displays an inferred layout based on the loaded fingering until a layout is explicitly saved. Older firmware cannot enforce layouts.

On ESP32 builds supporting activation storage, **Apply activation** changes Touch/Breath for the current session and **Save activation** remembers it for startup. Leave the breath sensor at rest during startup when Breath is saved. Older firmware resets to Touch and does not show Save activation.

Settings travel directly between the browser and chanter over USB MIDI, or BLE MIDI where supported. Teensy and XIAO RP2040 use USB MIDI. The Configurator checks connected MIDI outputs with a read-only identification request and shows verified chanters as **OpenPipe2026**; this may take a few seconds. Other devices keep their original names, and the board model and firmware remain visible after connection. Audio-capable firmware exposes its embedded sample banks; MIDI-only boards use the browser's local audio preview.

The Configurator recognizes the Pico 2 W and XIAO nRF52840 Plus sketches. Source and upload instructions are included above; precompiled firmware downloads are not provided for these boards. Their USB and BLE behavior still requires hardware validation.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge. When revising a chart, update its PNG and PDF in `fingering charts/` and update its Configurator image in `docs/fingering-charts/`; trim excess page margins to make the fitted chart easier to read.

### Bagpipe sound banks

**Great Highland Bagpipe** is the startup sound. Choose a different bank under **Local audio** in the Configurator. The sound bank changes the tone, while the selected fingering determines which notes you can play.

| Sound bank | Instrument | Chanter sample range | Reference tonic | Drone source |
|---|---|---|---|---|
| Great Highland Bagpipe | Scottish Highland pipes | G4–A5 | A4, the Highland low A | A4 chanter loop |
| Gaita Galega | Galician bagpipe from northwestern Spain | B4–C8 | C5 | C3 drone loop |
| Gaita Asturiana | Asturian bagpipe from northern Spain | B4–G6 | C5 | C3 drone loop |
| Uilleann Pipes | Irish bellows-blown pipes | E4–C6 | D4 | Low D4 loop |
| Säckpipa | Swedish bagpipe | D4–F5 | A4 | A2 drone loop |

The ranges show the lowest and highest **embedded chanter samples**. The firmware pitch-shifts the nearest available sample to play the requested note. The **sounding drone** sounds two octaves below the active tonic, so A4 gives A2, C5 gives C3, and G5 gives G3. On builds with a drone pot, use it to set the drone level or turn it off.

Firmware 26.3.12 corrects the octave-high E4 Traverso sample across the audio boards. Firmware 26.3.11 replaced the local **Sine Wave** bank with Traverso loops recorded by Itai Weissman of [Dgtal Revival](https://www.dgtalrevival.com/), used with permission. Select **Traverso** to hear it through the board's optional audio hardware or the computer speaker, including with MIDI-only boards. On older audio firmware, an already active Sine Wave remains correctly identified but is not offered in the sample list. The other banks retain their existing levels.

The Low G Chanter (Seven-Finger Tonic) and Grande Cornemuse (20 pouces) presets were removed in 26.3.11. If either was saved as the startup preset, the firmware falls back to the sketch's default fingering, or the layout's default if that is incompatible.

### Local tuning

Choose a **Chanter tonic** from C4 through B5 beside the sample-bank selector.
This transposes the local chanter and, unless independently changed, retunes the drone to two octaves below it.
Choose a **Drone note** from C1 through B4 to tune the drone independently.
Choose **Reset tuning** to restore the active fingering’s default tonic and matching drone. Applying a different fingering also clears both overrides; they reset on restart too. USB MIDI pitch follows the fingering.

Independent drone tuning on the board requires firmware compiled from the updated source; older firmware continues to use the tonic-derived drone. MIDI-only boards can use the control for computer playback without updating firmware. The downloadable firmware files are unchanged.

### Live note and speaker preview

With your chanter connected by USB or ESP32 BLE MIDI, **Playing now** shows the sounding note by name and on a treble staff. The staff shifts whole octaves so the tonic appears in the C4–B4 octave; note names and sound retain their actual octave. The speaker toggle plays the selected sample bank through your computer. It starts muted. MIDI-only boards use browser audio and keep sample and tonic settings local to the page.

**Toneholes/ Sensors** shows raw touch indicators, including touches that produce silence. This display needs the current firmware.

### Compile and upload firmware

Open the sketch for your board in Arduino IDE and follow its build and upload instructions. Audio-capable builds start with the Great Highland Bagpipe bank.

### Firmware numbering

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

Teensy, XIAO RP2040 and ESP32-S3 report **26.3.16**. In Configurator 26.2.34, expand Latency to set the note stability interval to 32, 48, 64, 128 or 256 sample equivalents at 44.1 kHz. Each selection resets the transition hold to 20, 25, 30, 40 or 55 ms respectively. Changes apply immediately until restart (default 64 and 30 ms). Sensor polling and audio output add time. Gate release bypasses the hold.

Pico 2 W and XIAO nRF52840 Plus remain on **26.3.15**, as declared in [OpenPipeConfig.h](libraries/OPENPIPE2026/src/OpenPipeConfig.h). Firmware downloads remain paused and unchanged at 26.3.7; compile and flash the sketches to use the latest features. Where a matching download exists, the Configurator compares firmware with that download, not the latest source. Audio-capable builds embed six waveform banks; see [samples](samples) for their sources and credits.
