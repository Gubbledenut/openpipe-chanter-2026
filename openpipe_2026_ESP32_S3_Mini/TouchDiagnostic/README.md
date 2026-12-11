# ESP32-S3 nine-pad touch diagnostic

This standalone sketch tests the Waveshare ESP32-S3-Zero touch inputs only. It does not initialize MIDI, play audio, or use fingering tables.

## Run it

1. Open `TouchDiagnostic.ino` in Arduino IDE.
2. Select **Waveshare ESP32-S3-Zero**, USB CDC on boot, and the same patched Arduino-ESP32 4.0.0 core described in the parent folder's README.
3. Keep all brass contacts untouched during startup calibration.
4. Open Serial Monitor at **115200 baud**. It reports every 500 ms; pausing the monitor is not needed.
5. Touch one brass pad at a time. Its entry should change to `TOUCH`, its raw reading and `rise` should increase, and only its corresponding mask bit should appear.

Each line includes the logical mask used by the MIDI firmware: T1 is bit 7, T2 is bit 10, and holes 1–7 are bits 6–0. `CH-1` means the core cannot map that GPIO to a touch channel. A zero baseline or reading indicates that the pad is not producing a usable touch reading.

Startup baselines use the median of 32 readings to reject transient outliers. The diagnostic uses 1% activation and 0.5% release thresholds to detect the weaker touch rises measured on the test hardware. Change `TOUCH_RISE_PERMILLE` or `RELEASE_RISE_PERMILLE` near the top to test other values.
