# Recovered TI2 amplitude stages in native audio

Virion can now run the recovered ordinary amplitude-envelope kernel in its audible
native engine. It uses fixed storage, the signed 24-bit control conversions and
persistent 48-bit envelope state. There is no interpreter, firmware backend or
file access in native rendering. Full EDM sound matching remains unfinished.

## Enabled behavior

The imported raw amp controls (59–63) survive native preset conversion and
serialization. Installing a valid private version 2 envelope resource enables
the recovered path for those patches; authored native presets retain their
existing envelope. The mode supports 44.1 and 48 kHz and rejects other rates.
The engine copies its resources during setup and refuses replacement while
voices are sounding. A patch edit that changes the raw amplitude program resets
voices, effects and controllers; live TI2 parameter automation is not established.

The adapter implements additive attack, multiplicative decay and release,
nonlinear sustain targets, and both sustain-slope directions. Attack targets
127/128; falling sustain slopes target $100, and rising slopes target $7F0000.
The observed ordinary voice batches contain 16 frames and use a shift of two.
Host callback sizes do not change the adapter's cadence. The native adapter
linearly interpolates control levels over 16 samples and retires a release once
its high level word reaches zero. These last two adapter choices are not a
reconstruction of the complete firmware output-gain/interpolation or allocation
path. Marker transitions, event-grid phase and voice variants need further work.

## Firmware and differential evidence

The firmware is the user's Downloads `Access-Virus-Ti.zip`, member
`Access Virus TI.bin`, SHA-256
`8e3daea8552f9ecb1b7205bb5f81e7391dcf406e86af81fc7124dba00fb5cd6a`.
Both audio comparison and inspection explicitly select TI2.

The sustain-slope setter is reached through descriptor offset 62, actual entry
P:$04F451. Its mirrored endpoint coordinate goes through helper $0002F1,
which adds table-address contributions at shifts 18 and 21. This extends past
the 33 words needed by the ordinary decay setter: a slope-capable resource
requires 37 falling-table words. The native converter matches all 128 coefficient
and target pairs at each of 44.1 and 48 kHz (256 settings). Existing attack,
falling and sustain sweeps still match all 768 recorded values.

A separate full interpreter build captures the status register, coefficient,
target, shift, complete state and post-call state at the actual $00029B entry.
There are 128 checked entries each for attack, decay and release: all 384 match
native arithmetic exactly, including stage pointers. The observed relevant
mode bits satisfy the previously checked kernel preconditions; live batch size
is `4 << shift`, here 16. The attack trace also observes target $7F0000 directly.
These are interpreter observations, not hardware conformance claims. The full
interpreter build emits out-of-range memory-read diagnostics during preset
initialization; its complete-device audio equivalence is unproved. Audible
comparisons use the unchanged, pitch-calibrated Ostirus JIT reference instead.
Never switch execution modes inside an already running JIT device: an exploratory
attempt was discarded, and the published capture tool rejects that configuration.

## Reproduce native playback

Regenerate the user's private resource with the existing loader stream:

```sh
python3 research/extract_envelope_tables.py \
  private/firmware-analysis/private/vti_2/command.words private/ti2-envelope-v2.tables
build/render-sequence build/recovered.wav private/edm/bank01-patch000.syx \
  build/edm-reference-envelope-full/edm-probe.tsv 48000 288000 256 \
  private/ti2-arpeggiator.patterns private/virus-wave-library/ti-wavetables.vwt \
  private/virus-wave-library/classic-waveforms.vcw \
  --ti2-envelopes private/ti2-envelope-v2.tables
```

Without the flag, the renderer uses its earlier approximate envelope. Supplying
the flag with an invalid, missing, old version 1 or rate-incompatible resource
fails before creating output. In a host, call `Engine::setTI2EnvelopeTables`
outside rendering, then `setPatch` and `prepare`. Old version 1 resources remain
readable for control research but cannot activate the complete amplitude adapter.
The resource format is `VirionEnvelopeTables 2 37`, followed by labeled attack
(33 words), decay (37 words) and sustain (33 words) sections. Firmware tables and
sample libraries remain private and are not distributed with the code.

For live entry research, use a separate CMake build with
`-DCMAKE_CXX_FLAGS=-DDSP56K_FORCE_INTERPRETER` in addition to the platform's normal
flags, and the temporary accessor described in
[experiment-worker.md](../../comparison/experiment-worker.md). Enable
`VIRION_FIRMWARE_MEMORY_TRACE` and build `ti2-memory-trace`. Invoke its
`envelope-entries` or `envelope-release-entries` mode with a single isolated
amplitude probe. Feed the resulting TSV to `research/verify_envelope_trace.cpp`.
The 128-row sustain-slope TSV verifier is `research/verify_sustain_slope.cpp`.
Remove the accessor when finished; it is never part of the native engine.

## Full-bank result

All 256 reference and both sets of 256 native renders completed and were
nonsilent. Absolute envelope RMSE improves on 170 presets. Sound equivalence
fails: spectral mismatch remains large and 15 native presets clip in both modes.
The same fixture also clips 26 reference presets. Those cases are flagged and
cannot validate an unclipped full-patch match.

| Metric across 256 presets | Earlier amplitude path | Recovered amplitude path |
| --- | ---: | ---: |
| Median absolute envelope RMSE | 0.07241 | 0.06995 |
| Median spectral magnitude RMSE | 27.52 dB | 28.05 dB |
| Median native level delta | −8.73 dB | −8.62 dB |
| Presets with clipped samples | 15 | 15 |
| Total native clipped samples | 578,092 | 467,239 |

For the subset without clipping in any of the three renders, the spectral
mismatch also remains large; its count and medians are recorded in the JSON.
The worsened median spectral metric prevents describing this as an overall
sound-match improvement. The optional mode is a checked arithmetic integration
checkpoint, with substantial remaining full-engine work. Complete per-preset
numbers and evidence hashes are in
[ti2-envelope-integration.json](ti2-envelope-integration.json). Local complete
manifests and WAVs are under `build/edm-reference-envelope-full`,
`build/edm-native-envelope-baseline-full` and `build/edm-native-envelope-full`.

## Comparison scope and remaining work

The audio report compares both complete EDM banks (256 presets) with one shared
six-second chord/release fixture at 48 kHz. The same native executable is run
with and without the private amplitude resource. Source, event, reference audio,
resource and renderer hashes are recorded. Main comparison metrics use zero
offset and no gain, pitch, phase or level fitting. Twenty isolated amplitude
probes additionally separate envelope behavior from the full patches.

A separate shape diagnostic divides each probe's RMS curve by its own renderer's
steady authored raw-zero-attack control. This explicitly removes the preexisting
static gain mismatch only for that diagnostic; it does not alter any WAV or the
unfitted comparison metrics. For example, decay64 shape RMSE improves from about
0.137 to 0.0118, release64 from 0.188 to 0.0152, and sustain64 from 0.121 to 0.0158.
Raw waveform and absolute level differences remain.

At that checkpoint the recursive filter kernel remained outside audible playback.
The later [classic filter integration](ti2-filter-integration.md) checks its
coefficient assignment and adds an optional audible path; complete routing remains
unmatched. Filter-envelope
attack also follows a different conversion/special-stage path; applying the amp
adapter to it would be unjustified. Oscillator transformations, filter behavior,
output gain/routing, effects and several modulation/event details still differ.
Preset statuses remain `pending_validation`, and no matching-sound CPU savings
are established by these audio runs.
