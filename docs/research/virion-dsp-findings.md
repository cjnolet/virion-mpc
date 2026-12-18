# Virion: DSP parsing and first native components

December 18, 2026

## Outcome

The uploaded release can now be parsed beyond its file directory into DSP
bootstrap instructions and initial DSP memory. Static instruction analysis has
identified a linear-interpolation pattern and a two-stage recursive filter
kernel, and mathematical generation reproduces two lookup tables exactly.

This is an initial implementation milestone. It does not establish complete
Virus sound equivalence, working preset playback, or lower CPU usage on an MPC.

## Verified loader reconstruction

The record layout was checked against Gearmulator's published loader, then
implemented in independent Python analysis utilities. In all three model images:

- The reconstructed F image is 1,048,576 bytes.
- Fifteen DSP word blocks have the expected descending IDs, 14 through 0.
- The bootstrap contains 71 24-bit words and loads at DSP P address `0x000100`.
- Disassembly shows that it relocates itself to `0x080000` before loading the main image.
- The following command stream parses completely into 17 records, ending with an entry jump to `0x000D0C`.

| Model | Command-stream words | Initially loaded internal P words | Shared external words |
| --- | ---: | ---: | ---: |
| TI | 163,097 | 4,684 | 167,501 |
| TI2 | 163,097 | 4,684 | 167,501 |
| Snow | 163,040 | 4,690 | 167,438 |

The TI and TI2 bootstrap and following DSP command streams are byte-for-byte
identical in this upload. Their complete F images differ, so this does not mean
that every controller resource or the two hardware configurations are identical.

The bootstrap dispatches records to P, X, and Y writes. A fourth write form
expands two packed 12-bit sample values from each incoming word into two 24-bit
Y-memory values. The emulator model bridges P/X/Y external memory at `0x020000`;
therefore a large block written through X can contain executable P code too.

## Findings and confidence

All addresses below are **DSP word addresses**, not byte offsets in the ZIP or
update container. Routine identities derive from static disassembly; no running
firmware trace was captured in this session.

| Component | Address | Evidence | Confidence / remaining work |
| --- | --- | --- | --- |
| Linear interpolation | P `0x0001A8–0x0001B3` | Loads neighboring Y values; accumulates the first value minus its fractional product plus the next value's fractional product. | High confidence in `a + f*(b-a)` structure. Fractional scaling and accumulator behavior need execution tests. |
| Exponential lookup table | shared `0x05BA8A–0x05BACA` | 65 consecutive entries equal the Q1.23-rounded values of `2^(i/64 - 1)`, for `i=0..64`. | Verified: all 65 entries match the native generator exactly. This is table equivalence, not a complete exponential-routine proof. |
| Square-root lookup table | shared `0x05BACB–0x05BB0B` | 65 consecutive entries equal the Q1.23-rounded values of `sqrt(i/64)`. A nearby routine uses normalization and table interpolation. | Verified: all 65 table entries match exactly. Surrounding normalization still needs numeric testing. |
| Two-stage recursive filter | P entry `0x000AC5`, processing loop `0x000AD9–0x000AE6` | Two consecutive five-product sums, delay-state updates, ten coefficient positions and circular buffers. | High confidence in cascaded biquad structure. Specific filter-mode assignment, coefficient generation, rounding and saturation are not yet proved. |
| Waveform-data storage | shared `0x040082–0x0453BD` | Loader expands 10,654 packed input words into 21,308 values; every expanded value has 12 zero low bits. Initial values follow a quantized sinusoid closely. | Storage/packing verified; complete waveform identities and playback addressing remain unresolved. |
| Wave selection descriptor access | shared code near `0x04FD07` and `0x04FD22` | Two similar paths select paired descriptors in the `0x040002–0x040081` region and update separate state structures. | Candidate oscillator-selection paths; not yet definitively assigned to oscillator modes or UI parameters. |

For both lookup generators, the integer conversion is rounding to the nearest
Q1.23 value, with the positive endpoint limited to `0x7FFFFF`. The exact table
comparison passed for the supplied TI2 image on this build environment.

## Filter interpretation

Ignoring DSP scaling and quantization, each five-product section has the
mathematical shape:

`y[n] = b0*x[n] + b1*x[n-1] + b2*x[n-2] + f1*y[n-1] + f2*y[n-2]`

The second section receives the first section's output. Feedback coefficients
here are signed values; they are not conventional positive denominator
coefficients that should automatically be subtracted.

The actual routine explicitly sets status-register scaling bit S1 and uses
rounded multiply-accumulate instructions. Those details affect gain, clipping
and state updates. A conventional floating-point biquad with raw firmware
coefficients is therefore **not an established exact port**. The native reference
accepts effective mathematical coefficients and deliberately makes no claim of
matching those numeric details yet.

## Deliverable code

The accompanying source package includes:

- `inspect_firmware.py`: checks the outer and nested containers, validates record counters, and reconstructs the packed F/S/P files when explicitly requested.
- `reconstruct_dsp.py`: interprets bootstrap load commands and builds initial P/X/Y/shared memory maps.
- `native_reference.hpp`: formula-generated exponential/square-root tables, linear interpolation, and floating-point biquad/cascade building blocks.
- `verify_native.cpp` and `verify_analysis.py`: analytic signal checks and comparison against the supplied firmware.
- `disassemble.cpp`: optional analysis wrapper for the external DSP56300 disassembler.
- `sources.json`: upstream paths, revisions and blob identifiers used in this analysis.

The source package contains no uploaded firmware, factory preset bytes,
reconstructed firmware images, raw disassembly, compiled binaries, or copied
vendor source. The native lookup tables are generated from formulas rather than
embedded firmware arrays.

## Validation performed

- All three command streams parse completely; memory reconstruction agrees with the separately produced working maps.
- Native C++ reference components compile with C++17 and warnings treated as errors.
- All 130 generated lookup entries match the supplied TI2 firmware exactly: maximum integer error zero.
- Interpolation and bounds checks pass.
- A recursive-filter impulse matches the analytic sequence `1, 1/2, 1/4, ...`.
- Two cascaded FIR sections match the analytic impulse `1, 1, 1/4, 0, ...`.
- State reset and six malformed-input rejection cases pass.

The analytic filter checks verify the new reference code, **not** equivalence to
the Virus filter. No audio comparison, DSP timing validation, MPC execution,
polyphony test, or CPU benchmark has been performed.

## Next reconstruction target

Trace the filter coefficient-generation path and determine the S1/rounding
behavior with controlled input/state values. In parallel within the implementation,
follow the waveform descriptor paths into the phase accumulator and sample
interpolator. The next audio milestone should be a single initialized oscillator
through one identified filter mode, compared against the same patch/MIDI in a
running reference engine. HyperSaw detune distributions, wavetable morphing,
modulation scheduling and effects remain later work.

## Primary code references

- [Gearmulator update unpacker](https://github.com/dsp56300/gearmulator/blob/main/source/axel/virusLib/unpacker.cpp)
- [Gearmulator DSP ROM loader](https://github.com/dsp56300/gearmulator/blob/main/source/axel/virusLib/romfile.cpp)
- [Gearmulator DSP initialization](https://github.com/dsp56300/gearmulator/blob/main/source/axel/virusLib/dspSingle.cpp)
- [DSP56300 disassembler at the pinned dependency revision](https://github.com/dsp56300/dsp56300/blob/f0c3a00c85615a59af8d0b32f1927616b22f9dbd/source/dsp56kEmu/disasm.cpp)

Exact fetched blob identifiers are recorded in `sources.json`; the main-branch
links above may change after this report.
