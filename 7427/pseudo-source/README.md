# Modular PCM pseudo-source

This is the disassembly-faithful C-style representation of the factory BMHM
$31 firmware. It is the authoritative reconstruction target, not a replacement
firmware design. Native compilation, ABI, memory relocation and system
qualification follow source closure. See the
[Phase 1 fidelity contract](../docs/analysis/PSEUDO_SOURCE_FIDELITY.md).
Preserve factory algorithms, branches and side effects; do not redesign them
to suit a target compiler. Existing host tests provide scoped evidence.

Current baseline (5acbd852): 465 indexed routines, zero missing resident
bodies in the functional inventory, three partial entries. Counts and progress
narrative below are historical; neither indexed routines nor green tests
constitute reviewed source fidelity.

The current deliverable is host-compilable C with connected fuel, injector,
spark/knock, idle, EGR and system bodies and scoped stock-ROM comparisons.
All 16 slow slots have resident C wrappers. Slots 03 and 0B run
the gear selector, and slot 04 runs both diagnostic groups. Slot 05 now
runs catalyst, manifold and electronic TCC qualification. Slot 0A calculates
canister purge duty. Slot 0C refreshes the hardware registers. Slot 0D writes
AIR and purge outputs, samples MAT and runs fault monitoring, logging and lamp
control. Fast service runs the resident $7C13 current calculation. The $C4E5 transmission-spark path runs its five resident
callees through the final $C40A adjustment. The $B32D shift observer runs through per-gear adaptive learning and
long-shift diagnosis. Pressure/TCC and
transmission inputs, native entry and vectors,
target linker layout and the physical hardware backend remain open.

The [physical HC11 bus bridge](reference/physical_bus_contract.md) now
provides explicit address-window grants, raw word-width transactions,
fail-closed device writes and a host-safe native MMIO primitive. Its
scoped tests are not physical board/ASIC verification or a completed
RAM-owner provider.

The November 22 completeness audit records the earlier inventory and the
remaining work groups. The slot contracts record the November 23 additions.
[Home-stretch consolidation and target-port handoff](reference/home_stretch_readiness.md)
records the canonical defaults, open ABI/hardware gates and the new fast source
consistency check.
[Completeness audit](reference/completeness_audit_2026-11-22.md) · [Gear slots](reference/transmission_d4eb_source_closure.md) · [Slot 04](reference/slot_04_contract.md) · [Slots 05 and 0A](reference/slots_05_0a_contract.md) · [Slots 0C and 0D](reference/slots_0c_0d_contract.md)

## Start here

| Location | Responsibility |
|---|---|
| `src/startup/` | Reset sequence and separate initialization stages |
| `src/interrupts/` | Periodic, reference, OC1, OC4/OC5 and SCI entry-body interfaces |
| `src/kernel/` | Phase advance, fast groups, slot dispatch, busy/pending catch-up and profiling |
| `src/slots/` | One file per slow slot,00..0F |
| `src/drivers/` | Explicit byte/word transactions, timer arm, watchdog and board-bit toggle |
| `src/fuel/` | Base calculation, REF crank/running/decay logic and asynchronous delivery |
| `src/math/` | Rounded 1D/2D lookup, word gain and signed-floor filter arithmetic |
| `src/spark/`, `src/idle/` | Knock/adaptive gains, background IAC, learning, corrections and remaining boundaries |
| `src/sensors/` | Knock sensor diagnostic and remaining acquisition/housekeeping boundaries |
| `src/serial/` | SCI/ALDL RX/TX, broadcast, session timing and logical-address interfaces |
| `src/service/` | Retained service lifecycle, diagnostic clears and the scheduled idle/service tail |
| `src/transmission/`, `src/emissions/` | Existing scheduling dependencies retained visibly for later feature selection |
| `include/` | Public routine declarations, named state, platform and calibration interfaces |
| `calibration/` | Source defaults, separate from executable routines |
| `memory/` | Physical constraints and our future linker/partition rules |
| `reference/` | Factory provenance, slot inventory and observed readback result |
| `tests/` | Kernel contracts, provenance checks and compiled-C versus ROM arithmetic |

[routine_index.csv](routine_index.csv) lists every routine, its file, current
status and reference. Private helpers may remain with the routine they support.
No public routine shares its source file with another public routine.

## Implemented and still delegated

