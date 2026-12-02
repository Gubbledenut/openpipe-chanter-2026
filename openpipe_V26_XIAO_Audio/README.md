# OHMI V26 XIAO Audio

The sketches share the local [OPENPIPEV26 Arduino library](../libraries/OPENPIPEV26). Arduino IDE loads it via the OPENPIPEV26 link in the sketchbook libraries folder. On another computer, install that library folder in the Arduino sketchbook’s `libraries` directory. For CLI builds, pass `--libraries ../libraries` from this sketch folder. To edit the fingering tables, update the shared `fingerings.py` and run `python3 ../libraries/OPENPIPEV26/fingerings.py` before compiling.

USB MIDI and standalone stereo headphone playback from the same fingering events. USB-C powers the XIAO from a computer or a power bank. The local headphone mix does not require a connected MIDI host.

## Wiring and controls

Open [XIAO Audio pinout](XIAO-Audio-Pinout.svg) for the XIAO, MPR121, TLV320DAC3100 and two B10K linear potentiometers. Use the DAC breakout's 3.5 mm jack. Turn the master knob down before the first test. The mix is mono on both channels. The second knob controls drone level for Smallpipes and Classic eChanter Highland or note attack (about 3–50 ms) for Tenor Recoder.

OHMI Highland is the default. In the legacy presets, the E5 ON pad gates the drone and chanter. In OHMI Highland, a valid fingering starts the drone, which continues for up to 120 ms after the last valid fingering before fading. E5 is finger 4 in that preset.

## USB MIDI pot controls

By default, the master pot also sends CC7 (channel volume) and the second pot sends CC1 (modulation). The knob positions are sent when USB MIDI connects and again as values change. Set `MIDI_SECOND_POT_CC` to `73` for attack on supported instruments, or set `SEND_MIDI_POTS` to `false` for local controls only. The receiving software instrument determines how it responds.

## Build and upload

Use Arduino-Pico, select **Seeed XIAO RP2040**, and set **Tools → USB Stack → Adafruit TinyUSB**. Install **Adafruit TLV320 I2S** and **Adafruit BusIO** through Arduino Library Manager. Arduino-Pico supplies I²S, Wire and TinyUSB. This build uses Arduino-Pico 5.5.0 and Adafruit TLV320 I2S 1.0.1.

For the first Arduino upload, hold **BOOT** while connecting USB and select **UF2 Board** under **Tools → Port**. Subsequent Arduino uploads can use the board's USB serial port. To use the compiled UF2, hold BOOT while connecting USB and copy the file onto **RPI-RP2** in Finder. The board restarts automatically.

## Samples

Generate the selected bank locally before compiling. Follow the [sample preparation instructions](../README.md#build-an-audio-sketch). Smallpipes recordings are credited to BlueIce Mike.

## Classic eChanter Highland

Select `CLASSIC_ECHANTER_HIGHLAND` under `AUDIO_SAMPLES` in the main sketch. It uses the original eChanter v3.1 Highland chanter and drone loops. The single drone follows the chosen fingering preset’s tonic in octave 2. Use the second pot to set its level or turn it fully down to mute it. This option is independent of the selected fingering. The source waveforms are credited in `ClassicHighlandSamples.cpp`.
