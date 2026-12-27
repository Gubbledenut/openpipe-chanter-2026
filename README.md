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
| [OpenPipe Pico 2W](pico2w_openpipe_wifi/README.md) | USB MIDI, offline BLE MIDI and self-hosted Wi-Fi Configurator. MPR121, optional breath sensor and six browser sound banks. No DAC. |
| [OpenPipe 2026 XIAO](openpipe_2026_XIAO) | USB MIDI on Seeed Studio XIAO RP2040, with optional TLV320DAC3100 audio. |
| [OpenPipe 2026 ESP32 S3 Mini](openpipe_2026_ESP32_S3_Mini) | USB and BLE MIDI on Waveshare ESP32-S3-Zero (WS-25081), with MPR121 touch, optional XGZP6847A or MPX5010GP breath sensor and optional TLV320DAC3100 headphone audio. |

Install [OPENPIPE2026](libraries/OPENPIPE2026) in your Arduino sketchbook’s `libraries` directory. Follow the README for the sketch you’re building.

## Fingering charts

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
| OHMI Highland | [SVG](docs/fingering-charts/Ohmi_Highland_fingering.svg) | [PDF](docs/fingering-charts/Ohmi_Highland_fingering.pdf) |
| Soprano Recorder (Single Holes) | [SVG](docs/fingering-charts/Soprano_Recorder_Single_Holes_fingering.svg) | [PDF](docs/fingering-charts/Soprano_Recorder_Single_Holes_fingering.pdf) |
| Säckpipa | [SVG](docs/fingering-charts/Sackpipa_fingering.svg) | [PDF](docs/fingering-charts/Sackpipa_fingering.pdf) |
| Uilleann Pipes | [SVG](docs/fingering-charts/Uilleann_Pipes_fingering.svg) | [PDF](docs/fingering-charts/Uilleann_Pipes_fingering.pdf) |
| Northumbrian Smallpipes (High G) | [SVG](docs/fingering-charts/Northumbrian_Smallpipes_High_G_fingering.svg) | [PDF](docs/fingering-charts/Northumbrian_Smallpipes_High_G_fingering.pdf) |
| Musette de Cour (Six-Finger Tonic) | [SVG](docs/fingering-charts/Musette_de_Cour_Six_Finger_Tonic_fingering.svg) | [PDF](docs/fingering-charts/Musette_de_Cour_Six_Finger_Tonic_fingering.pdf) |
| OHMI Highland (7-hole) | [SVG](docs/fingering-charts/Ohmi_Highland_7_Hole_fingering.svg) | [PDF](docs/fingering-charts/Ohmi_Highland_7_Hole_fingering.pdf) |
| Picocorder V8 | [SVG](docs/fingering-charts/Picocorder_V8_fingering.svg) | [PDF](docs/fingering-charts/Picocorder_V8_fingering.pdf) |
| Original Teensycorder | [SVG](docs/fingering-charts/Teensycorder_Original_fingering.svg) | [PDF](docs/fingering-charts/Teensycorder_Original_fingering.pdf) |
| Single Hole Recorder | [SVG](docs/fingering-charts/Teensycorder_single_fingering.svg) | [PDF](docs/fingering-charts/Teensycorder_single_fingering.pdf) |

Gaita Galega keeps its original B4–C7 fingerings. The added C#7–C8 patterns use T1 and hole 1 open; T2 remains the ON switch.

**OHMI Highland (7-hole)** uses the original OHMI notes with T1 and front holes 1–4 (MPR121 E9, E10, E6, E7 and E4). The original OHMI Highland mapping remains unchanged.

**Northumbrian Smallpipes (High G)** has a sounding G5 tonic. Fully closed silences the chanter while T2 is held. The chart staff is written an octave below sounding pitch.

**Musette de Cour (Six-Finger Tonic)** spans F4–G6 with a G4 tonic and G2 drone. Hold T2 to play. Cover hole 7 only for low F4. Lift T1 for G5 and keep it open through G6.

