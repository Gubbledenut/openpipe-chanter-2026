# Original OpenPipe sample bank sources

These files are copied from Xulio Coira’s 2017 OpenPipeLibrary example E02_Samples.
The original generator carries a GPL-3.0-or-later notice. See LICENSE.

The firmware sketches embed signed 16-bit conversions of the 44.1 kHz
waveforms. The embedded files can build independently of this folder.

`generate_traverso.py` generates the shared Traverso loops from the separately
supplied 44.1 kHz WAV recordings by Itai Weissman of
[Dgtal Revival](https://www.dgtalrevival.com/), used with permission. The
recordings are not included here. Run it with the WAV folder and output path
`libraries/OPENPIPE2026/src/TraversoSamples.h` as arguments.