The canonical `work/pseudo-source-development` branch contains 436 public routines, with 235 implemented outlines, 6 dependency
boundaries and 195 implemented algorithms. The $7959..$7979 timer stack guard
now has a callable software/RMW body and an exhaustive threshold fixture;
the entry SP capture, LDS and full interrupt ABI remain target work. Reset CPU/chip-select/board
writes, output initialization and the REF timer/strobe/latch prefix now have
transaction-level C implementations. Their 4,240 compiled-C/ROM comparisons and
64 injected I/O-failure checks are described in the
[reset/REF contract](reference/reset_ref_transactions.md).

The REF continuation is now implemented as separate crank, running, enrichment,
filter, async-output and timer routines. Another 2,502 complete-handler comparisons,
143 I/O-failure checks and 38 direct timer-entry cases match the actual stock code.
The [REF event contract](reference/ref_event_contract.md) records the configuration
and coverage boundaries. Early reset/interrupt assembly and real device/backend
timing remain unfinished.

The OC1 handler now acknowledges its flag, samples the knock-counter word,
advances its baseline, applies both direct-index curves and accumulates the
bounded observation. Its 261,632 numeric comparisons and 1,280 REF/OC1 sequences
match the stock code. See the [OC1 contract](reference/oc1_knock_contract.md) for
failure-prefix checks, coverage and the remaining knock-controller boundaries.

The OC5/OC4 bodies at `$7875`/`$78D9` now dispatch through `$FFE0`/`$FFE2`
in the C vector contract. Their 3,068 actual-ROM comparisons cover all 80
instruction starts, all 28 conditional branch outcomes, ordered logical I/O,
shared async consumption and retained sequences. The
[output-timer contract](../docs/analysis/FACTORY_OUTPUT_TIMER_IMPLEMENTATION.md)
also records executable before-fix failures. Native entry/RTI ABI, physical
timer/pin behavior and timing remain separate open gates.

Slot8 now directly calls implemented knock decay and sensor diagnostics.
The normal-spark consumer atomically reads/clears pending observations and
implements its distinct zero, skip, fault and capped-update routes. The broad
spark task now calls the [resident controller](reference/spark_controller_contract.md) directly. See the
[knock control contract](reference/knock_control_contract.md) for exact mux/ADC
transactions, timeout behavior and the 283,023 additional C/ROM comparisons.

Burst timing, low-octane learning/scaling and spark gain/cap production are now
modular C routines. Slot6 calls the learner after an explicit AC/switch input
boundary. The other broad slot/controller roots retain their unported work.
The [adaptive spark contract](reference/adaptive_spark_contract.md) records
480,560 further ROM comparisons, stock burst-disable defaults and the exact
first-observation, timer-expiry and rounding behavior.

Base, coolant, altitude, EGR, MAT and PE terms now have separate routines.
The complete CA6B auxiliary producer and contiguous A700..A84D composite body
are callable C wrappers. Slot7 now calls the auxiliary producer directly in its
verified five-call order, after the implemented background IAC and before the
remaining shift-lamp dependency.
See the [spark terms contract](reference/spark_terms_contract.md) for 753,561
additional comparisons, bounded matrix views and exact rounding/retention rules.

Idle, transient and decel/recovery corrections now extend that body through
A9DF. A shared startup/recovery word, unsigned idle error, wrapped transient
offsets and expiry-call behavior remain explicit. See the
[modifier contract](reference/spark_modifiers_contract.md) for 225,622 further
comparisons and the shared startup/recovery state.

Resident override, signed limits and service edits now extend the callable
construction through AB43. The order is upper limit→knock→lower limit→service;
service edits are not re-clamped. The optional 1812 call uses the same 0086.6
flag as profiling and remains an explicit missing-code dependency. See the
[command contract](reference/spark_command_contract.md) for the complete
composite/command wrappers and 356,872 further comparisons.

The earlier A466..A5E4 prelude now has separate load, MAP plausibility, fuel
qualification, reference admission and timeout routines. The normal route stops
at A5E5, AC51 now runs the resident alternate body, and the timeout stops before SWI.
See the [admission contract](reference/spark_admission_contract.md) for 620,169
comparisons, literal mask behavior and independent running qualifications.

Normal period/RPM preparation now connects admission to the command body. It
preserves separate raw/scaled periods, filter seeding and rounding, adaptive
N-bit adoption and a fresh final limit read. The combined builder reports
completion separately from alternate success. See the
[period/RPM contract](reference/spark_period_contract.md) for 699,057 further
comparisons across 163 scoped instructions.

