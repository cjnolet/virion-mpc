# Virion native sound engine

Virion has an original C++17 subtractive synthesis engine with a complete signal
path from note events through stereo effects. It renders without firmware or a
plugin SDK. It is still a development engine: no installable MPC/VST3 adapter or
production GUI is included, and full Virus sound compatibility is unverified.

## Build, listen and save patches

Requires Make and a C++17 compiler on Linux or macOS, plus Python 3 for CLI tests:

```sh
make all test demo
```

Open the three `build/virion-engine-*.wav` files in a DAW. They demonstrate a pad,
pluck and moving parallel-filter patch, including effect tails. Each file is
eleven seconds, stereo 48 kHz, signed 16-bit PCM. A final 250 ms export fade avoids
truncating the remaining tails; this fade is outside the engine. The renderer uses
the same engine as the tests and sets output gain to 0.12 for listening headroom.

```sh
./build/preset-tool list
./build/preset-tool save motion build/my-patch.virion
./build/preset-tool validate build/my-patch.virion
./build/render-demo build/my-patch.wav build/my-patch.virion
./build/render-demo build/bass.wav bass
```

Both tools overwrite their requested output files. Factory patches are `init`,
`pluck`, `pad`, `bass`, `brass` and `motion`. Native `.virion` files start with
`VirionPatch 1` and store every patch setting as a named numeric field. Enum values
follow their declaration order in `dsp.hpp` and `patch.hpp`. Loading rejects unknown
versions/fields, duplicates, missing fields, invalid enums/bools, nonfinite numbers,
and lines longer than 255 bytes. Failure leaves the destination patch unchanged;
finite continuous values are clamped to supported ranges. Serialization supports
CRLF and uses a fixed decimal locale. It stores settings, not sounding voices,
effect buffers, pedal, bend, host tempo or controller positions. These are native
Virion presets. Native Virus SysEx/MIDI banks also load through the separate [SysEx importer](virus-sysex.md), with partial playback mapping and lossless original export.

## Voice signal path

Each of 16 preallocated voices mixes two main oscillators, a sine sub oscillator
one octave below oscillator 1, and independent deterministic noise. The result
feeds two multimode filters in series or parallel. The amplitude envelope and
velocity scale each voice before its stereo pan. The stereo sum feeds distortion,
chorus, ping-pong delay and algorithmic reverb in that order. Effects keep running
after the last voice releases. `panic()` clears voices and all effect buffers.

| Oscillator and output control | Range | Sound and CPU implications |
| --- | --- | --- |
| Oscillator 1/2 | Sine, saw, pulse | Saw/pulse use polynomial discontinuity correction to reduce aliasing. Sine is smooth. |
| Oscillator mix | 0–1 | 0 selects oscillator 1, 1 selects oscillator 2; both always process. |
| Oscillator 1/2 tuning | −96 to +96 semitones | Independent pitch offsets, including imported transpose. |
| Detune | −100 to +100 cents | Offsets oscillator 2 and produces beating. |
| Pulse width 1/2 | 0.05–0.95 | Changes pulse harmonics; width is limited further near Nyquist and its analytic DC offset is removed. |
| Sub/noise level | 0–1 each | Adds bass weight or noise. The mix is divided by `1 + subLevel + noiseLevel` for headroom. |
| Pan | −1 to +1 | Equal-power law with unity gain per channel at center; extremes reach √2 in one channel. |
| Gain | 0–1 | Scales the voice sum before effects. The final output clamps to ±1. |

The oscillators clamp increments to 0.45 × sample rate. Tuning ceases to be exact
beyond that limit. No oversampling, triangle/wavetable oscillator, oscillator FM,
hard sync or unison stack is implemented. The output clamp and oscillator
correction do not eliminate aliasing. High resonance, distortion and polyphony
can clip; lower gain when necessary.

## Filters and envelopes

