# Native TI2 filter envelopes and parallel balance

Recovered filter-envelope controls now drive the audible native voice. A new
optional parallel-balance adapter also uses the firmware's nonlinear control
curve and mixer profile. Both use fixed storage and user-extracted data; no
firmware interpreter or emulator runs in Virion audio.

**Complete EDM sound matching still fails.** All 256 presets render, but the
strict fixture audit finds zero identical cases, 217 different cases and 39
inconclusive cases because of clipping. Presets remain `pending_validation`.
No CPU advantage at matching sound has been established.

## Component evidence

The Downloads TI2 firmware SHA-256 is
`8e3daea8552f9ecb1b7205bb5f81e7391dcf406e86af81fc7124dba00fb5cd6a`.
The reference remains the same pitch-calibrated Ostirus JIT at 48 kHz. Firmware
component checks execute the actual extracted instructions separately.

- All 1,280 filter-envelope setter outputs agree across five controls, 128 raw
  settings and both 44.1/48 kHz. All 1,024 captured ordinary live state/stage
  transitions also agree. Filter attack/sustain differ from amplitude controls;
  see [the filter-envelope report](ti2-filter-envelope-integration.md).
- All 4,224 nonlinear balance/profile cases agree, including all 128 raw values
  plus fractional controls: 12,672 exact control words.
- Fourteen fresh sine/cutoff/balance probes reduce steady-state absolute level
  errors from roughly 1–3 dB at noncentral balances to below 0.001 dB. There is
  no per-render gain, pitch, phase or time fitting. This establishes those gain
  probes, not arbitrary waveform or effect equivalence.
- All 14 native test executables pass ASan/UBSan. Tests include audible output,
  copied-resource ownership, backward-compatible presets, malformed resources,
  allocation-free rendering and 37-frame host-block independence.

## Parallel mixer reconstruction and limits

Parameter 48 reaches `$04FF18`, helper `$0001C7`, the endpoint expansion at
`$0001BD` and the nine-word curve at `$048486`. Routing selector `$04FF5D`
selects its data through `$046AD0`; classic parallel routing selects profile
`$B3D`. That profile is loaded in separate X/Y memory, not the external alias.

At `$0009C3–$0009CE`, the firmware reads a base pair and a sign-dependent slope
pair, then computes two controls with retained accumulator fractions. The native
port reproduces these signed transfers. The parallel sample consumer is the
second-filter/mixer path at `$000B2B`; the controls influence separate branches.

The native adapter forms relative branch weights from `2*A` and `B` and divides
by the profile's neutral sum. This preserves the existing end-to-end volume
calibration, which was measured at center balance. It replaces the old linear
crossfade for imported **unsaturated classic parallel** patches only. Eighteen
EDM presets qualify; 17 render files change compared with the filter-envelope-only
candidate. Every preset outside that scope stays byte-identical to that candidate.

This is a calibrated audible adapter using checked control words. It is not a
claim of instruction-identical gain placement inside the recursive filter,
control interpolation, balance automation, saturation, analog parallel mixing,
serial/split crossfeed or the complete firmware output chain. A quiet gain match
must not be treated as a full-patch match.

## Complete-bank comparison

The comparison uses the unchanged six-second chord/release fixture, 48 kHz,
256-frame host blocks, original EDM patches and hashed reference audio. All
native outputs are nonsilent. No fitting or normalization is applied to audio.

| Metric across 256 presets | Merged all-filter baseline | Recovered filter envelope | Envelope + parallel adapter |
| --- | ---: | ---: | ---: |
| Median spectral magnitude RMSE | 25.24 dB | 22.37 dB | 22.39 dB |
| Median absolute envelope RMSE | 0.07092 | 0.06866 | 0.06866 |
| Native presets with clipping | 11 | 13 | 13 |
| Native clipped samples | 290,664 | 288,576 | 288,606 |

The combined candidate improves spectral error on 125 presets and envelope
error on 131. Among the 217 cases unclipped in every variant and the reference,
median spectral error falls from 26.17 to 22.63 dB. The parallel adapter slightly
worsens the bank-wide spectral median relative to the envelope-only candidate;
its strongest evidence is the controlled balance transfer measurements. Both
candidates increase the number of clipping presets, and waveform SNR remains
poor. The reference itself clips 26 presets.

Full per-preset results, source/resource/binary hashes and ablations are in
[ti2-dsp-campaign-integration.json](ti2-dsp-campaign-integration.json).
The strict equality audit is [edm-native-parity-audit.json](edm-native-parity-audit.json).
Controlled mixer results are in [ti2-parallel-balance-probes.json](ti2-parallel-balance-probes.json).

Remaining gaps include cutoff depth/link/keytracking, control-grid phase,
serial/split routing, separate saturation, advanced oscillators, modulation and
effects. The full-interpreter component captures emit initialization diagnostics;
they do not establish complete-device or hardware parity.

## Reproduce

The filter envelope uses the existing private version 2 envelope resource.
Generate the optional version 3 filter resource for parallel controls:

```sh
python3 research/extract_filter_tables.py \
  private/firmware-analysis/private/vti_2/command.words \
  private/ti2-filter-v3.tables --version 3 \
  --verification-image private/ti2-filter-program-v3.words
```

Version 3 extends version 2 with `balanceCurve` (nine words) and
`parallelProfile` (six interleaved X/Y words). Versions 1/2 remain readable with
their prior behavior. `Engine::setTI2FilterTables` copies data outside rendering;
`Patch::ti2ParallelMix` scopes the adapter. Missing new metadata in older native
presets preserves their previous behavior. Re-import the original SysEx/MIDI to
retain the new raw filter-envelope and parallel-profile metadata.

Build the optional `ti2-filter-balance-check` reference target and run it with
the private resource and verification image. Use `--ti2-envelopes` and
`--ti2-filters` for native playback, and `--envelope-library`/`--filter-library`
for the bank renderer. Run `comparison/verify_bank_parity.py` against both
manifests and the full bank; it exits 1 for equality failure and 2 for invalid
evidence. Even a pass establishes only the recorded fixture.

Firmware, extracted tables, instruction images, memory dumps, sampled wave
libraries and rendered audio remain private.

## Further oscillator recovery

A separate [HyperSaw control boundary](ti2-hypersaw-controls.md) now has 256 exact
raw setter words, 65,536 randomized working-control words and 128 live working
pairs. It remains a standalone native component. The actual HyperSaw sample
generator, density weighting, detune and phase laws are still missing; none of
the audible-bank results above includes a HyperSaw implementation.
