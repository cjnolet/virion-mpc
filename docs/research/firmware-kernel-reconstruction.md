# Native arithmetic derived from the TI2 firmware

This work inspects the user's Downloads firmware, not only its rendered sound.
The TI2 image SHA-256 is
`8e3daea8552f9ecb1b7205bb5f81e7391dcf406e86af81fc7124dba00fb5cd6a`.
Fresh reconstruction of `vti_2.bin` confirms all 4,684 initially loaded internal
program words match the instruction image used in the differential checks.

**The ordinary amplitude kernel now has an optional native audible adapter.** See
[the integration report](ti2-envelope-integration.md). The filter kernel now also has an [optional native adapter](ti2-filter-integration.md). The components provide checked native arithmetic and concrete
parameter-to-state data flow. Live DSP
mode settings, processing cadence, stage markers, routing, coefficient laws and
the complete signal path still need validation before replacing the current DSP.
Full EDM sound equivalence has not been established.

## Checked native components

| Component | Firmware evidence | Differential result | Limits |
| --- | --- | --- | --- |
| Two-section recursive filter arithmetic | P `$000AD9–$000AE6`: signed products, rounded intermediate transfer, six history cells | 8,096 samples across 1,012 coefficient/state cases agree with actual instruction execution in the pinned interpreter | S1=1, S0=RM=SA=SM=DM=0; classic assignment now checked in the filter integration report |
| Ordinary external envelope stage | P `$00029B–$0002E5`: long state, indirect stage coefficient/target, multiplicative falling branch, clamp and stage-pointer increment | 160,512 updates across 10,032 cases agree, including complete 48-bit state and 126,008 stage advances | S0=S1=SA=SM=DM=0, shifts 0–7; negative-target markers and internal `$B12/$B14` exceptions excluded |
| Attack/falling/sustain control conversion | Actual setter paths and runtime 128-setting sweeps | 768/768 native values agree exactly across 44.1/48 kHz | Private table data required; does not establish voice timing, gain interpolation or an entire envelope |

Original portable code is in `include/virion/ti2_kernels.hpp` and
`include/virion/ti2_envelope_tables.hpp`. It contains no firmware interpreter,
firmware instructions, waveform samples or embedded recovered table arrays.
The optional verification tools execute firmware instructions only as references.
The native arithmetic has fixed storage and no allocation.

The checks are recorded in [firmware-kernel-verification.json](firmware-kernel-verification.json).
The standalone interpreter harnesses establish the stated arithmetic comparisons,
not correctness of all emulator modes or full hardware equivalence. Experimental
standalone JIT drivers did not complete and are not exposed as supported checks.

## Parameter-to-envelope data flow

The observed runtime descriptor table begins at shared `$047B51`. Each flattened
parameter has a value/handler pair at `base + 2*offset`. An independently parsed
source single agrees with 503 of 512 value words; the remaining values include
firmware preset upgrades and aliases. Parameter zero is upgraded from 11 to 12.

The stored handler is the actual indirect target. Some handlers begin with NOP,
so the first arithmetic operation is one word later. There is **no universal
pointer-plus-one adjustment**: for example the shape handler `$04FC50` contains
a required helper call at its first word. This distinction was independently
caught during the multi-agent review.

`research/map_parameter_handlers.py` maps private runtime snapshots into private
candidate reports and checks value agreement against the original single. These
addresses and snapshots target OS 5.1.7.00; do not assume another version's layout.

Verified envelope paths include:

- Amp attack 59: descriptor `$047BC7`, handler `$04F400`, lookup setter body
  `$04F401`, table base `$04694C`, scaled store X:(r1−$40).
- Amp decay 60: descriptor `$047BC9`, handler `$04F43F`; `$04F440` calls helper
  `$0002E7`, interpolates table `$04696D`, applies X:`$0484B5`, negates before
  transfer and stores X:(r1−$3F).
- Amp sustain 61: descriptor `$047BCB`, handler `$04F447`; helper `$000244`
  expands the input, interpolates table `$046D05`, averages and adds `$100`.
- Amp release 63: descriptor `$047BCF`, handler `$04F49D`; body `$04F49E`
  follows the falling-coefficient conversion and stores X:(r1−$3C).

In controlled runtime snapshots the template fields are `$074DDE` (attack),
`$074DDF` (decay), `$074DE2` (release), with decay target Y:`$074F48`.
X:`$0481AA` is shared conversion scratch, not an attack-specific coefficient.
These are **data words**, not code immediates. Template contents alone do not
prove which active voice reads them.

Runtime stage-pointer observations resolve the consumer for the tested voice:
X:`$51` points at the decay coefficient `$074DDF`; the stage helper loads this
pointer, reads the coefficient through X:(r2), and reads its target through
Y:(r2+$169). On note-off another controlled trace observes the pointer change
from held stage `$074DE0` to release stage `$074DE2`, followed by decreasing
48-bit level state. Exact event timing and persistence across all voice layouts
remain separate questions.

Raw-zero sustain is not zero in this path: its target is `$100`. Raw 64 maps to
2,788,890 (about 0.33246 of Q23), while the old native importer uses 64/127.
The falling-stage update is level-dependent, unlike the current native constant
subtraction. Neither discrepancy can be repaired by a single output gain fit.

## Reproduce the private-data checks

Prepare loader images with the existing inspector using your own Downloads ZIP:

```sh
python3 research/inspect_firmware.py /path/to/Access-Virus-Ti.zip \
  --output private/firmware-analysis --private-images
python3 research/extract_envelope_tables.py \
  private/firmware-analysis/private/vti_2/command.words private/ti2-envelope.tables
```

The latter writes only local table data. Nothing in this repository distributes
those tables. Native resource parsing occurs outside rendering and fails atomically
on malformed tables. Keep generated resources and memory dumps under `private/`.

The pinned reference CMake project has optional `ti2-filter-kernel-check` and
`ti2-envelope-kernel-check` targets. They take a contiguous hexadecimal
`internal.words` image built from the reconstructed P memory. Their stopping
branches are synthetic harness boundaries outside the arithmetic being checked.
They do not run the native engine with firmware as a fallback.

`research/verify_envelope_controls.cpp` compares native conversions against a
private 128-row TSV of live observed attack/falling/sustain words. Its rate-scale
word `$3E8000` was captured directly at X:`$0484B5` at 48 kHz; the optional fourth
argument selects the observed `$4406F7` at 44.1 kHz. Independent 128-setting
sweeps at both rates reproduce all 768 captured outputs exactly. At raw-zero
attack the 44.1 kHz result saturates on transfer to a signed data word; retaining
only a wide unsaturated accumulator would give the wrong native control value.
Other sample rates and the full audible signal path remain unvalidated.

## Integration gates

Before using these arithmetic paths for default-bank playback, capture live
mode bits at the relevant entrypoints, resolve coefficient/routing assignment,
prove host-frame/control-update timing, handle special envelope stages, and
validate voice/event behavior and audible output. The existing full-patch
comparisons and `pending_validation` preset status remain in force.
