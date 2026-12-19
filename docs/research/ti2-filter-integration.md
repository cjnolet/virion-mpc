# Native TI2 filter modes and validation

Virion now implements every TI2 main filter mode in native audible DSP. Filter 1
supports Low Pass, High Pass, Band Pass, Band Stop, Analog 1 Pole, Analog 2 Pole,
Analog 3 Pole and Analog 4 Pole. Filter 2 supports its four classic modes. Analog
pole selections are distinct output taps of the recovered nonlinear ladder, not
substitutions with classic low-pass filters. Complete EDM sound parity remains
unfinished.

## Recovered native components

The image is the user's Downloads `Access-Virus-Ti.zip`, member
`Access Virus TI.bin`, SHA-256
`8e3daea8552f9ecb1b7205bb5f81e7391dcf406e86af81fc7124dba00fb5cd6a`.
Inspection and the calibrated audio reference explicitly select TI2.

The classic coefficient generator at P:$A05 interpolates a 9-by-32 feedback
surface, a frequency curve and shape-dependent resonance compensation. Shape
routines are $A58/$A6B/$A7F and $50238. The native port retains accumulator
fractions until the same signed-word transfers as the firmware.

Serial 6 dispatches to $AC5 and its two-section loop at $AD9. Its coefficient
ring begins consumption at $B35 and wraps from $B39 to $B30: treating the next
five coefficients as $B3A–$B3E would read unrelated data. The recovered cascade
uses the verified ring order, scaling mode and rounded five-product sums. Other
classic filters use a single section followed by an exact identity section.

Analog processing uses the two substeps at $50088–$500BF. It includes nonlinear
`2*x - x*abs(x)` shaping, four ladder stages and feedback. The self-modifying
selector at $5013A chooses output stores at $500B0/$500B4/$500B8/$500BD, which
identify the one-, two-, three- and four-pole taps. All four are ported into
original native integer code. The cutoff/resonance/oscillator-drive conversion
at $50001–$50072 is also ported, including exponential interpolation, limiting,
shaper drive and stage coupling. A separate two-word dither recurrence at
$50073 seeds resonant behavior from silence; native scheduling updates it at
control boundaries with a deterministic initial phase. Analog 1 also applies the
recovered post gain at $5018C outside the feedback loop; the other taps keep
their own output scaling. This post gain is included in the coefficient checks.

| Differential check against actual firmware instruction execution | Passed |
| --- | ---: |
| Classic coefficient cases | 32,768 cases / 163,840 words |
| Analog cutoff/resonance/drive cases | 32,768 cases / 229,376 words |
| Analog dither and both persistent words | 32,768 cases |
| Live classic/cascade output and history checks | 47,328 samples |
| Live analog output and all five state words | 15,264 samples |

Live checks cover all four analog taps, extreme drive/resonance, classic shape
selection, cutoff endpoints and both 44.1 and 48 kHz. The analog trace waits for
the actual final state store across intervening interrupts. The single-section
trace records SR before its unconditional scaling-mode bit set; the verifier
accounts for that instruction. Signed rounding ties and saturation retain their
previous standalone differential coverage. All 14 native test executables also
pass AddressSanitizer and UndefinedBehaviorSanitizer after the Analog 1 gain
correction.

These checks establish the stated arithmetic and control assignment, not full
hardware parity. Live inspection uses a separate full interpreter build that
logs out-of-range reads during initialization. Its complete-device audio parity
is unproved. Audio comparisons use the unchanged, pitch-calibrated Ostirus JIT
reference. No interpreter or firmware backend runs in native rendering.

## Native integration and resource requirements

`ti2_filter.hpp` and `ti2_analog.hpp` implement fixed-storage coefficient and
sample processing. Every lane owns its history. Control updates preserve state,
and the native audio path allocates nothing. Resource loading/copying occurs
outside rendering. Both 44.1 and 48 kHz are supported; other rates are rejected
when these resources are installed.

