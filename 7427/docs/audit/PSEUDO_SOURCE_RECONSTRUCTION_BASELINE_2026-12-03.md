# Fresh pseudo-source reconstruction baseline — 2026-12-03

Scope: factory BMHM $31; canonical source commit
[5acbd852](https://github.com/snow663/7427HWContract/commit/5acbd852ba6bed369fd4f503e6145a8705d2d1d7).
This is the starting inventory for the disassembly-fidelity phase, not a
new implementation or a machine-certified semantic coverage claim.

## Census

| Measure | Count | Interpretation |
|---|---:|---|
| Rooted instruction starts | 14,523 | Unique decoded instruction PCs in structural map |
| Rooted instruction starts inside explicit source references | 14,067 (96.86%) | Union of indexed inclusive address spans and exact start anchors, intersected with decoded PCs |
| Rooted starts inside non-boundary indexed spans | 14,029 | Conservative provenance proxy; an outline may still be incomplete |
| Rooted starts outside explicit references | 456 | Review candidates, not necessarily absent code |
| Explicit indexed start anchors | 412 | Unique exact address matches |
| Indexed C routines | 465 | 427 with an explicit address span |
| Known resident entries | 253 | Existing reviewed vector/call/dispatch/root universe |
| Mapped nonpartial entries | 250 (98.81%) | 242 implemented and 8 justified RTS replacements |
| Partial resident entries | 3 | 7100, AE85, F5DC; legacy readiness classification |
| Entirely missing known resident bodies | 0 | Does not assert complete branch semantics |
| Alternate instruction starts | 44 | Separate review population |
| External execution frontiers | 9 | Eight fixed calls, one dynamic callback |
| Registered factory-ROM/host-C suites | 60 | Scoped comparison evidence |
| Routines referenced by those suites | 366/465 | Test-source reference, not measured execution coverage |
| Entries referenced by those suites | 179/253 | Omits separate candidate comparison suites; not verified entry count |

The source-region map partitions the 36,608 bytes at $7100..$FFFF into
34,527 rooted instruction bytes, 74 alternate candidate bytes and 2,007
declared data/tail bytes. Calibration at $4000..$70FF is separate; source
fidelity includes its accesses, not treating calibration bytes as code.

The source count was recomputed from the current index references and all
14,523 decoded addresses, without summing overlapping routine sizes.
The entry classifications and suite-reference counts were recalculated
from the canonical inventory rows, not accepted as independent semantic
certificates. The old inventory's labels describe a different acceptance
gate. No percentage of *accurate* instructions has been established yet.
The actual per-PC ledger and exact candidate gaps can be regenerated with
the command below.

## Existing source by subsystem

| Subsystem | Indexed routines | Unique claimed PCs within subsystem | Routines referenced by registered ROM/C suites |
|---|---:|---:|---:|
| Transmission | 83 | 4,039 | 41 |
| Fuel | 105 | 2,741 | 94 |
| Idle | 33 | 1,954 | 33 |
| Service | 43 | 1,311 | 24 |
| Spark | 52 | 1,055 | 52 |
| Emissions | 9 | 717 | 5 |
| Sensors | 23 | 635 | 22 |
| System | 20 | 571 | 16 |
| Interrupts | 18 | 475 | 18 |
| Startup | 10 | 407 | 9 |
| Serial | 18 | 356 | 18 |
| Drivers | 18 | 210 | 8 |
| Math | 8 | 201 | 6 |
| Kernel | 8 | 125 | 7 |
| Slots | 17 | 114 | 13 |

Subsystem claims overlap; do not add them to get global coverage.
Historical ROM/C evidence includes the final four pressure/TCC bodies
and candidate input/diagnostic work tested in PRs #59 and #61, which may
not appear in the standard CTest reference counts. PR #61 passed all
seven exact-head workflows, and its merged tree is identical to that
tested tree. Existing tests and contracts should be used to substantiate
review groups, not repeated unnecessarily or promoted automatically.

## Direct inspection of the three legacy partial classifications

- **$F5DC**: actual mapped bytes are FE 18 00 (LDX $1800), 8C 7E 18
  (CPX #$7E18), 26 03 (BNE $F5E7), BD 18 0C (JSR $180C), 39 (RTS).
  `pseudo-source/src/serial/connection_probe.c` already represents the
  word/signature predicate and conditional external call. The C helper
  introduces provider error returns and does not expose X or CCR at the
  call/return boundary. For source closure, annotate these machine effects
  and opaque external effects; an external module implementation is not
  required. Do not count the whole routine as missing.
- **$AE85**: `transmission_input_resident.c` contains all eight ordered
  resident callees; `transmission_input.c` calls the prefix then
  `src/service/serial_service_poll.c`, which calls serial idle and service
  in order ($AE9D..AEA3). The source's provider opt-in/task delegation is
  not a factory predicate. Represent the unconditional resident sequence
  separately from the host binding and audit effects across callees.
  Legacy joined-runtime qualification is not evidence of absent algorithms.
- **$7100**: `reset_entry.c` delegates the early SP/CCR/register prelude;
  `reset_sequence.c` is an ordinary-boot outline, with real reset CPU,
  output, RAM, sensor, retained, controller, serial and timer stages.
  `reset_cpu.c` implements CC7C, two port writes and $306E word store;
  `reset_timers.c` acknowledges TFLG1 before first timer arm. Preserve
  those translations. Review early literal instructions, retained RAM
  conditions, factory admission and the foreground WAI/loop against ROM.
  Native execution is not needed to account for these instructions.

These are targeted source inspections, not completed instruction-level
reviews of all 465 bodies. The 456 reference-gap PCs include known inline
helpers and an ordinary-boot loop branch; inspect adjacent source before
writing new routines. For example, $9240/$9247 already have documented
inline mappings in the functional inventory.

## Reproduction and next review

    python tools/source_fidelity/baseline.py --out build/source-fidelity-baseline

The command reads current source definitions, indexes and decoded maps,
emits summary.json, instruction_reference_coverage.csv and
unreferenced_instruction_starts.csv. An explicit reference is a candidate
mapping, not a verified instruction. Inspect actual C expressions, machine
flags and control edges to upgrade coverage into reviewed fidelity.
Retain separate metrics for representation, review and behavioral evidence;
never report 0% implementation merely because the new review ledger starts
empty. Investigate demonstrated source errors even if the range is mapped.

The initial audit deliberately does not award new semantic review
certificates or modify controller code. All current source remains in place.