## OpenPipe 2026 Configurator

Web Configurator **26.2.52** supports English, Spanish, French and German. It follows the browser’s preferred languages by default. Use the **Language** menu to choose another language or return to **Automatic**.

**OpenPipe Pico 2W chanter** — Use USB to read the password under **Wireless**. Join **OpenPipe Pico 2W** and open **http://192.168.4.1/** for the onboard page, or connect its BLE MIDI port to the offline Configurator. See [setup and wiring](pico2w_openpipe_wifi/README.md).

**PicoRecorder nRF** (PicoRFplus_Recorder v15.20) — USB and BLE MIDI support the optional MPU6050, ICM-20689 and BNO055 on D4/D5. Connect with the sensor fitted, open **Motion control**, calibrate at rest, then enable and save. If detection fails, open Motion control and choose Scan again with the instrument idle to see the I²C addresses and chip IDs. The joystick is independent. Motion starts off. SW5 pauses and SW6 recalibrates by default when enabled.

**Pico 2W Wireless** (Pico2w_Recorder v15.18) — Connect by USB MIDI and expand **Wireless** to reveal the device password or select a startup mode. Save the mode and power cycle to switch. Choose **All connections** for simultaneous USB MIDI, Bluetooth MIDI and Wi-Fi. Existing saved modes are preserved. For Wi-Fi, join **Pico2w WIFI** and open **http://192.168.4.1/** on the connected phone. Tap **Speaker muted** on the local page to play Traverso through the browser. USB MIDI stays available in every mode. Expand **Thumb joystick** on supported builds, calibrate with the stick released, enable it and choose **Save joystick as default**. With an MPU6050 or BNO055 connected at startup, expand **Motion control**, hold still and calibrate, then enable and apply. Save motion as default to retain the reference and assignments. Motion starts off. While enabled, SW5 pauses motion and SW6 recalibrates by default. Quick gestures have a separate enable checkbox. BNO055 adds optional nine-axis compass heading. Select Set sensor mode, wait for Ready, then recalibrate and save. Other recorder sketches and chanters keep their normal controls.

**Apply all changes** appears when recorder edits are pending. It sends them together for the current session. Use **Save as startup** to keep them after power-off.

In **Fingering Setup**, **Apply** changes the profile until restart. **Set as default** saves it together with the recorder’s currently applied settings. To see the live chart, expand **Fingering Chart**. In the contact strip, the upper dot of a pair is the left pad and the lower dot is the right pad. The chart highlights the matched fingering.

Recorder firmware v14 adds Single Hole Recorder. Each lower hole accepts either pad or both. The recorder uses MIDI channel 1. In recorder settings, assign SW5 through SW8 to the existing actions, momentary MIDI CC or MIDI Panic. Choose Save as startup to keep assignments after power down. Earlier recorder firmware keeps its original controls.

**Audio engine** — Standard is selected each time the page opens. In supported secure browsers choose Enhanced to try AudioWorklet playback with band-limited interpolation, smoothed pitch and gain, and short crossfades. Switch during a held note to compare the same samples, tuning and level. Browser audio changes only. MIDI output and the instrument’s own Wi-Fi page are unchanged. If Enhanced cannot start the player returns to Standard.

**Sample rate** — Auto lets the browser choose its rendering rate. Choose 44.1, 48 or 96 kHz with either engine. Changing rate during playback briefly restarts browser audio. The browser rate shown is the AudioContext rate. The operating system may resample again for the output device. Source samples and firmware timing remain unchanged.

For PicoRecorder, try **Android · 48 kHz** with either engine. It requests 48 kHz and reduces recorder gain by 6 dB. Standard uses 12 ms crossfades and reuses sample buffers. Enhanced uses a 4 ms gain smoothing time constant. Repeated updates of a held note preserve its position. Choose Auto to return to normal playback. This setting applies to Configurator only.

