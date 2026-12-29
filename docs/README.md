# OpenPipe and PicoRecorder Configurator

[Launch Configurator](https://gubbledenut.github.io/openpipe-chanter-2026/) · [App changelog](CHANGELOG.md)

Choose the guide for your instrument. The connected firmware determines which settings appear.

| Instrument | Guide |
| --- | --- |
| [OpenPipe Chanter](../README.md) | 4-hole and 7-hole chanter layouts, breath, live fingering, sound banks, tonic and drone |
| [PicoRecorder](https://github.com/Gubbledenut/PicoRecorder_2026#configurator) | Recorder fingerings, switches, joystick, motion and six browser sample sets |

## USB and system MIDI

1. Connect the instrument with a USB data cable and open Configurator in Chrome or Edge.
2. Choose **Connect MIDI**, allow MIDI and SysEx access and select the instrument. Wait for identification before changing settings.
3. Enable the speaker for browser playback. It starts muted. Use the instrument guide above to save settings.

Configurator checks MIDI outputs with a read-only identification request. Verified chanters appear as **OpenPipe2026**. Other devices keep their MIDI names. Use USB to read Wi-Fi passwords or change radio modes on supported boards.

## Bluetooth

On macOS, open **Audio MIDI Setup → Window → Show MIDI Studio → Bluetooth Configuration**. Connect the instrument, refresh Configurator and choose **Connect MIDI** for the system port.

**Direct Bluetooth** — In Configurator 26.2.42 or later, use **Connect Bluetooth** in a browser that offers Web Bluetooth, such as supported Chrome installations on Android or Mac. First enable **All connections** or **Bluetooth MIDI** on the instrument and power cycle if changed. Disconnect any other Bluetooth MIDI app or computer using it. Allow Bluetooth access, select **Pico 2W Wireless BLE MIDI** or **OpenPipe Pico 2W BLE MIDI** and turn on the speaker. The direct connection belongs to the browser. Choose **Disconnect Bluetooth** to return to system MIDI. The button is hidden when the browser lacks Web Bluetooth. The onboard Wi-Fi page uses its own connection.

## Offline use

**Offline playback** — Open Configurator online and wait for **Offline ready**. Install the app if offered or bookmark the page. Use the same browser profile offline. The app saves its interface, sound banks and SVG charts locally. To update, visit online and reopen after closing all Configurator windows.

## Browser audio

**Chanter stop delay** in Settings keeps the browser melody sounding briefly after MIDI Note Off. It starts at 12 ms and is adjustable from 0 (off) to 50 ms. A new note starts immediately. The same note returning within the delay continues without another attack. Reduce the delay for crisper repeated notes. This setting is shared locally by OpenPipe, PicoRecorder and WARBL and does not change outgoing MIDI, hardware audio or the firmware hold time.

Expand **Settings** in the active instrument view for **Audio engine** and **Sample rate**. Supported chanters and recorders also show **Latency** directly in Settings. It changes note stability timing independently of the browser sample rate.

**Chanter drones** — Enable the speaker and expand Audio. The bass drone keeps its existing settings. For Drone 2 or 3, select a note, click Apply and raise its level. Mute remembers that level. Choose No note and click Apply to clear a voice. Both extra drones use the selected bank in the browser only. They reset to No note and 0% when you reconnect or reset tuning. No firmware update is needed for these two voices.

**Recorder playback** — Turn on the speaker and choose a sample set. Change it while holding a note to compare sounds. The melody and drone have separate level sliders. The drone starts muted on every connection. Choose a drone note (initially C3) and raise its slider to hear it while playing. Return it to 0% for melody alone. These controls affect browser audio only.

**Audio engine** — Standard is selected each time the page opens. In supported secure browsers choose Enhanced to try AudioWorklet playback with band-limited interpolation, smoothed pitch and gain, and short crossfades. Switch during a held note to compare the same samples, tuning and level. Browser audio changes only. MIDI output and the instrument’s own Wi-Fi page are unchanged. If Enhanced cannot start the player returns to Standard.

**Sample rate** — Auto lets the browser choose its rendering rate. Choose 44.1, 48 or 96 kHz with either engine. Changing rate during playback briefly restarts browser audio. The browser rate shown is the AudioContext rate. The operating system may resample again for the output device. Source samples and firmware timing remain unchanged.

## Language

Configurator supports English, Spanish, French and German. It follows the browser’s preferred languages by default. Use the **Language** menu to choose another language or return to **Automatic**.

## Maintaining the shared app

For repository maintainers, the configurator is a static page under [`docs/`](./). In GitHub **Settings → Pages**, choose **Deploy from a branch**, then select **main** and **/docs**. To run it locally, serve the folder with `python3 -m http.server 8000 --directory docs` and open `http://localhost:8000` in Chrome or Edge. When revising a chart, update the editable SVG and printable PDF together in `docs/fingering-charts/`.

Record browser changes in [the app changelog](CHANGELOG.md). Keep board releases and playing instructions in the relevant instrument repository. Link to the other guide when a feature needs both a browser and a firmware update.

## Credits

- **Xulio Coira** — original OpenPipe developer. Fingering generator and original sound samples used by this continuation.
- **[The Bate Collection, University of Oxford](https://www.bate.ox.ac.uk/soundfonts)** — Bressan Alto recorder, retuned to A440 and adapted into 32 level-matched loops in `bressan-a440.json`. The recordings are separate from the software licence. Confirm non-commercial redistribution terms before publication.
- **Itai Weissman**, [Dgtal Revival](https://www.dgtalrevival.com/) — Traverso (ca. 1740) recordings, used with permission.
- [Teensycorder](https://www.koopinstruments.com/instrument-projects/teensycorder) was developed by **Michael Koopman of KOOP Instruments**. The original Teensy 3.2 sketch is © 2020 Michael Koopman, licensed under the [GNU GPL version 3 or later](https://www.gnu.org/licenses/gpl-3.0.html). The Picocorder’s Original Teensycorder profile and live chart use his Baroque recorder fingerings.
- **David Jacobs** — further development and maintenance of OpenPipe Chanter 2026.
