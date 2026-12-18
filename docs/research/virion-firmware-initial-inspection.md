# Virion: initial firmware inspection

Date: December 18, 2026

## Scope

Static container inspection of the user-supplied archive. No code was executed from the upload. This report contains metadata and observations, not firmware payloads or recovered synthesis algorithms.

## Verified findings

The ZIP has one member, `Access Virus TI.bin`, containing 8,569,757 bytes. Its outer `FORM` container declares 8,569,749 bytes, exactly matching the file size minus its eight-byte header. The `TABL` directory contains 52 entries. Sequential chunk parsing reaches the exact end of the outer container and each of the three embedded model images.

| Embedded model image | Bytes | Offset within outer BIN | Nested chunks |
| --- | ---: | --- | ---: |
| `vti.bin` | 3,083,108 | `0x70C8` | 86 |
| `vti_2.bin` | 3,369,804 | `0x2F7C34` | 94 |
| `vti_snow.bin` | 1,900,058 | `0x62E788` | 53 |

All three model images contain the readable version string `5.1.7.00`. This identifies embedded version text; it does not independently establish provenance or authenticity.

The remaining directory entries include LCD images, HTML documents, PNG artwork, and CSS. They are supporting resources rather than evidence of DSP function boundaries.

## Inner container observations

- `vti.bin`: chunk tag prefix counts {'F': 32, 'P': 54}. Prefix meanings are not established by this inspection.
- `vti_2.bin`: chunk tag prefix counts {'S': 8, 'F': 32, 'P': 54}. Prefix meanings are not established by this inspection.
- `vti_snow.bin`: chunk tag prefix counts {'S': 13, 'F': 32, 'P': 8}. Prefix meanings are not established by this inspection.

The first inspected inner chunks have 35,842-byte payloads. Their tags and boundaries are verified; their instruction packing, memory addressing and record semantics still require a validated loader description.

## DSP-related labels found

The TI2 image contains readable labels for HyperSaw density and detune spread, wavetable selection and index, oscillator modes, pulse width, FM, ring modulation, and filterbank controls. For example, relative offsets within `vti_2.bin` include:

| Label or fragment | Relative byte offset |
| --- | --- |
| `WaveTable` | `0x9E580` |
| `Filterbank Poles` | `0xA8A26` |
| HyperSaw Density parameter label | `0xB02E8` |
| Wavetable parameter label | `0xB032D` |

These are text locations in the container, not established DSP instruction addresses. UI labels alone do not reveal synthesis equations or table layouts.

## What remains unknown

- The mapping from update-container chunks to processor address spaces.
- Locations and boundaries of executable synthesis routines.
- Oscillator and wavetable data formats and interpolation rules.
- Filter coefficients, nonlinearities, modulation rates and numeric rounding behavior.
- Native ARM CPU cost or achievable voice count.

No exact DSP reconstruction, audio-equivalence result, custom-wavetable capability, or performance improvement has been demonstrated.

## Next engineering milestone

Validate the container record interpretation against an established loader, identify executable DSP regions, and trace an initialized single-oscillator patch in a reference emulator. Document one oscillator path and one filter path, then compare a native implementation against reference renders before expanding to complete presets and effects.
