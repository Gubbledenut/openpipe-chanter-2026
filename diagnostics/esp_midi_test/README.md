# ESP32-S3 native touch MIDI test

Standalone capacitive-touch and USB-MIDI scale test for the Waveshare ESP32-S3-Zero. This diagnostic reads the ESP32 native touch pins directly. It cannot test an MPR121 harness. Install the [shared library](../../libraries/OPENPIPE2026) for Configurator communication.

## Sensor-to-note test

- T1 and T2 are ignored; only the seven front-hole sensors are read.
- Cover front holes H1–H7 for MIDI note 60 (C4 / middle C).
- Each additional lifted contact advances one step, whichever hole you lift.
- The expected notes as zero through seven holes are open are C4, D4, E4, F4, G4, A4, B4, C5.
- The test starts only after it sees all seven holes touched, so an all-open hand-off at startup does not play C5.
- The serial output shows which individual sensors are touched, so you can test each pad separately: cover all seven again to restart at C4, then lift a different single pad.

Some DAWs label MIDI note 60 as C3 rather than C4; the transmitted MIDI note number is still 60.

## Upload and connect to GarageBand

1. Open `esp_midi_test.ino` in Arduino IDE. Select **Waveshare ESP32-S3-Zero**, **USB Mode: USB-OTG (TinyUSB)**, and **USB CDC On Boot: Disabled**. Serial diagnostics are opt-in; USB MIDI remains active without CDC logging. For Arduino-ESP32 4.0.0, verify that the S3 touch mapping fix is installed before testing the pads.
2. Upload the sketch with all contacts open. It calibrates for about four seconds after reset.
3. Serial diagnostics are disabled by default to avoid adding USB CDC logging latency. To enable them temporarily, change `#define ESP_MIDI_TEST_SERIAL_DIAGNOSTICS 0` to `1` near the top of the sketch and re-upload; each pad then prints on state changes, with a full raw/baseline/rise snapshot every five seconds. Close Serial Monitor during performance.
4. Connect the ESP32 by USB. This test sketch appears as **OpenPipe2026** and responds to the Configurator's touch queries as well as sending the scale notes. Open the Configurator's sensor display to view H1–H7. In GarageBand, select **OpenPipe2026** as the MIDI input if it is not selected automatically, and create a software-instrument track.

The scale direction is bidirectional: after covering all seven holes to arm at C4, lift holes one at a time to ascend to C5; cover them one at a time to descend back to C4. A sensor must visibly change state in the Configurator for its note change to register.

Touch readings increase on ESP32-S3. Startup baselines use the median of 32 readings to reject transient outliers. This test uses 1% activation and 0.5% release thresholds to recognize the lower touch rises measured on the test hardware. If a pad shows `CH-1`, the core's touch-channel mapping is not active for that GPIO. MIDI status distinguishes an unmounted USB MIDI interface from a note packet that was queued successfully.