**Offline playback** — Open Configurator online and wait for **Offline ready**. Install the app if offered or bookmark the page. Use the same browser profile offline. The app saves its interface, sound banks and SVG charts locally. To update, visit online and reopen after closing all Configurator windows.

**Direct Bluetooth** — In Configurator 26.2.42 or later, use **Connect Bluetooth** in a browser that offers Web Bluetooth, such as supported Chrome installations on Android or Mac. First enable **All connections** or **Bluetooth MIDI** on the instrument and power cycle if changed. Disconnect any other Bluetooth MIDI app or computer using it. Allow Bluetooth access, select **Pico 2W Wireless BLE MIDI** or **OpenPipe Pico 2W BLE MIDI** and turn on the speaker. The direct connection belongs to the browser. Choose **Disconnect Bluetooth** to return to system MIDI. The button is hidden when the browser lacks Web Bluetooth. The onboard Wi-Fi page uses its own connection.

**USB or system MIDI** — Use **Connect MIDI** and permit MIDI and SysEx access. On Mac you can connect the instrument in Audio MIDI Setup first to make its MIDI port available to other applications. Use USB to read the Wi-Fi password or change the radio mode in Configurator.

[Open Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/)

Flash the configuration-enabled sketch once. Open the configurator in desktop Chrome or Edge and allow MIDI access. Connect by USB and select **OpenPipe2026**; the ESP32 can also use its **OpenPipe** BLE MIDI port. On macOS, pair BLE MIDI from **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration** before refreshing the Configurator. **Apply** changes the active fingering; **Save as startup preset** stores it on the board.

The live chart follows the active preset and highlights every matching column, including alternatives that overlap. It shows finger positions independently of breath or T2 activation. The reference image follows the selected preset before it is applied. Open it at full size to see more detail. Both OHMI presets share the same notes but use different physical sensor mappings.

With firmware 26.3.9, select and **Save layout** as Standard or OHMI before choosing a fingering. Standard offers the usual fingerings plus OHMI Highland (7-hole); OHMI offers the original OHMI Highland mapping. Saving a layout also saves the current compatible fingering as the startup preset; if it is incompatible, the firmware selects and saves Gaita Galega for Standard or OHMI Highland for OHMI. Earlier saved settings are preserved on upgrade until a layout is saved; until then the full list remains available. ESP32 firmware 26.3.14 displays an inferred layout based on the loaded fingering until a layout is explicitly saved. Older firmware cannot enforce layouts.

On ESP32 builds supporting activation storage, **Apply activation** changes Touch/Breath for the current session and **Save activation** remembers it for startup. Leave the breath sensor at rest during startup when Breath is saved. Older firmware resets to Touch and does not show Save activation.

### Adjusting breath sensitivity

Firmware 26.3.18 and Configurator 26.2.46 add two controls under Activation. Select **Breath** and **Apply activation** with the sensor at rest. The live reading is the increase in millivolts at the board input above the resting voltage. Recorder ADC values use a different scale.

1. Blow gently. Set **Breath onset** just below the lowest reading you want to trigger a note, above any idle noise.
2. Blow as hard as feels comfortable. Use that reading for **Full breath**. Lower values reach maximum MIDI expression sooner. Use whole numbers from 5 to 2500 mV with full breath higher than onset.
3. Choose **Apply breath** to try both values. **Save breath as default** applies and stores both across power cycles. **Save activation** separately to start in Breath mode.
4. **Load sensor defaults** fills the fields. Apply or save to use them. XGZP6847A starts at 44 / 889 mV and MPX5010GP at 25 / 500 mV. With the 0–2.5 kPa XGZP6847A, the same settings need roughly half the pressure of the 0–5 kPa model. Saved values are tied to the sensor family.