Conversion/publication at AB44..ABCA and the actual AC51..ACA6 alternate body
are now callable C routines. The 180F hook stays explicit; publication
preserves four reads and four writes, repeated rolling/correction samples and
failure prefixes. See the [output contract](reference/spark_output_contract.md)
for 603,682 new comparisons across all 104 output/alternate instruction starts.
The [EST monitor and resident controller](reference/spark_controller_contract.md)
now join these bodies in the dispatcher. Both ordinary spark calls and special
alternate calls run the implemented code without platform task bindings. The
monitor retains wrapped counter deltas, qualification/fault latches and ordered
3FEC→3FE4 handoff; upstream inputs and physical EST semantics remain explicit.

The [slot7 wrapper](reference/slot7_contract.md) now executes the output builder,
signature-qualified connection probe, background IAC and spark auxiliary body.
Shift-lamp work retains its named dependency. The probe can change profiling for
the same pass. The output builder preserves the shared shadow and literal
7Fxx command publication, including failed prefixes.

The [background IAC](reference/iac_background_contract.md) now runs desired RPM,
movement/DFCO decay, kicker qualification, cold bounds, queued gear/AC transfers
and snapshot publication. The stopped path publishes without aging holds. Its
shared0036 state preserves spark override ownership, and source profiles retain
137 distinct stock bytes. The slow path is now also implemented; main IAC and
the step driver remain separate.
The new partial-mask witnesses also exposed a simulator BRSET error; the CPU
now checks all selected bits, with exhaustive direct/X/Y branch tests and the
prior C regressions retained.

The [slow IAC contract](reference/iac_slow_contract.md) covers the9CFD follower,
startup/switch decays, snapshot cap, faults and reset admission. Slot9 calls the
resident body between named EGR-demand and VSS-filter dependencies. The follower
retains the RPM-overflow exit that skips coolant gain; reset uses0044.4 separately
from0051.3. Production keeps a bounded nine-knot scaled RPM view.

The kernel models the160-phase counter,16-slot dispatch, ordered fast groups,
pre-busy fast service, one-bit pending coalescing and catch-up. Timer recurrence
uses the old compare plus819; initial arming uses sampled TCNT plus8. SlotE's
refresh check and slotF's refresh request are explicit. Literal watchdog and
3066.7 operations retain transaction order.

`pcm_fuel_base()` implements stock7FD8..802F integer arithmetic, preserving
intermediate saturation and truncation. Its inputs retain the documented fixed
point representations. The callable finalizer/publication and existing REF/async bodies now cover named
output slices. Fuel corrections, upstream producers and the complete scheduled
running-fuel controller are resident. The working state lists remaining fast
current/transmission and target work.

An unfinished body delegates through `pcm_run_task()`. An absent binding returns
`PCM_UNIMPLEMENTED` and identifies the task; absent hardware returns
`PCM_NO_HARDWARE`. Test bindings record admission and explicitly return success.
They do not establish controller execution or hardware behavior.

The platform/task table is an immutable object that can eventually live in ROM.
The state object contains named fields rather than a64KB emulated address space.
References to old RAM addresses are comments explaining provenance, not final
storage assignments. See [architecture](docs/architecture.md).

The [SCI/system contract](reference/serial_system_contract.md) covers resident
receive/transmit, IRQ arbitration, broadcasts, session expiry, callable serial
RAM clearing and post-controller boot seeds. The address-space provider must
bind other logical RAM addresses to their existing named owners. Retained
controller-service processing is covered by the follow-up below; factory
callback execution and the target ABI remain separate work.

The [retained service contract](reference/service_lifecycle_contract.md) now
connects accepted commands to engine/transmission service admission, edge-triggered
BLM/diagnostic clears, retained output fields and expiry cleanup. The scheduled
wrapper calls the resident idle/service tail after an explicit eight-callee input
prefix dependency. It adds80,142 C/ROM comparisons; earlier transmission work,
supplied factory callbacks and target interfaces remain visible dependencies.

## Local checks

With CMake and a host C compiler:

```sh
cmake -S pseudo-source -B pseudo-source/build -DBUILD_TESTING=ON
cmake --build pseudo-source/build
ctest --test-dir pseudo-source/build --output-on-failure
```

With Python and a host C compiler available as `cc`:

```sh
python pseudo-source/tests/run_checks.py
```

