# What the sampled Virus archive establishes

The user-supplied `Adam-Szabo-Virus-Waves.zip` provides an independent local
reference for waveform reconstruction. Its included notice permits personal
use and prohibits bundling or re-uploading the samples. Source WAVs and prepared
sample libraries remain outside Git. The repository contains analysis/conversion
code, a table-name/frame-count catalog and mathematical test signals only.

## Verified archive structure

- 161 WAVs: 99 TI tables numbered 01–99 and 62 classic waveforms numbered 03–64.
- Every WAV is mono IEEE float32, with nominal sample-rate metadata of 44,100 Hz.
- Every WAV carries explicit Serum `clm ` metadata specifying 2,048 samples per
  single-cycle frame. These are cycle tables, not recordings to play at 44,100
  samples/second irrespective of pitch.
- The 99 TI files contain 1,010 frames. Individual tables contain **2–44 frames**;
  they do not contain a fixed 128 frames. The 128-position Virus index must not
  be confused with the number of recorded source frames.
- “Sine” at TI index 0 is absent from the archive. The local resource adds an
  analytic sine there. Classic indices 0/1 likewise use analytic sine/triangle;
  indices 2–63 preserve the supplied Wave 03–64 samples.
- Source RIFF lengths can overstate the actual file length by four bytes. The
  importer recognizes that container quirk while checking every individual
  chunk boundary and the complete declared PCM payload.

`comparison/wavetables.py` preserves original float samples, including their DC,
phase and amplitude. It does not normalize, phase-align, remove markings, or
synthesize substitute frames for the sampled entries. The local analysis
manifest records per-file hashes, frame counts, DC, spectral-energy summaries
and adjacent-frame correlations, plus a diagnostic fit of interior frames to
convex blends of their neighbors. Only the missing elementary mathematical
waveforms are generated.

## Implications for DSP reconstruction

The earlier loader work located packed 12-bit waveform data and paired
selection descriptors. The sampled archive gives concrete waveform identities
and spectral fingerprints with which to test interpretations of those regions.
It does **not** prove that a WAV sample equals a DSP memory word: the captures
can include output filtering, resampling and level/phase choices.

A blanket half-cycle antisymmetry assumption is contradicted by the captures.
The median normalized error between a classic frame's first half and the
negative of its second half is about 1.416; the corresponding median across TI
tables is about 1.361. Sine/triangle behavior alone therefore cannot establish a
universal half-cycle folding rule for the descriptor format. Both even and odd
harmonic structures must be retained.

The captured interior frames also generally cannot be recovered by blending
their two neighbors. For each interior frame, a least-squares scalar blend
weight is fitted in [0,1], retaining the original captured phases. Among the 98
TI files with at least three frames, the median of per-table median residuals
is **0.869 times the interior frame RMS**. “Filter Sqr” has a much smaller
median residual (0.0236), while “HarmncSweep” is 1.328. This argues against
discarding arbitrary interior captures as redundant linear blends. It does
not establish the TI's interpolation between stored frames: phase choices
and the unknown spacing of the captured positions also affect this diagnostic.

The median harmonic number containing 99% of non-DC energy is 35.5 for the
classic files and 52 across per-table TI summaries. A native reader needs
pitch-dependent harmonic limits: replaying the complete 2,048-sample cycle at
arbitrary pitches can alias. Virion now prepares harmonic-limited levels off
the audio thread and interpolates between frames and levels during playback.
That is an original native implementation, not a claim that its interpolation,
index scaling or high-frequency behavior matches the TI firmware.

Next comparisons must trace how each MIDI table index and interpolation control
selects/blends source frames, establish oscillator phase and gain conventions,
and compare the resulting spectra across pitches with the TI2 reference. Grain,
formant and Wave PWM oscillator transformations require separate validation.
The fact that all 100 slots can now be loaded and rendered does not establish
those transformations or complete EDM patch compatibility.

## Reproduce locally

```sh
build/comparison-venv/bin/python comparison/wavetables.py \
  /Users/cnolet/Downloads/Adam-Szabo-Virus-Waves.zip private/virus-wave-library
build/wave-tool inspect private/virus-wave-library/ti-wavetables.vwt
build/wave-tool inspect private/virus-wave-library/classic-waveforms.vcw
```

The results are `wave-analysis.json`, both native resources, and a preserved
source notice in the local output directory. The resource format is documented
in `include/virion/wavetable.hpp`.
