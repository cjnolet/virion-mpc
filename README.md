# FreqHeads Virion

Virion is a faithful recreation of the Virus TI DSP for native CPU platforms on x86 and ARM architectures, targeting standalone Akai MPC hardware and desktop VST3. Its goal is to provide the same level of sonic closeness as DSP emulators like OSTirus at a fraction of the CPU cost. Virion can also read and write Virus TI patches.

**There is no installable MPC or VST3 plugin yet.** Current work consists of firmware-format research, native mathematical reference components, and interface concepts. Exact sound matching and reduced MPC CPU usage have not been demonstrated.

## Progress

- Parsed the supplied TI, TI2, and Snow update containers and complete DSP boot command streams.
- Reconstructed initial P/X/Y/shared DSP memory maps.
- Identified linear interpolation and a two-stage biquad filter structure through static instruction analysis.
- Recreated exponential and square-root lookup tables from formulas: all 130 entries match the inspected TI2 firmware exactly.
- Added native interpolation/biquad reference code and analytic signal checks.
- Designed six desktop pages and standalone MPC touchscreen concepts using the **Virion** name.

See the [DSP findings](docs/research/virion-dsp-findings.md), [recorded verification](docs/research/verification.json), and [design concepts](docs/design/README.md).

## Run native checks

Requires a C++17 compiler:

```bash
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic research/verify_native.cpp -o build/verify-native
./build/verify-native
```

The executable runs analytic checks and prints two generated lookup tables. It does not run the original firmware.

## Reproduce firmware comparison

Requires Python 3.9+, g++, and your own compatible firmware archive:

```bash
python3 research/verify_analysis.py /path/to/Access-Virus-Ti.zip
```

The full check compares all 130 generated lookup entries with the supplied image, parses all three model command streams, and rejects malformed inputs. Firmware working copies use a temporary directory. The recorded results apply to the inspected release, whose embedded version text is 5.1.7.00.

## Repository contents

| Path | Contents |
| --- | --- |
| `research/` | Reproducible parsers, native reference components, validation, upstream source manifest |
| `docs/research/` | Findings, initial inspection, loader metadata, validation results |
| `docs/design/` | Desktop and standalone MPC visual concepts |

## Next milestones

1. Trace filter coefficient generation and match DSP scaling, rounding, and saturation.
2. Reconstruct an oscillator phase/sample path and its parameter mappings.
3. Compare a single oscillator/filter patch with a running reference engine.
4. Implement preset import, remaining synthesis modes, modulation and effects incrementally.
5. Integrate and benchmark the engine on MPC; implement the touchscreen and desktop interfaces.

Firmware, preset payloads, waveform dumps, raw disassembly, compiled binaries and downloaded vendor source are excluded from this repository. Generated interface images are mockups; MPC host framing remains illustrative until verified on a running device.