The full checks compile the separate source files, test six kernel contract groups,
check provenance, compare 532 base-fuel cases, and compare 128 startup plus 4,112
REF prefix cases with actual stock instructions. Full-handler tests add 2,502
cases, 143 failure prefixes and 38 direct timer-entry cases. The hardware harness
also checks 64 injected failure positions and the startup/REF dependency boundaries.
OC1 checks add 261,632 numeric cases, 16 failure prefixes and 1,280 REF/OC1 pairs.
Knock control adds 283,023 comparisons and checks all 121 scoped instruction
starts, including selected IRQ boundaries and sensor-fault histories. There
are68 CTest entries; the Python route runs the same contract/differential checks.
The large regression totals in this section are historical validation from the
last merged batch. New boot/factory groups have focused verification; a complete
regression under the corrected indexed CPU is pending "pull and merge".
Adaptive spark adds 480,560 comparisons, all 201 scoped instruction starts and
83 checked calibration bytes, while retaining the explicit CB15 input boundary.
Spark terms add 753,561 comparisons, all 336 scoped instruction starts and 1,035
new distinct calibration bytes, including the two-dimensional lookup/filter helpers.
Modifiers add 225,622 comparisons, all 234 scoped instruction starts and 81 checked
calibration bytes (38 new, 43 prior/shared).
Command construction adds 356,872 comparisons, all 137 scoped instruction starts
and 27 checked calibration bytes (17 new, 10 shared). Admission adds 620,169
comparisons across all 155 pre-trap instruction starts and 14 new calibration bytes.
Period/RPM preparation adds 699,057 comparisons, 163 scoped instructions and four
checked calibration bytes (three new, one shared), including the word-lag helper
and full-builder failure/retained-state histories. Output/alternate work adds
603,682 comparisons, 104 instruction starts and 15 new stock calibration bytes.
The monitor/controller suite adds 468,978 comparisons across all 50 monitor/cleanup
instruction starts and three new calibration bytes; all 1,197 expanded fixture
bytes match the recorded image. Slot7 adds400,081 comparisons across43 scoped
instructions, with a separately checked256-byte raw-index backing view and
shared400F option. Background IAC adds 1,645,037 comparisons across559
instruction starts and137 new source-profile bytes, including full slot7 and
subsequent normal-spark witnesses. The original slot7 suite alone substitutes a
test-only IAC boundary; production and the new suite use the resident body.
Slow IAC adds 749,466 comparisons across348 follower/slow/slot9/scaled-lookup
instruction starts,86 new profile bytes and256 verified test-only backing bytes.
The resident main IAC now preserves service escapes, stopped/reset initialization,
gear/AC transitions, integral/P/D calculation and exact airflow-to-count conversion.
Its former task binding is unused. See the [main IAC contract](reference/iac_main_contract.md).
The resident step service now updates the software count, ring and shared output
shadow before the busy check, without its old task binding. Literal mask/failure
prefixes and selected main/background/transmission joins have ROM comparisons.
See the [step contract](reference/iac_step_contract.md).
Common board I/O now performs the real ordered word/byte transactions and
MAP/VSS/brake work; input housekeeping performs its actual COP-AA prefix and
AC/P-N mirrors. Their old task bindings are unused. See the
[board/input contract](reference/board_io_contract.md).
The combined scheduled-input suite adds1,603,654 comparisons across384 scoped
instruction starts, with185 checked profile bytes and selected slot6/7/9 joins.
The fuel input/output suite adds370,428 comparisons across181 scoped instruction
starts,22 new profile bytes,2,600 selected failure prefixes and1,024 retained
history calls; the kernel now runs resident ADC feedback without its old task.
The fuel-air suite contains1,015,696 comparisons across336 scoped instruction
starts,930 distinct profile bytes and1,581 expanded fixture bytes, including
1,953 selected failure prefixes and1,024 retained input/VE/air-rate histories.
The mixture suite adds476,821 comparisons across742 reachable instruction starts,
with two defensive guards bounded by arithmetic invariants,540 distinct profile
bytes,3,087 expanded fixture bytes,553 selected failure prefixes and1,024 retained
startup/AE/AFR/PE/REF history calls.
The feedback suite adds927,344 comparisons across all750 scoped instruction
starts,312 distinct profile bytes,1,054 expanded fixture bytes,377 selected
failure prefixes and1,024 retained O2/BLM/correction/REF history calls.
The delivery suite adds665,548 comparisons across368 reachable scoped starts
with one arithmetic-bounded guard,85 distinct profile bytes,17 expanded curve
bytes,1,343 selected failure prefixes and1,024 retained calculation/delivery/REF
history calls.
Host tests do not establish target instruction timing, physical output behavior
or whole-program equivalence. The dedicated GitHub workflow runs the CMake route.

