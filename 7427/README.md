# GM 16197427 — native 7427

Native GM 16197427 hardware contracts, firmware reconstruction,
replacement firmware, ROM simulation and tuning references within the combined
repository. Other controllers retain independent evidence and validation.

[7427 working state](docs/WORKING_STATE.md) is the live 7427 project-state index.
[Native 7060 workstream](../7060/README.md) is the separate 7060 entry point.
The [7060-to-7427 port](../7060-7427-hybrid/README.md) remains a distinct adapted-firmware
workstream.
Older investigations and prototype build records retain their original scope.
Stock fuel equivalence ends at the CPU's frequency and duty command interface
to the injector ASIC. ASIC pulse timing and physical injector response belong
to board validation. [Running-fuel command contract](docs/analysis/FACTORY_FUEL_INTEGER_HANDOFF.md)

[How the 7060 and 7427 use memory](../7060-7427-hybrid/docs/investigations/7060_7427_MEMORY_GUIDE.md) explains chip selects, I/O shadows and learned RAM with stock firmware examples.

## Current work

| Workstream | Start here | Status |
|---|---|---|
| Stock BMHM semantic modules | [Browse the node index](semantic-graph/INDEX.md) · [Trace dependencies](semantic-graph/README.md) | 388 module definitions across 15 subsystems. Check the effects of a proposed omission before changing assembly. |
| New native 7427 hardware foundation | [Independent baseline BIN/HEX](source/hardware_baseline/README.md) | Simulation-only CPU reset, vector ownership, timebase and REF observation; board I/O qualification and new system specs pending |
| Modular C replacement firmware | [pseudo-source/](pseudo-source/README.md) | 465 indexed legacy routines; 253 resident entries (242 implemented but insufficiently verified, 3 partial, 8 justified RTS replacements); 9 external frontiers. [Current inventory](docs/audit/CURRENT_FUNCTIONAL_COMPLETENESS.md) · [Historical handoff](pseudo-source/reference/home_stretch_readiness.md) |
| Factory behavior and hardware | [Ownership closure](docs/analysis/FACTORY_OWNERSHIP_CLOSURE.md) | ROM-backed access, arithmetic, state and interface contracts |
| Timing and interrupts | [Timing closure](docs/analysis/FACTORY_INTERRUPT_AND_TIMING_CLOSURE.md) | Conditional source/deadline/stack contracts; physical premises remain explicit |
| Remaining information | [Equivalence ledger](docs/analysis/FACTORY_EQUIVALENCE_INFORMATION_GAPS.md) | Scoped specifications plus identified ROM/device/board/module work |
| Native 7060 firmware and PCB | [7060/](../7060/README.md) · [KiCad master](../7060/kicad/README.md) | Harness connector baseline established; PCB traces and native firmware migration pending |
| 7427 `$D8` port | [7060-7427-hybrid/](../7060-7427-hybrid/README.md) | Separate port workstream; historical V3 async-idle trial byte-verified; V6 R4 is the latest image in the archived comparison, not proof of the installed tune |
| Truck tuning | [Runtime workflow](docs/TRUCK_FIRST_RUNTIME_DECODING.md) | Use the exact current tune and matching logs for calibration-specific conclusions |
| ROM simulator | [hac31_romsim/](hac31_romsim/README.md) | Existing clickable GUI and instruction/peripheral fixtures |
| Developer-enabled Rev B firmware + Android ALDL console | [Dev-Enabled OS/](Dev-Enabled%20OS/README.md) | Separate workstream: firmware source/release tracking, binary protocol and Android app; design/prebuild stage |

The maintained address-register snapshot is the **0.3.12 single manual-idle
Rev B development candidate**. Its exact image identity is recorded in [AGENTS.md](AGENTS.md).
The old `2.bin` snapshot is historical and is not the current calibration
value authority. No old pressure, injector, VSS or table value is promoted to
current tune fact without checking the current image and observations.

## Address references

- [OEM BMHM register](7427_Address_Register_OEM_BMHM.xlsx): preserved factory
  address roles.
