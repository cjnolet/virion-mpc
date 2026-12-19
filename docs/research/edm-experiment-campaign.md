# 100-agent TI2 firmware experiment campaign

All **100 distinct experiment workers** completed their assigned cases. The
platform allowed three concurrent workers alongside the primary agent; part of
the campaign used two workers alongside a separate coordinator. Twenty parameter
families each received five cases. There are 93 distinct control payloads after
excluding names: seven baseline repetitions provide cross-family controls.

These are authored isolated DSP probes selected around EDM-bank requirements,
complementing the existing twelve full EDM-patch comparisons. They are not 100
verified EDM presets. The first probes established numerical baselines; following
the user's clarification, reviews prioritized actual firmware instructions,
parameter dispatch and runtime state. Firmware-path confidence varies by case.

All 100 reference/native render pairs completed, with no silent or clipped output.
No gain, pitch or latency fitting was applied. The frozen native baseline is
`6b74d0a`, before the unison import correction described below. The native and
reference executable hashes are recorded in the numeric report; preserved local
copies allow review after rebuilding. No parallel CPU benchmarks were performed.

The reference used the exact image inside the user's Downloads
`Access-Virus-Ti.zip`, SHA-256
`8e3daea8552f9ecb1b7205bb5f81e7391dcf406e86af81fc7124dba00fb5cd6a`, with
TI2 selected. Every render checks firmware/binary calibration provenance.
Firmware, sampled waves, memory dumps and audio remain local under `private/`.

## Implemented and verified results

- Original native two-section fixed-point filter arithmetic: 8,096 sample/state
  comparisons against actual firmware instruction execution in the pinned
  interpreter, under explicit scaling/rounding modes.
- Original native ordinary envelope-stage arithmetic: 160,512 updates, including
  full 48-bit state and 126,008 target-driven stage advances, agree under the
  tested mode assumptions.
- Firmware-derived attack/falling/sustain converters: 768 values agree exactly
  with 128-setting runtime sweeps at 44.1/48 kHz. Table data is extracted privately;
  no firmware arrays are embedded in the source.
- Corrected the TI2 OS5.1.7 unison import path: raw5/6/7 all select six allocated
  records on the tested reference path and produce byte-identical controlled
  reference audio. Native-authored presets retain up to eight lanes. Detune,
  phase, pan and gain distributions remain unvalidated.

The recovered arithmetic ports are standalone components pending live-mode,
timing, routing and complete-voice validation. They are not silently substituted
into the synth. The unison translation fix is the live playback change from this
campaign. All 256 default presets retain `pending_validation`.

See [kernel reconstruction](firmware-kernel-reconstruction.md),
[checked results](firmware-kernel-verification.json), and
[unison endpoint evidence](ti2-unison-count-verification.json).

## Main firmware findings and remaining gaps

Envelope data flow is now tied to actual parameter handlers and active stage
pointers. Sustain is nonlinear and has a positive raw-zero floor; decay/release
use coefficient-driven multiplicative updates rather than native linear ramps.
The exact arithmetic does not yet establish output interpolation or complete
voice/event behavior.

Classic and wavetable reviews traced mode-dependent parameter preparation,
waveform descriptors, some self-modifying oscillator paths and adjacent-sample
interpolation. They did not establish all frame selection, phase, gain or
transformation laws. HyperSaw, Wave PWM, grain and formant experiments still run
explicit native saw fallbacks (15 cases); their waveform kernels remain missing.

Detune's native linear 0–100-cent mapping disagrees substantially with the tested
TI2 response. Unison requested counts alone do not validate its distributions.
Sync flag/self-patching paths do not prove the fractional reset algorithm.
LFO table conversions and phase-state consumers are identified, but rate, depth,
trigger and per-voice phase behavior remain separate calibration targets.

Chorus and shared delay/reverb send paths use paired coefficients and routing
gates unlike the present native linear blends. A tested chorus midpoint uses
coefficients near 0.707 each; another control can suppress effective depth.
These paths do not identify the complete effects algorithms. Zero-send probes
also expose upstream oscillator/envelope/gain differences.

## Numerical overview

Stereo 48 kHz, 256-frame blocks, three-second probes, A4, velocity 100 at 0.5 s and
note-off at 2 s. Values below are medians over each family's five cases. Phase,
latency, baseline gain and upstream DSP differences can affect these metrics;
none of the rows is a sound-compatibility verdict.

| Family | Median native level delta (dB) | Median spectral magnitude error (dB) |
| --- | ---: | ---: |
| filter cutoff | +0.163 | 6.099 |
| filter resonance | +8.495 | 12.822 |
| amp attack | +2.993 | 9.857 |
| amp decay | +2.823 | 2.285 |
| amp release | +2.918 | 2.575 |
| amp sustain | +4.876 | 3.383 |
| classic morph | +4.680 | 7.476 |
| classic spectral wave | +2.997 | 7.022 |
| wavetable identity | +5.376 | 15.519 |
| wavetable position | +4.382 | 10.176 |
| hypersaw density | +5.859 | 12.165 |
| hypersaw detune | +5.899 | 15.682 |
| advanced oscillator mode | +17.130 | 21.933 |
| oscillator detune | +3.004 | 11.424 |
| unison | -5.335 | 6.604 |
| hard sync | +6.698 | 18.149 |
| lfo pitch rate | +3.003 | 12.923 |
| chorus mix | +6.413 | 12.333 |
| delay send | +3.888 | 6.733 |
| reverb send | +3.990 | 7.476 |

The [numeric campaign report](edm-experiment-campaign.json) records all 100 cases,
100 distinct worker task assignments, source/binary/firmware hashes, measurements,
diagnostics and unsupported-mode flags. Full per-agent analyses and executable
research helpers are local in `private/edm-experiments/e001` through `e100`.

## Validation and reproduction

Twelve native C++ executables, CLI checks and sixteen Python tests pass; all
twelve native executables also pass ASan/UBSan. The instruction-level checks and
runtime sweeps above are additional reference-dependent checks.

`comparison/experiment_campaign.py` supports `plan`, `run ID`, `collect`, and
`summary --summary-file PATH`. Summary generation requires all 100 results and
100 distinct worker assignments. It verifies frozen render hashes and input
patch hashes, and excludes firmware/audio/memory payloads from publication.
`comparison/experiment-worker.md` documents the isolated worker workflow.

**Full native EDM sound matching is unfinished.** Mathematical kernel agreement,
parameter routing and successful rendering are narrower results than full TI2
DSP equivalence or CPU savings at matching sound.
