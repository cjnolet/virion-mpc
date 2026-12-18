# Virion DSP research — first native components

This package contains a validated firmware-container inspector, a reconstructed
DSP loader-memory parser, and small native C++ mathematical reference components.
It is **not a complete synth or an installable MPC/VST3 plugin**.

Read `virion-dsp-findings.md` for evidence, confidence levels, and remaining work.

## Reproduce verification

Requirements: Python 3.9+, `g++` with C++17 support, and your supplied firmware ZIP.
Run from this directory, replacing the example path with your own file:

```bash
python3 verify_analysis.py /path/to/Access-Virus-Ti.zip
```

The verification creates native reference tables, compares all 130 entries with
the reconstructed TI2 firmware, parses all three model command streams, checks
basic native DSP behavior against analytic impulse responses, and rejects six
damaged container/command inputs. Firmware working copies are temporary.

To inspect metadata and retain private working images:

```bash
python3 inspect_firmware.py /path/to/Access-Virus-Ti.zip --output work --private-images
python3 reconstruct_dsp.py work/private/vti_2/command.words --output work/private/vti_2/mapped
```

The `work/private` directory will contain reconstructed firmware. Keep it out of
source releases. This delivered package excludes the uploaded firmware, unpacked
images, firmware tables, presets, raw disassembly, binaries, and downloaded vendor
source. Native lookup tables are regenerated from mathematical formulas.

`native_reference.hpp` has floating-point interpolation and two-stage biquad
building blocks. Its filter takes effective signed coefficients; it does not yet
decode Virus cutoff/resonance settings or reproduce DSP accumulator/scaling modes.

`disassemble.cpp` is an optional analysis wrapper. It requires the DSP56300
project's disassembler sources and headers at the revision in `sources.json`.
It is not needed by the main verification command. Linear disassembly can decode
data as instructions; readable instruction text is not proof of executable code.