- [Non-OEM register](7427_Address_Register_0.3.12.xlsx): ongoing address reference
  for the modified firmware; update this same workbook as traces and BIN changes
  establish new uses.

Both have ROM reads, RAM reads and ADC-HW reads tabs. The non-OEM register
preserves each OEM role and uses its third column for `omitted` or a new use;
blank means the original role is retained. No byte values are stored in the
sheets. [Maintenance instructions](AGENTS.md) apply to future tracing work.

The matching write references also live in the 7427 directory:

- [OEM write register](7427_Write_Register_OEM_BMHM.xlsx).
- [Non-OEM write register](7427_Write_Register_0.3.12.xlsx), maintained as writers
  are removed or reused.

Each has RAM writes and Register writes tabs, using the same two/three-column
format. Explicit output-off and cleanup writes remain identified even where the
original subsystem is removed. The separate
[write evidence index](maps/maintenance/write_registers_evidence.json) records
writer addresses and scope without adding byte values to the spreadsheets.

[Rev A Park/Drive trace](docs/investigations/REVA_PARK_DRIVE_TRACE_20261106.md)
records the forced Drive idle context, retained Park-bank dependencies and the
surviving startup use of the old Drive idle-speed curve in the baseline.
The [Rev B release trace](docs/investigations/MANUAL_IDLE_REVB_RELEASE.md)
records the replacement, cold-idle spark changes, software checks and rollback
pair. [Matching definitions](definitions/README.md) are image specific. The
last supplied native Rev A running reference is historical; no Rev B flash
is asserted, and the actual installed hybrid tune must be identified separately.

## Evidence authority

Stock BMHM SHA-256:

```text
6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004
```

Actual hash-identified ROM bytes take precedence over conflicting HAC labels.
The original listing remains preserved in
[source/31/](source/README.md); mapped 4000..FFFF evidence is committed in
[maps/structure/](maps/README.md). BIN padding below 4000 is not runtime RAM.
Source-only maps are useful indexes, not stronger evidence than rooted,
ROM-checked access and state contracts.

The test probe returned a checksum-valid 24-byte all-zero sample from actual
CPU 1800..1817. [The observation](pseudo-source/reference/1800_readback.md)
records its image identity and limits. It does not prove RAM backing or
writability, and the optional module/loader is outside the initial C scope.

## Verification

```sh
python -m unittest discover -s tests -p 'test_factory_*.py' -v
python pseudo-source/tests/run_checks.py
python tools/verify_repository_hygiene.py
```

From `hac31_romsim/`, run `python -m unittest discover -s tests -v`.

The current C work is a host-compilable reconstruction, not a validated native target image. The following fixture counts are historical scoped
measurements, not a current test inventory. Earlier kernel checks and 532
compiled-C base-fuel/ROM cases
are joined by 128 startup and 4,112 REF transaction comparisons plus 64 injected
I/O-failure positions. The full REF body adds 2,502 handler comparisons, 143 failure
prefixes and 38 direct timer-entry cases. These remain separate from the 190
factory tests. OC1 adds 261,632 numeric comparisons, 16 I/O-failure cases and 1,280
REF/OC1 sequences. The target hardware backend,
startup/vector assembly, final linker/calibration layout and HC11 cycle/stack
checks remain next work. [CMake instructions](pseudo-source/README.md) are
also available and checked in CI. For the current registration census and
explicit limits, use the [generated inventory](maps/audit/equivalence_inventory_summary.json).

## Historical and retained material

- [Earlier assembly prototypes](source/replacement_os/README.md) preserve
  bootstrap/read-only/debug proofs; they are separate from the active C source.
- [Earlier minimal output slices](source/minimal_os/README.md) retain their
  original source/bench limitations.
- [Frozen V1 design](docs/planning/README.md) and
  [planning maps](maps/planning/README.md) are optional reference inputs.
- [Dated investigations](docs/investigations/README.md) describe the image/log
  snapshot named in each document.
- [Closeout records](docs/closeout/README.md) are historical checkpoints.

[Repository audit](docs/REPOSITORY_AUDIT.md) explains the current cleanup,
retired exports and validation. Git history preserves removed artifacts;
we keep the original source, required generated evidence and useful proofs.