The native float/Q23 adapter reserves three guard bits and restores the same
linear gain on output. This is a native adapter choice: TI2 ingress/egress gain,
voice scheduling and initial phase remain unproved. The existing Hz/Q bridge,
key tracking, linked cutoffs, modulation depths, filter-envelope timing, split
routing and serial crossfeed are still approximate. Separate filter saturation
curves remain incomplete. Classic routing/saturation combinations outside the
checked path retain the previous native approximation and are logged.

All 43 analog presets in the banks use the recovered analog kernel. The classic
resource path is active for 135 presets, including 26 analog presets whose second
filter uses it. The earlier classic-only checkpoint covered 109 presets and is
preserved in [ti2-filter-integration.json](ti2-filter-integration.json).

The new private version 2 resource is required for analog modes. Selecting an
analog mode without its data fails before rendering; it never substitutes a
classic filter. Imported analog mode and oscillator-drive identities survive
native preset conversion/serialization. Re-import original MIDI/SysEx when
working with older converted presets that lost analog-mode identity.

## Final full-bank comparison

All 256 presets were rendered with an immutable native binary, the same
six-second 48 kHz chord/release fixture and previously hashed TI2 reference audio.
The baseline is the earlier amplitude-recovered engine with approximate filters.
Main metrics use zero offset and no gain, pitch, phase or normalization fitting.
All outputs are nonsilent. The 109 previously measured classic presets remain
byte-identical to their classic-only checkpoint.

| Metric, all 256 presets | Baseline | All main filter modes |
| --- | ---: | ---: |
| Median spectral magnitude RMSE | 28.05 dB | 25.24 dB |
| Median absolute envelope RMSE | 0.06995 | 0.07092 |
| Native presets with clipping | 15 | 11 |
| Total native clipped samples | 467,239 | 290,664 |

Spectral error improves on 116 presets. Among 214 presets without clipping in
any of the three renders, median spectral error improves from 28.96 to 26.03 dB.
Some modes/presets worsen; waveform SNR remains poor. The fixture also clips 26
reference presets, so clipped cases cannot validate an unclipped sound match.

**The EDM patches do not yet match Ostirus completely.** Major remaining gaps
include gain/routing, complete envelopes/modulation, oscillator transformations,
saturation and effects. Preset statuses remain `pending_validation`. No CPU
advantage at matching sound is established. Complete per-preset, per-mode and
unclipped-subset results and hashes are in
[ti2-all-filter-modes.json](ti2-all-filter-modes.json).

## Reproduce

Generate resources from the user's local loader stream:

```sh
python3 research/extract_filter_tables.py \
  private/firmware-analysis/private/vti_2/command.words private/ti2-filter-v2.tables \
  --verification-image private/ti2-filter-program.words
```

The resource header is `VirionFilterTables 2`, followed by labeled classic
feedback (288), frequency (32), gain0–gain3 (9 each), analogResonance (17),
analogWarp (18) and exponential (65) signed-word sections. Version 1 resources
remain readable for classic filters. Malformed loads fail atomically. Tables,
verification images, firmware, memory dumps, audio and sampled wave libraries
stay private; none is distributed with these changes.

Build `ti2-filter-controls-check` and `ti2-analog-controls-check` in the optional
reference CMake project, then run them with the resource and verification image.
For live captures, use the separate `DSP56K_FORCE_INTERPRETER` build and temporary
inspection accessor documented in the amplitude report. The memory tracer accepts
`filter-controls`, `filter-samples`, `filter-single-samples` and `analog-samples`.
Three standalone native trace verifiers are under `research/verify_*filter_trace.cpp`
and `research/verify_analog_trace.cpp`. Restore the accessor after research.

Use `render-sequence ... --ti2-filters private/ti2-filter-v2.tables`, optionally
with `--ti2-envelopes private/ti2-envelope-v2.tables`. The bank comparison script
accepts `--filter-library` and `--envelope-library` and records both hashes.
In a host, call `Engine::setTI2FilterTables` outside rendering before selecting an
analog patch. It copies its data and refuses replacement during active notes.
