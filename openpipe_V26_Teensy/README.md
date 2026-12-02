# Flash openpipe_V26_Teensy from a HEX file

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

Use a HEX built for **Teensy 4.0** with **USB Type → MIDI** and the fingering preset you want. These settings are built into the HEX.

1. Connect the Teensy 4.0 with a USB data cable. If other Teensy boards are connected, unplug them first.
2. Open **Teensy Loader**, choose **File → Open HEX File**, and select the compiled file.
3. Turn on **Auto**, then briefly press and release the Teensy's physical **Program** button.
4. Wait for Teensy Loader to finish programming and reboot the board.

## Export a fresh HEX

In Arduino IDE, open `openpipe_V26_Teensy.ino`, select the desired fingering, and set **Board → Teensy 4.0** and **USB Type → MIDI**. Choose **Sketch → Export Compiled Binary** to generate the HEX.

[PJRC Teensy Loader guide for Mac](https://www.pjrc.com/teensy/loader_mac.html)

See [CHANGELOG.md](CHANGELOG.md) for the revision history.