## Connected fuel closure branch (November 20, 2026)

A new callable ignition/input prefix now covers BMHM $7D4B..$7E4E; the
$852C phase-selected tail and its $8EB4 governor-default gate also have
separate C bodies. A callable $7D4B..$8547 `pcm_fuel_cycle` joins the new
prefix, existing fuel calculation and new tail without changing fast dispatch.
The optional $1809 module and full source/ROM/provider integration
still block promotion of the broad `PCM_FUEL_CONTROL` task. See the
[fuel input prefix contract](reference/fuel_input_prefix_contract.md),
[scheduled tail contract](reference/fuel_scheduled_tail_contract.md), and
[five-stage closure plan](reference/source_closure_plan_2026-11-20.md).
The **pre-PR48** closure branch had 81 CTest entries and independently
verified scheduled fuel/slot01 alternatives. At the November 22 mainline integration checkpoint,
the branch had **105 CTest entries**, including 49 ROM suites,
with PR48's resident fuel controller as the default C-source entry.
Closure's independently ROM-verified fuel-cycle alternative remains guarded
by `enable_resident_fuel_cycle` and `bind_fuel_ram_owners`.
The [reconciled fast gate](https://github.com/snow663/7427HWContract/actions/runs/45072057548)
passes **56/56 contracts and 15/15 focused actual-ROM suites**.
Full joined-cycle ROM parity, full target provider and the release-wide ROM
suite are pending. See [joined fuel contract](reference/fuel_cycle_joined_contract.md).

## Next source work

Ordinary background refresh and stack watermark handling now have C bodies;
see the [foreground contract](reference/background_contract.md). The first timer
arm now includes the preceding TFLG1 acknowledgment. The small trap/reset/XIRQ
and fallback interrupt bodies are also implemented; see the
[interrupt-leaf contract](reference/interrupt_leaves_contract.md). Complete factory
REF now calls its cause/acknowledgment leaf. Next is the timer stack-guard policy
at7959..7979, followed by target entry glue and remaining input producers.
ROM validation, retained/adaptive-memory recovery and boot bookkeeping now run
resident C through7430. Controller seeding includes the actual BARO boot entry,
IAC learned-cell restoration, transmission TPS processing, EGR position feedback
and delayed board baselines. See the [controller boot contract](reference/boot_controllers_contract.md)
and [retained boot contract](reference/boot_retained_contract.md)
for the rooted checksum/COP cadence, captured-sample wait boundary and corrected
7393 controller entry. The full regression under the corrected indexed CPU
remains pending until "pull and merge".
Working RAM initialization now calls the literal stock clear helper and existing
serial clear directly. See the [startup memory contract](reference/startup_memory_contract.md)
for count truncation, transaction widths and the explicit target-stack exclusion.
Recurring factory qualification, payload uploads, captured callback dispatch and
output cycling now run resident C, with explicit target entry/trap/wait boundaries.
See the [factory runtime contract](reference/factory_runtime_contract.md).
Initial acquisition/factory admission also runs resident C, with the diagnostic
partial latch and factory-only raw timer phase increment retained. See the
[startup sampling contract](reference/startup_sensors_contract.md).
The main93D0 IAC controller and its service/reset/learning consumers are now
implemented, as are91A3 step service and common board I/O/input housekeeping.
The active milestone is the complete fuel calculation and injector-control path,
with supporting hardware inputs ordered by dependency in
[working state](../docs/WORKING_STATE.md). Its first batch now implements resident
ADC feedback, TPS/MAP/O2 acquisition, resident slot0 battery and slot2 auxiliary
acquisition, callable ignition/capture state and injector offset,
and synchronous shaping/publication. See the
[fuel input/output contract](reference/fuel_input_output_contract.md).
Callable TPS zero/normalization, coolant/MAT/BARO acquisition and diagnostics,
density, charge temperature, VE and the contiguous VE/base publisher now have
checked C bodies. See the [fuel-air contract](reference/fuel_air_contract.md).
The resident fuel, slot 1, slot 4 and slot F callers use these producers.
Slot 0D runs the MAT producer before its fault-reporting pass.
Callable crank/running authorization, crank preparation/delivery, O2 filtering,
MAP/TPS AE, startup seeding/decay and contiguous commanded AFR/PE now have checked
C bodies. See the [mixture contract](reference/fuel_mixture_contract.md).
The O2 controller, closed-loop admission, complete BLM selection/learning tail,
retained-cell helpers and callable EGR/BLM, derivative, BARO/battery and signed
INT/P/MAP corrections now have checked C bodies. See the
[feedback contract](reference/fuel_feedback_contract.md).
Cut/decel/recovery, AE reservoirs and sync/async accounting now connect the
admitted7E4F crank/running calculation through852B command publication. See the
[delivery contract](reference/fuel_delivery_contract.md).
The broad ignition/input prefix, scheduled tail and EGR path are now resident.
Slots 03 and 0B now run the complete gear-selection body. Slot 04 runs both
alternating diagnostic groups and publishes the fuel-fault bits. Slots 05 and
0A run catalyst, manifold, TCC and purge control.
MAP transient selection, raw/filtered VSS, AC qualification, shift-lamp logic and
environmental precomputation now have checked C bodies. Slot6/7/9 call their new
resident bodies directly. Broad fuel and slot 4 also use resident C. See the
[scheduled input contract](reference/scheduled_inputs_contract.md).
Keep the optional 180F/1812 implementations and machine ABIs as explicit
dependencies. Connect implemented slices without skipping unfinished producer work. Retain verified
driver ordering and fault exits. Continue the remaining injector, spark and IAC drivers
individually. Controller task boundaries can be replaced
with direct calls to implemented routines as those modules are completed.
Feature removal will update both dispatch admissions and shared-state producers.

The factory contracts remain linked from
[the scheduler](../docs/analysis/FACTORY_SCHEDULER_MAP.md),
[hardware boundaries](../docs/analysis/FACTORY_EXTERNAL_HARDWARE_BOUNDARIES.md),
[timing closure](../docs/analysis/FACTORY_INTERRUPT_AND_TIMING_CLOSURE.md), and
[fuel arithmetic](../docs/analysis/FACTORY_FUEL_INTEGER_HANDOFF.md).

Fast local gate: `python pseudo-source/tests/run_checks.py --contracts-only`.
The default Python route runs all comparisons after that gate. CI likewise runs
quick contracts first and schedules long independent ROM suites first.

Accumulate substantial routine groups as commits on one development branch,
using focused checks during development. Open one PR and run the full suite
only when the user says "pull and merge", then merge after its checks pass.
The current branch and authoritative delivery workflow are recorded in
[working state](../docs/WORKING_STATE.md#delivery-workflow); older per-update
publication and three-PR instructions are superseded.

## PR48 / closure reconciliation (November 22, 2026)

PR48's already validated EGR, scheduled fuel/governor, diagnostic and whole
slot-F modules are preserved alongside the cumulative closure branch's
independent ROM-verified fuel and transmission routines. PR48 remains the
default **C pseudo-source** implementation for the fuel and slot01 entry
points. The closure implementations remain available behind the explicit
`enable_resident_fuel_cycle` / `bind_fuel_ram_owners` and
`enable_resident_slow_slots` research switches.

At that checkpoint the combined tree had **105 CTest entries, including 49 ROM differential
suites**. Its own [focused integration CI](https://github.com/snow663/7427HWContract/actions/runs/45072057548)
passes all **56 fast contracts and 15 selected source/ROM suites**.
The remaining 34 ROM suites are reserved for the final full release gate.
See [the reconciliation ledger](reference/reconciliation_2026-11-22.md).

## Disassembly supplements and consolidated address inventory

The [rooted supplement](reference/reference_gap_pseudocode.md) maps the original
456 unreferenced PCs to existing C modules or literal machine-state leaves.
The [alternate supplement](reference/alternate_instruction_pseudocode.md)
represents all 44 unrooted decoded starts, including F564 and the three tail
jumps. They are part of the authoritative disassembly-level source representation,
not compiled or scheduled C routines. Keep their machine-specific side effects
visible when reviewing the linked C modules. See the
[alternate reconciliation audit](../docs/audit/ALTERNATE_RECONCILIATION_2026-12-03.md).
Run `python tools/source_fidelity/baseline.py` for the unified PC/source context
inventory. Reference coverage and independently reviewed semantics are distinct.