Settings travel directly between the browser and chanter over USB MIDI, or BLE MIDI where supported. Teensy and XIAO RP2040 use USB MIDI. The Configurator checks connected MIDI outputs with a read-only identification request and shows verified chanters as **OpenPipe2026**; this may take a few seconds. Other devices keep their original names, and the board model and firmware remain visible after connection. Audio-capable firmware exposes its embedded sample banks; MIDI-only boards use the browser's local audio preview.

The Configurator still recognizes earlier Pico 2 W and XIAO nRF52840 Plus chanter builds.

For repository maintainers, the configurator is a static page under [`docs/`](docs). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge. When revising a chart, update the editable SVG and printable PDF together in `docs/fingering-charts/`.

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

Firmware 26.3.17 retires Cornemuse du Centre (16 pouces). Preset ID 9 remains reserved. Existing Standard instruments with this preset saved start on Gaita Galega. The Configurator retains the historical Gaita chart for Teensy 26.3.11.

The Low G Chanter (Seven-Finger Tonic) and Grande Cornemuse (20 pouces) presets were removed in 26.3.11. If either was saved as the startup preset, the firmware falls back to the sketch's default fingering, or the layout's default if that is incompatible.

### Local tuning

Choose a **Chanter tonic** from C4 through B5 beside the sample-bank selector.
This transposes the local chanter and, unless independently changed, retunes the drone to two octaves below it.
Choose a **Drone note** from C1 through B4 to tune the drone independently.
Choose **Reset tuning** to restore the active fingering’s default tonic and matching drone. Applying a different fingering also clears both overrides; they reset on restart too. USB MIDI pitch follows the fingering.

Independent drone tuning on the board requires firmware compiled from the updated source; older firmware continues to use the tonic-derived drone. MIDI-only boards can use the control for computer playback without updating firmware.

### Live note and speaker preview

With your chanter connected by USB or supported BLE MIDI, **Playing now** shows the sounding note by name and on a treble staff. The staff shifts whole octaves so the tonic appears in the C4–B4 octave; note names and sound retain their actual octave. The speaker toggle plays the selected sample bank through your computer. It starts muted. MIDI-only boards use browser audio and keep sample and tonic settings local to the page.

**Toneholes/ Sensors** shows raw touch indicators, including touches that produce silence. This display needs the current firmware.

### Compile and upload firmware

Open the sketch for your board in Arduino IDE and follow its build and upload instructions. Audio-capable builds start with the Great Highland Bagpipe bank.

### Firmware numbering

Gaita Galega adds C6 with only hole 2 covered among the upper holes and holes 4–7 optional. For B♭6 cover holes 2–5 only. Both use an open thumb and the normal T2 activation. Note names assume a C5 tonic.

Pico 2 W, Teensy, XIAO RP2040 and ESP32-S3 report **26.3.18**. In Configurator 26.2.39, expand Latency to set the note stability interval to 32, 48, 64, 128 or 256 sample equivalents at 44.1 kHz. Each selection resets the transition hold to 20, 25, 30, 40 or 55 ms respectively. Changes apply immediately until restart (default 64 and 30 ms). Sensor polling and audio output add time. Gate release bypasses the hold.

Compile and flash the board sketch in Arduino IDE. Configurator shows the installed version. Firmware downloads and update mode are unavailable.

Set `PRESSURE_SENSOR` in the main sketch to **2** for XGZP6847A (default) or **1** for MPX5010GP. Both sensors require a 10 kΩ series resistor and 15 kΩ from ADC to ground. See the board wiring sheet before connecting. On the other boards, set `USE_DAC` to **0** for MIDI only or **1** for automatic audio detection on supported boards (default).

Audio-capable builds embed six waveform banks; see [samples](samples) for their sources and credits.

## Diagnostics

[ESP32-S3 MIDI test](diagnostics/esp_midi_test/README.md) checks seven direct ESP32 touch inputs. This is a separate diagnostic for native touch wiring, not the MPR121.