| Filter control | Range and behavior |
| --- | --- |
| Filter 1/2 mode | 12/24 dB lowpass, 12/24 dB highpass, bandpass, notch, bypass |
| Cutoff 1/2 | 20 Hz to 0.45 × sample rate, after modulation |
| Resonance Q 1/2 | 0.5–10 per two-pole stage; can strongly boost level |
| Routing | Serial: filter 1 then filter 2. Parallel: both receive the same oscillator mix. |
| Filter balance | 0–1 blend between filter 1 and 2 in parallel; ignored in serial |
| Filter-envelope depth | −8 to +8 octaves, applied to both filter cutoffs |
| Key tracking | −2 to +2; 1 shifts cutoff one semitone per MIDI note from middle C |
| Velocity to cutoff | −8 to +8 octaves multiplied by normalized velocity |

Filters use topology-preserving state-variable stages. The 24 dB modes cascade
two identical stages, each using the selected Q; they are not normalized
four-pole Butterworth designs. Bandpass is normalized by inverse Q. Bypass passes
its input directly.

Every voice has four linear ADSRs: amplitude, filter and two modulation envelopes.
Attack, decay and release range from 0–30 seconds; sustain ranges from 0–1. Zero
stage time takes one sample. Release starts from the current envelope level.
The sustain pedal holds all four envelopes until pedal up. A voice's lifetime is
determined by its amplitude envelope, so modulation envelopes do not extend it.
Sustain level zero still occupies a voice until release. Longer releases increase
the number of concurrently processed voices and therefore CPU load.

## LFOs and modulation

Two global, free-running LFOs provide sine, triangle, saw, square and sample/hold.
Rates range from 0.01–40 Hz. Tempo sync uses `beatsPerCycle` (0.0625–64 beats) and
host tempo (20–300 BPM), clamped to the same LFO rate range. Notes do not retrigger
the LFOs. `prepare()` and `panic()` reset their phases.

Eight matrix slots add a source multiplied by an amount to a destination:

| Sources | Value |
| --- | --- |
| LFO 1/2 | −1 to +1 |
| Amplitude/filter envelope, modulation envelope 1/2 | 0–1 |
| Velocity, mod wheel, channel aftertouch | 0–1 |
| Key | `(note - 60) / 60`, limited to −1..+1 |

| Destination | Amount units and limits |
| --- | --- |
| Pitch | Semitones, combined modulation limited to ±48, plus ±24 bend |
| Cutoff 1/2 | Octaves; combined cutoff exponent limited to ±16 before frequency clamp |
| Pulse width | Additive fraction; final width limited to 0.05–0.95 |
| Oscillator mix | Additive fraction; final mix limited to 0–1 |
| Amplitude | Added to unity gain; resulting multiplier limited to 0–2 |
| Pan | Additive position; final position limited to −1..+1 |

Each slot amount accepts −48..+48; choose small fractions for width, pan and mix.
Dedicated envelope, velocity and key cutoff modulation adds to the matrix routes.
Unconnected slots do nothing.

## Effects

All mix knobs are linear dry/wet blends from 0–1. A zero mix is exact bypass in
normal finite operation. Delay and reverb buffers continue processing when their
mix is zero so raising a mix can expose the existing tail.

| Effect | Controls | Behavior |
| --- | --- | --- |
| Distortion | Drive 1–20; mix | Normalized tanh waveshaper adds harmonics; no oversampling. Drive 1 is still nonlinear when mixed in. |
| Chorus | Rate 0.01–10 Hz; depth 0–8 ms; mix | Interpolated delay around 12 ms with quarter-cycle stereo LFO offset. Time changes can create pitch movement. |
| Ping-pong delay | Time 1 ms–2 s; feedback 0–0.95; mix | Cross-feeds left/right echoes. Mono input excites both sides; a one-sided signal alternates echoes. |
| Delay sync | 0.03125–16 beats | Converts host beats to seconds, limited to the 2-second storage range. Tempo/time changes glide and can pitch-shift echoes. |
| Reverb | Size 0–1; damping 0–0.95; mix | Four damped feedback combs and two allpasses per channel. Size changes feedback/decay, not physical delay lengths. Stereo delay offsets create width. |

