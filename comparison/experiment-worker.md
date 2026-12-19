# TI2 experiment worker

The user explicitly requested 100 separate agents investigating native Virion
sound matching against Ostirus with their TI2 firmware. The coordinator assigns
one case ID to each agent; only three workers run concurrently due to platform
capacity. Do not spawn more agents.

Repository: `/Users/cnolet/Documents/New project 2/virion-mpc`.

1. Run `build/comparison-venv/bin/python comparison/experiment_campaign.py run ID`
   from the repository, substituting your assigned ID, e.g. `e004`.
2. Inspect `private/edm-experiments/ID/result.json` and both renderer logs. The
   reference executes local TI2 firmware. Its binary/firmware hashes must match
   the pitch-calibration record; report a calibration failure instead of bypassing
   the check. Failed/silent/clipped renders are findings, never successful matches.
3. **Mandatory: look inside the TI2 firmware.** Inspect actual instructions in
   `private/firmware-analysis/internal.asm` and `program.asm`, alongside
   `private/firmware-analysis/private/vti_2/command.words` and the loader maps.
   Derive instruction/data-flow evidence specific to the assigned feature.
   Cite verified DSP word addresses and operations, distinguish hypotheses and
   unlocated mappings, and never mistake an object-state offset for a SysEx
   parameter offset. Linear listings include data decoded as instructions;
   establish plausible control-flow/references before naming a routine.
   Merely repeating the findings document or UI labels is insufficient.
   Also inspect relevant `include/virion/` code, parameter definitions in the ignored
   `private/gearmulator/source/axel/osTIrusJucePlugin/parameterDescriptions_TI.json`,
   or existing firmware-analysis notes if they help explain the result. Do not
   treat parameter labels as proof of a DSP transfer function.
4. Write `analysis.md` in your assigned case directory. Include actual metrics,
   likely cause, uncertainty, and one concrete correction or follow-up experiment.
   Every other case's numeric output is available for read-only comparison, but
   do not wait for unavailable cases. Keep your report focused on your own case.
5. Finish with at most 100 words giving your case ID, status and strongest finding.

Only create or modify files under your assigned private case directory. Do not
edit shared engine/harness code, firmware, libraries, other cases or Git state.
Do not publish raw firmware, disassembly or restricted sample resources. Native
rendering must never use firmware/emulation as a fallback. No messages to external
services. Do not benchmark CPU while other agents are running.

These isolated mathematical probes complement the existing actual EDM-patch
comparisons; they are not themselves full EDM sound-bank validation. Reports use
no hidden gain/latency/pitch fitting. The strongest-frequency diagnostic is not
necessarily a fundamental for complex signals. A low error for one setting is
not proof that the native DSP equals TI2 firmware or that an entire patch matches.

## Optional operator setup for memory tracing

The coordinator's existing `build/reference/ti2-memory-trace` is ready to use.
Workers must not rebuild global targets or edit the upstream checkout. For a
fresh research setup only, temporarily add the following public accessor to the
pinned upstream `virusLib/device.h` class, after `getArpeggiator()`:

```cpp
DspSingle& virionResearchDsp() const { return *m_dsp; }
```

Configure the reference project with `-DVIRION_FIRMWARE_MEMORY_TRACE=ON` and build
only `ti2-memory-trace`. It produces DSP-thread-safe X/Y/P snapshots and compact
watched-word sweeps. A snapshot is not automatically sample-aligned to another
run. `sr_at_callback_boundary` is not a captured kernel-entry status register.
The tool's firmware/model must match the Downloads image used for calibration.
After the research session, disable that CMake option and restore the upstream
header. The accessor changes the inspection API, not firmware bytes, and never
belongs in the native synth or its runtime dependencies.
