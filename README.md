# OpenPipe Chanter 2026

David Jacobs’s continuation of the original OpenPipe project. The shared MPR121 driver and fingering generator build on the work of OpenPipe Labs and Xulio Coira. See the source notices and GPL license for attribution and terms.

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) · [Connection and audio guide](docs/README.md) · [Chanter changelog](CHANGELOG.md)

## OpenPipe 2026 Configurator

1. Connect the chanter with a USB data cable. Open Configurator in Chrome or Edge and choose **Connect MIDI**. Allow MIDI and SysEx access.
2. Select **OpenPipe2026**. Identification can take a few seconds. Check the board and firmware shown after connection.
3. Choose a fingering and press **Apply** to try it. Choose **Save as startup preset** to keep it after power-off.
4. Turn on the speaker for browser playback. In Touch mode hold T2 only on presets that use it for activation. In Breath mode blow to play. If the chart responds silently, check activation and the speaker first.

Teensy and XIAO RP2040 use USB MIDI. The ESP32 also offers the **OpenPipe** BLE MIDI port. See [Bluetooth setup](docs/README.md#bluetooth) for macOS and direct browser connections.

**OpenPipe Pico 2W chanter** — Use USB to read the password under **Wireless**. Join **OpenPipe Pico 2W** and open **http://192.168.4.1/** for the onboard page, or connect its BLE MIDI port to the offline Configurator. See [setup and wiring](pico2w_openpipe_wifi/README.md).

The Configurator still recognizes earlier Pico 2 W and XIAO nRF52840 Plus chanter builds.

### Layout and live fingering

On builds with layout support, count the front holes, excluding thumb contacts. Select **4-hole chanter** or **7-hole chanter** and click **Save layout** before choosing a fingering. The 4-hole chanter uses the **4-hole Highland** mapping (called OHMI Highland in earlier versions). The 7-hole chanter includes OHMI Highland (7-hole) alongside the other fingerings. Saving a layout also saves the current compatible fingering as the startup preset. If it is incompatible, the firmware selects and saves Gaita Galega for the 7-hole chanter or 4-hole Highland for the 4-hole chanter. Earlier saved settings are preserved on upgrade until a layout is saved. Until then the full list remains available. ESP32 firmware 26.3.14 displays an inferred layout based on the loaded fingering until a layout is explicitly saved. Older firmware cannot enforce layouts.

The live chart follows the active preset and highlights every matching column, including alternatives that overlap. It shows finger positions independently of breath or T2 activation. The reference image follows the selected preset before it is applied. Open it at full size to see more detail. Both OHMI presets share the same notes but use different physical sensor mappings.

### Activation

On ESP32 builds supporting activation storage, **Apply activation** changes Touch/Breath for the current session and **Save activation** remembers it for startup. Leave the breath sensor at rest during startup when Breath is saved. Older firmware resets to Touch and does not show Save activation.

### Adjusting breath sensitivity

With firmware 26.3.18 or later, select **Breath** and **Apply activation** with the sensor at rest. Open **Settings** and find **Breath sensitivity**. The live reading is the increase in millivolts at the board input above the resting voltage.

1. Blow gently. Set **Breath onset** just below the lowest reading you want to trigger a note, above any idle noise.
2. Blow as hard as feels comfortable. Use that reading for **Full breath**. Lower values reach maximum MIDI expression sooner. Use whole numbers from 5 to 2500 mV with full breath higher than onset.
3. Choose **Apply breath** to try both values. **Save breath as default** applies and stores both across power cycles. **Save activation** separately to start in Breath mode.
4. **Load sensor defaults** fills the fields. Apply or save to use them. XGZP6847A starts at 44 / 889 mV and MPX5010GP at 25 / 500 mV. With the 0–2.5 kPa XGZP6847A, the same settings need roughly half the pressure of the 0–5 kPa model. Saved values are tied to the sensor family.

### ESP32-S3-Zero function button

With firmware 26.3.19 and Configurator 26.2.55, open **Function button** to assign a single press, double press or hold. See [wiring and assignments](openpipe_2026_ESP32_S3_Mini/README.md#boot-and-function-button).

### Latency

Open **Settings** and use **Latency** to set the note stability interval to 32, 48, 64, 128 or 256 sample equivalents at 44.1 kHz. Each selection resets the transition hold to 20, 25, 30, 40 or 55 ms respectively. Changes apply immediately until restart (default 64 and 30 ms). Sensor polling and audio output add time. Gate release bypasses the hold.

### Live note and speaker preview

With your chanter connected by USB or supported BLE MIDI, **Playing now** shows the sounding note by name and on a treble staff. The staff shifts whole octaves so the tonic appears in the C4–B4 octave. Note names and sound retain their actual octave. The speaker toggle plays the selected sample bank through your computer. It starts muted. MIDI-only boards use browser audio and keep sample and tonic settings local to the page.

**Toneholes/ Sensors** shows raw touch indicators, including touches that produce silence. This display needs the current firmware.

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

Select **Traverso** for the flute sound. It plays through supported onboard audio hardware or through the browser on any board. See [older firmware and sound banks](CHANGELOG.md) for compatibility details.

### Local tuning

Choose a **Chanter tonic** from C4 through B5 beside the sample-bank selector.
This transposes the local chanter and, unless independently changed, retunes the drone to two octaves below it.
Choose a **Drone note** from C1 through B4 to tune the drone independently.
Choose **Reset tuning** to restore the active fingering’s default tonic and matching drone. Applying a different fingering also clears both overrides. They reset on restart too. USB MIDI pitch follows the fingering.

Independent drone tuning on the board requires firmware compiled from the updated source. Older firmware continues to use the tonic-derived drone. MIDI-only boards can use the control for computer playback without updating firmware.

## Fingering charts

These presets use the chanter electrode layout. Single Hole Recorder uses T1 and holes 1–7. XIAO RP2040 and ESP32-S3 from 26.3.24 use T2 as the [bell](docs/fingering-charts/OpenPipe_Single_Hole_Bell.pdf). Other builds ignore T2. Cover all eight for C4. Play half-thumb notes with T1 open. T1 alone gives C♯5 and holes 1 and 2 give A5. With a bell, add T2 to all-covered C4 for B3. Older firmware retains the soprano chart. For the separate recorder instrument, see the [PicoRecorder profiles](https://github.com/Gubbledenut/PicoRecorder_2026#fingering-profiles).

● Closed · ○ Open · ⊖ Either. The note and treble staff appear above the holes. Repeated pitches show alternate fingerings.

| Preset | SVG | PDF |
| --- | --- | --- |
| Gaita Galega | [SVG](docs/fingering-charts/Gaita_Galega_fingering.svg) | [PDF](docs/fingering-charts/Gaita_Galega_fingering.pdf) |
| Gaita Galega · 26.3.12–14 | [SVG](docs/fingering-charts/Gaita_Galega_pre_26_3_15.svg) | [PDF](docs/fingering-charts/Gaita_Galega_pre_26_3_15.pdf) |
| Gaita Galega · through 26.3.11 | [SVG](docs/fingering-charts/Gaita_Galega_through_26_3_11.svg) | [PDF](docs/fingering-charts/Gaita_Galega_through_26_3_11.pdf) |
| Gaita Asturiana | [SVG](docs/fingering-charts/Gaita_Asturiana_fingering.svg) | [PDF](docs/fingering-charts/Gaita_Asturiana_fingering.pdf) |
| Great Highland Bagpipe | [SVG](docs/fingering-charts/Great_Highland_Bagpipe_fingering.svg) | [PDF](docs/fingering-charts/Great_Highland_Bagpipe_fingering.pdf) |
| OH 4 C | [SVG](docs/fingering-charts/OH_4_C_fingering.svg) | [PDF](docs/fingering-charts/OH_4_C_fingering.pdf) |
| OH 4 D | [SVG](docs/fingering-charts/OH_4_D_fingering.svg) | [PDF](docs/fingering-charts/OH_4_D_fingering.pdf) |
| 4-hole Highland | [SVG](docs/fingering-charts/Ohmi_Highland_fingering.svg) | [PDF](docs/fingering-charts/Ohmi_Highland_fingering.pdf) |
| Single Hole Recorder | [SVG](docs/fingering-charts/OpenPipe_Single_Hole_Recorder.svg) | [PDF](docs/fingering-charts/OpenPipe_Single_Hole_Recorder.pdf) |
| Säckpipa | [SVG](docs/fingering-charts/Sackpipa_fingering.svg) | [PDF](docs/fingering-charts/Sackpipa_fingering.pdf) |
| Uilleann Pipes | [SVG](docs/fingering-charts/Uilleann_Pipes_fingering.svg) | [PDF](docs/fingering-charts/Uilleann_Pipes_fingering.pdf) |
| Northumbrian Smallpipes (High G) | [SVG](docs/fingering-charts/Northumbrian_Smallpipes_High_G_fingering.svg) | [PDF](docs/fingering-charts/Northumbrian_Smallpipes_High_G_fingering.pdf) |
| Musette de Cour (Six-Finger Tonic) | [SVG](docs/fingering-charts/Musette_de_Cour_Six_Finger_Tonic_fingering.svg) | [PDF](docs/fingering-charts/Musette_de_Cour_Six_Finger_Tonic_fingering.pdf) |
| OHMI Highland (7-hole) | [SVG](docs/fingering-charts/Ohmi_Highland_7_Hole_fingering.svg) | [PDF](docs/fingering-charts/Ohmi_Highland_7_Hole_fingering.pdf) |

Gaita Galega keeps its original B4–C7 fingerings. The added C#7–C8 patterns use T1 and hole 1 open. T2 remains the ON switch.

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

For Teensy 26.3.11, Configurator uses the historical Gaita chart. See [preset changes](CHANGELOG.md) before comparing older fingerings.

**OHMI Highland (7-hole)** uses the original OHMI notes with T1 and front holes 1–4 (MPR121 E9, E10, E6, E7 and E4). The original 4-hole Highland mapping remains unchanged.

**Northumbrian Smallpipes (High G)** has a sounding G5 tonic. Fully closed silences the chanter while T2 is held. The chart staff is written an octave below sounding pitch.

**Musette de Cour (Six-Finger Tonic)** spans F4–G6 with a G4 tonic and G2 drone. Hold T2 to play. Cover hole 7 only for low F4. Lift T1 for G5 and keep it open through G6.

## Boards and firmware

**XIAO RP2040 and ESP32-S3 26.3.25** default to sequential electrodes and a separate DAC bus. For existing wiring set both ELECTRODE_LAYOUT and SEPARATE_DAC_I2C to 0. Remove the XIAO D10 switch before wiring D10 as DAC reset. Teensy and Pico 2 W remain at 26.3.22. Use Configurator **26.2.73** and the matching library.


| Sketch | Hardware and output |
| --- | --- |
| [OpenPipe 2026 Teensy](openpipe_2026_Teensy) | USB MIDI on Teensy LC, 3.5, 3.6, 4.0 and 4.1. Optional Rev D/D2 audio on 4.0 and 4.1. |
| [OpenPipe Pico 2W](pico2w_openpipe_wifi/README.md) | USB MIDI, offline BLE MIDI and self-hosted Wi-Fi Configurator. MPR121, optional breath sensor and six browser sound banks. No DAC. |
| [OpenPipe 2026 XIAO](openpipe_2026_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 ESP32 S3 Mini](openpipe_2026_ESP32_S3_Mini) | USB and BLE MIDI on Waveshare ESP32-S3-Zero (WS-25081), with MPR121 touch, optional XGZP6847A or MPX5010GP breath sensor and optional TLV320DAC3100 headphone audio. |

Install [OPENPIPE2026](libraries/OPENPIPE2026) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

Compile and flash the board sketch in Arduino IDE. Configurator shows the installed version. Firmware downloads and update mode are unavailable.

Set `PRESSURE_SENSOR` in the main sketch to **2** for XGZP6847A (default) or **1** for MPX5010GP. Both sensors require a 10 kΩ series resistor and 15 kΩ from ADC to ground. See the board wiring sheet before connecting. On boards with local audio support, set `USE_DAC` to **0** for MIDI only or **1** for automatic audio detection on supported boards (default).

Audio-capable builds embed six waveform banks. See [samples](samples) for their sources and credits.

## Diagnostics

[ESP32-S3 MIDI test](diagnostics/esp_midi_test/README.md) checks seven direct ESP32 touch inputs. This is a separate diagnostic for native touch wiring, not the MPR121.

## Credits and contributors

- **Xulio Coira** — original OpenPipe developer. Fingering generator and original sound samples used by this continuation.
- **Itai Weissman**, [Dgtal Revival](https://www.dgtalrevival.com/) — Traverso (ca. 1740) recordings, used with permission.
- [Teensycorder](https://www.koopinstruments.com/instrument-projects/teensycorder) was developed by **Michael Koopman of KOOP Instruments**. The original Teensy 3.2 sketch is © 2020 Michael Koopman, licensed under the [GNU GPL version 3 or later](https://www.gnu.org/licenses/gpl-3.0.html). The Picocorder’s Original Teensycorder profile and live chart use his Baroque recorder fingerings.
- **David Jacobs** — further development and maintenance of OpenPipe Chanter 2026.

Existing source copyright notices and licences remain in place. See the library and sample licence files for their terms.
