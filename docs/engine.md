# Native engine prototype

Virion now has an original C++17 subtractive synth core and offline audio renderer.
This is a development engine, with no MPC or VST3 host adapter yet. Its oscillator,
envelope and filter algorithms are independent implementations. They do not claim
to reproduce the Virus firmware or load its presets.

## Build and listen

Requires Make and a C++17 compiler on Linux or macOS; no SDK or firmware is needed.

```sh
make test
make demo
```

Open `build/virion-demo.wav` in a DAW or audio player. It contains eight seconds of
four detuned saw chords at 48 kHz, stereo, signed 16-bit PCM. The two channels are
identical. `build/render-demo other.wav` renders to a different filename and
overwrites that file. Binaries and generated audio stay out of Git.

## Controls

| Setting | Range | Sound and processing implications |
| --- | --- | --- |
| Oscillator 1/2 | Sine, saw, pulse | Sine is smooth; saw and pulse supply harmonics. Saw/pulse use polynomial discontinuity correction to reduce aliasing. |
| Oscillator mix | 0–1 | 0 selects oscillator 1, 1 selects oscillator 2. Both oscillators currently run at all mix values. |
| Detune | −100 to +100 cents | Changes oscillator 2 pitch; small offsets create beating. |
| Pulse width | 0.05–0.95 | Changes pulse harmonic balance. Width narrows automatically at high frequencies; analytic DC offset is removed. |
| Cutoff | 20 Hz to 0.45 × sample rate | Two-pole lowpass removes harmonics above cutoff. |
| Resonance | Q 0.5–10 | Emphasizes the cutoff region and can sharply increase level. |
| Attack/decay/release | 0–30 seconds | Linear amplitude stages; zero takes one sample. Longer release keeps more voices processing. |
| Sustain | 0–1 | Held amplitude after decay. Sustain level zero does not free a held voice. |
| Gain | 0–1 | Output level before a final hard clamp at ±1. High levels/resonance/polyphony can distort. |

Sixteen voices are preallocated. CPU work grows with active voices, including
releases. No oversampling is implemented. The output clamp and polynomial
oscillator correction do not eliminate aliasing. Extremely high pitches clamp at
0.45 × sample rate, so tuning is no longer exact beyond that limit. No MPC CPU
measurements are available yet.

## Host integration contract

Include `virion/engine.hpp`; initialize `virion::Engine` with the host sample rate.
All methods belong to the same audio thread. Queue UI changes externally and apply
them on that thread. Sample rates are restricted to 8–192 kHz; `prepare()` resets
voices, pedal state and bend. Patch values are clamped, and nonfinite values use
defaults. `prepare()` retains the current, already-clamped patch.

`render(left, right, frames)` overwrites two writable float buffers of at least
`frames` samples. For zero frames, null buffers are allowed. Rendering uses fixed
storage with no allocation, locking or file I/O. Patch changes and note events use
transcendental calculations outside the sample loop; sine oscillators use sine
inside the loop. Realtime performance still needs target-device benchmarking.

For sample-accurate MIDI, split blocks at event offsets and call `noteOn`, `noteOff`,
`sustain`, or `pitchBend` between sub-blocks. This is a single-part engine: callers
must route MIDI channels themselves. `pitchBend` takes semitones, not raw MIDI
bytes; a host maps its chosen bend range. Velocity-zero note-on releases a note.
Repeated same-pitch notes release FIFO. Voice stealing prefers an inactive voice,
then the quietest release, then the oldest held or pedal-held voice. Note-offs
for stolen voices may affect a newer same-pitch voice; MIDI 1.0 carries no note ID.

`allNotesOff()` clears the pedal and releases all voices. `panic()` silences them
immediately and resets bend. New voices reset oscillator phase and filter state.
Patch edits, pitch changes, panic and voice stealing are not smoothed and can
click. Production integration needs smoothing and steal crossfades.

## Verification and remaining work

`make test` checks A4 frequency, octave bend, ADSR timing, lowpass attenuation,
overlapping notes, pedal release, voice limits, panic, silence, block-size
invariance, multiple rates, extreme settings and nonfinite control inputs.
GitHub Actions also compiles with AddressSanitizer/UndefinedBehaviorSanitizer and
uploads a demo WAV. Local sanitizer checks ran with leak detection disabled
because the execution environment runs under ptrace; memory-access and undefined
behavior checks remained enabled. This does not establish leak-free host behavior.

The next integration tasks are sample-accurate MIDI adapters, parameter smoothing,
preset serialization, MPC SDK and VST3 adapters, and the approved Virion UI.
Virus preset decoding and reference sound comparisons remain separate research
milestones. Wavetables, modulation matrix, LFOs and effects are not implemented.