The delay has bounded feedback; reverb feedback ranges from 0.55 to 0.95. These
are original algorithmic effects and do not claim to model the Virus effects.

## Host integration and realtime behavior

Include `virion/engine.hpp` and initialize `virion::Engine` with the host sample
rate. `prepare()` supports 8–192 kHz, allocates effect storage and resets sounding
state; call it only while rendering is stopped. All other engine methods must
run on the same audio thread. Queue UI/preset changes externally. Preset I/O uses
streams, strings and containers and must run outside the audio callback.

`render(left, right, frames)` overwrites separate writable float buffers.
Zero-frame calls permit null buffers. `renderEvents` accepts a pointer/count of
sorted `Event` objects and splits rendering at their sample offsets. Offsets must
be within 0..frames; equal offsets keep their input order, and events at the block
end apply after the audio. An unsorted/out-of-range list or nonempty null list is
rejected without changing output or engine state. Direct note/controller calls
are also available. This is a single-part engine; hosts route MIDI channels.

Event velocity is 0–127, bend is semitones, and pedal/wheel/aftertouch use 0–1.
Velocity-zero note-on releases a note. Repeated pitches release FIFO. Allocation
prefers an inactive voice, then the quietest release, then the oldest held voice.
A short exponential residual fade reduces discontinuities when replacing voices;
it is not a full crossfade between two independently running voices. Note-offs
for a stolen note may release a newer matching pitch because MIDI 1.0 has no note ID.

Continuous oscillator levels, pitch bend, wheel/aftertouch, filter settings, pan,
LFO rates and effect parameters use 5 ms one-pole smoothing. Filter coefficients,
pitch modulation and pan gains update every 16 samples per voice, with phase
preserved across host blocks. Envelopes, LFOs, width/mix/amplitude modulation and
effects process per sample. Envelope times/sustain, matrix amounts, waveform/mode
switches and routing are not smoothed and may click. Changing filter modes or
routing resets filter states. `panic()` intentionally silences immediately.

Rendering, note events, patch edits and panic allocate no heap memory in the
tested paths. `panic()` clears large effect buffers, so it can take substantially
longer than an ordinary controller event. These checks do not establish worst-case
realtime deadlines. CPU grows with active voices, filter stages and modulation;
the stereo chorus/delay/reverb continue processing even at zero mix. Sub/noise
sources also run at zero level. Filter updates use transcendental calculations
every 16 samples, and sine sources/LFOs use sine per sample.

The two-second stereo delay alone needs about 1.54 MB at 48 kHz or 6.14 MB at
192 kHz using double samples, plus chorus/reverb storage. No MPC CPU measurements
or reduced-CPU claims are available yet.

## Validation and remaining integration

`make test` covers tuning, ADSR timing, pedal and note lifecycle, voice stealing,
filter spectra/slopes, fast high-Q filter modulation, filter-envelope sweeps,
controller pan, serial/parallel routing, event equivalence, effect bypass, exact
delay taps/feedback/sync, chorus stereo separation, distortion harmonics, reverb
decay, post-release tails, panic, zero allocations, multiple sample rates,
nonfinite controls, and native-preset round trips and malformed-input rejection.

CI compiles all checks with AddressSanitizer/UndefinedBehaviorSanitizer and exports
the listening WAVs. Local sanitizer runs disable LeakSanitizer because this
environment uses ptrace; memory-access and undefined-behavior checks remain on.

Remaining work includes MPC/VST3 SDK adapters, production UI and control mappings,
target-device performance tests, oscillator expansion, smoother discrete changes,
and expanded Virus parameter translation/reference sound comparisons. The native engine's
complete signal path does not establish complete Virus TI feature compatibility.
