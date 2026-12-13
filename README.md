# OpenPipe Chanter 2026

David Jacobs’s continuation of the original OpenPipe project. The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

## Credits and contributors

- **Xulio Coira** — original OpenPipe developer; fingering generator and original sound samples used by this continuation.
- **David Jacobs** — further development and maintenance of OpenPipe Chanter 2026.

Existing source copyright notices and licences remain in place; see the library and sample licence files for their terms.

| Sketch | Hardware and output |
| --- | --- |
| [OpenPipe 2026 Teensy](openpipe_2026_Teensy) | USB MIDI on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Optional Rev D/D2 audio on 4.0 and 4.1. |
| [OpenPipe 2026 XIAO](openpipe_2026_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 ESP32 S3 Mini](openpipe_2026_ESP32_S3_Mini) | USB and BLE MIDI on Waveshare ESP32-S3-Zero (WS-25081), with MPR121 touch and optional TLV320DAC3100 headphone audio. |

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

**OHMI Highland (7-hole)** uses the original OHMI notes with T1 and front holes 1–4 (MPR121 E9, E10, E6, E7 and E4). The original OHMI Highland mapping remains unchanged.

**Grande Cornemuse (20 pouces)** uses half-closed fingering across C4–B5 with a D4 tonic. Cover hole 7 only for C4 and E♭4. Lift T2 to flatten F♯ to F in either register.

**Low G Chanter (Seven-Finger Tonic)** uses half-open fingering across G4–C7. Hold T2 (ON). Cover hole 7 only for G4 and A♭4. Open T1 for A5–C7. The chart’s upper staff is written one octave below the sounding note names.

**Northumbrian Smallpipes (High G)** has a sounding G5 tonic. Fully closed silences the chanter while T2 is held. The chart staff is written an octave below sounding pitch.

**Musette de Cour (Six-Finger Tonic)** spans F4–G6 with a G4 tonic and G2 drone. Hold T2 to play. Cover hole 7 only for low F4. Lift T1 for G5 and keep it open through G6.

## OpenPipe 2026 Configurator

Web Configurator **26.2.19** supports English, Spanish, French and German. It follows the browser’s preferred languages by default. Use the **Language** menu to choose another language or return to **Automatic**.

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/)

Flash the configuration-enabled sketch once. Open the configurator in desktop Chrome or Edge and allow MIDI access. Connect by USB and select **OpenPipe2026**; the ESP32 can also use its **OpenPipe** BLE MIDI port. On macOS, pair BLE MIDI from **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration** before refreshing the Configurator. **Apply** changes the active fingering; **Save as startup preset** stores it on the board.

The fingering chart follows the selected preset before it is applied. Open it at full size to see more detail. Both OHMI presets share the same notes but use different physical sensor mappings.

With firmware 26.3.9, select and **Save layout** as Standard or OHMI before choosing a fingering. Standard offers the usual fingerings plus OHMI Highland (7-hole); OHMI offers the original OHMI Highland mapping. Saving a layout also saves the current compatible fingering as the startup preset; if it is incompatible, the firmware selects and saves Gaita Galega for Standard or OHMI Highland for OHMI. Earlier saved settings are preserved on upgrade until a layout is saved; until then the full list remains available. Older firmware cannot enforce layouts.

Settings travel directly between the browser and chanter over USB MIDI, or BLE MIDI on the ESP32 only. Teensy and XIAO use USB MIDI. The Configurator checks connected MIDI outputs with a read-only identification request and shows verified chanters as **OpenPipe2026**; this may take a few seconds. Other devices keep their original names, and the board model and firmware remain visible after connection. Audio-capable firmware exposes its embedded sample banks; MIDI-only boards use the browser's local audio preview.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge. When revising a chart, update its PNG and PDF in `fingering charts/` and update its Configurator image in `docs/fingering-charts/`; trim excess page margins to make the fitted chart easier to read.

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

All three sketches report firmware **26.3.10**, as declared in [OpenPipeConfig.h](libraries/OPENPIPE2026/src/OpenPipeConfig.h). The Configurator's existing downloads remain at 26.3.7, including the ESP32 MIDI-only binary; compile and flash the new sketches to use independent drone tuning, layout selection and ESP32 optional audio. The Configurator compares firmware with the available download, not the latest source. Audio-capable builds embed six waveform banks; the originals and licence are in [samples](samples).
