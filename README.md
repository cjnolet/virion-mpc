# FreqHeads Virion

Virion is an early-stage project for a native synthesizer targeting standalone Akai MPC hardware and desktop VST3, with Virus TI/TI2 preset compatibility and sound matching as development goals.

**There is no installable MPC or VST3 plugin yet.** A portable native synth prototype now renders audio offline. It includes 16 voices, two oscillators per voice, sine/saw/pulse waveforms, an ADSR amplitude envelope, a resonant lowpass, sustain and pitch bend. Virus preset compatibility, exact sound matching and reduced MPC CPU usage have not been demonstrated.

## Build the synth prototype

Requires Make and a C++17 compiler; no firmware or plugin SDK is needed:

```sh
make test
make demo
```

Listen to `build/virion-demo.wav`. See [engine controls, integration and limitations](docs/engine.md).

## Progress

- Parsed the supplied TI, TI2, and Snow update containers and complete DSP boot command streams.
- Reconstructed initial P/X/Y/shared DSP memory maps.
- Identified linear interpolation and a two-stage biquad filter structure through static instruction analysis.
- Recreated exponential and square-root lookup tables from formulas: all 130 entries match the inspected TI2 firmware exactly.
- Added native interpolation/biquad reference code and analytic signal checks.
- Designed six desktop pages and standalone MPC touchscreen concepts using the **Virion** name.
- Implemented an original native synth engine and deterministic offline WAV renderer, with automated audio and lifecycle checks.

See the [DSP findings](docs/research/virion-dsp-findings.md) and [recorded verification](docs/research/verification.json). Interface concept images remain in the separately saved design files; no production GUI is included here.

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
| `include/virion/` | Portable synth engine, independent of firmware research |
| `tests/`, `tools/` | Engine checks and WAV renderer |
| `docs/engine.md` | Build, controls, CPU implications and host integration contract |
| `research/` | Reproducible parsers, native reference components, validation, upstream source manifest |
| `docs/research/` | Findings, initial inspection, loader metadata, validation results |

## Next milestones

1. Add parameter smoothing, preset serialization and sample-accurate MIDI host adapters to the native engine.
2. Integrate MPC/VST3 wrappers and the Virion interfaces; benchmark on actual MPC hardware.
3. Continue tracing Virus filter coefficient generation, scaling, rounding and oscillator parameter mappings.
4. Compare single oscillator/filter patches with a running reference engine before claiming sound compatibility.
5. Implement Virus preset import, remaining synthesis modes, modulation and effects incrementally.

Firmware, preset payloads, waveform dumps, raw disassembly, compiled binaries and downloaded vendor source are excluded from this repository. Generated interface images are mockups; MPC host framing remains illustrative until verified on a running device.
