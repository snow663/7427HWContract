# GM Black Box · 1998 L31

**Bench target** — GM service number **16250279**, reported from a 1998 K1500 HD with the L31 5.7 L. The board photo shows an Intel **AB28F400BX** with GM marking **16236995**. The large controller marking appears to read **16223642**. The exact Motorola derivative and any on-chip ROM remain open questions.

**Reference image** — `BlackBox_512KiB_16263425.bin`, 524,288 bytes. OS **16263425** is the big-endian longword at file offset `0x020004`. The ASCII tag `VCM98A` appears at `0x023B82`. Use the [SHA-256 in the manifest](reference.json) to identify this donor. The physical truck controller has yet to be read and compared. Service number, software ID and calibration IDs are separate identifiers.

This folder keeps the Black Box work independent of the 7427 and 7060 firmware maps. The first comparison point is the path from an interrupt vector to a register access. Reusing the older controllers' address labels would obscure the evidence.

## What is already mapped

- [OS 16263425 disassembly](disassembly/README.md) covers 50,709 instructions in two passes. Follow the [four-input path](disassembly/inputs.md), [48 indexed jumps](disassembly/switches.md) or [grid lookups](disassembly/grids.csv). The [symbol index](disassembly/index.md) links to the labeled listings. The [task map](disassembly/tasks.csv) includes all ten startup frames and seven measured repeat intervals.
- [Diagnostic comparison from reset](reset.md) follows five independent boots through the factory scheduler. The fixed `$35` comparison still ends in `$33`, early and after 32 modeled timer rounds. The `$3C` control returns OS 16263425.
- [PCM Hammer programming sequence, seed/key security and GT60 host transport](programming.md) follows the full host/PCM/kernel exchange, records Black Box write-policy limits and separates source evidence from unverified physical behavior. The [offline seed/key calculator](BlackBox_Seed_Key.html) implements algorithm 16 and has been exhaustively checked against its four-operation definition.
- [Factory service $27 and authorization trace](security.md) follows the separately cached seed and expected key through queued SPI, verifies security response/state paths with [offline replay](replay_security.py), and identifies stock programming gates.
- [RP2350 VPW bench schematic rev 0.1](schematics/README.md) — editable KiCad, printable PDF, component list, connectivity checks and qualification procedure; prototype, not yet bench-tested.
- [RP2350 bench VPW adapter plan](rp2350_adapter.md) records the on-hand RP2350/LM317, discrete TX/RX stages, Zener shunt and USB-only charge-pump options, PIO references and bring-up checks.
- [Discrete VPW transceiver review](vpw_transceiver.md) checks the circuit and both speed modes against reference data; bench design guidance, not a qualified circuit.
- [Flash bus access and programming voltage](flash_access.md) traces the factory SIM chip-select and Port F writes, compares the separate PCM Hammer Black Box kernel, and preserves the literal address evidence in [flash_accesses.csv](flash_accesses.csv).
- [Flash reads and OS identification](readback.md) separates the stock identifier query, conditional block service and PCM Hammer RAM kernel. The [offline replay](replay_serial.py) checks three fixed messages against the donor, including one successful OS ID reply and one denied block read.
- [SCI and queued SPI](sci.md) follows the boot table and application writes. Both leave SCI disabled. Vector 65 services queued SPI. [QSM writes](qsm_init.csv) preserves source offsets, widths and order.
- [QSPI transaction inventory](qspi_inventory.md) separates three observed logical select-pattern families, eight static read descriptors, 809 modeled launches and the periodic RX buffer consumers. [Offline verifier](qspi_inventory.py) checks the exact ROM, descriptor builders and quiet-boot replay.
- [QSPI sensor identification](qspi_sensors.md) ties eight received bytes to the factory Mode 01 PIDs, five more active roles and one alternate to the stock DTC paths, and verifies the periodic response effects with 38 offline trials. [Raw channel map](qspi_sensor_map.csv) covers all 27 bytes.
- [Voltage compensation and command bank](actuator_path.md) verifies all 256 raw voltage-candidate values, the CS4 bus aperture, two gated early-engine events, and their ordered eight-channel register updates. [Voltage sweep](actuator_voltage.csv) and [event matrix](actuator_events.csv) preserve the offline results; physical ASIC and pulse-width units remain unverified.
- [Reference events and normal running command bank](engine_reference.md) traces TPU-triggered fast MAP/TPS, RPM and run qualification, individual command scaling, nonlinear correction and consumption accounting. Three modeled cold boots reach the running latch without forcing software state; 790 isolated cases and 42 reference events are checked by [engine_reference.py](engine_reference.py).
- [MAF capture, adaptive air-charge predictor and base fuel](airflow.md) establishes the frequency-to-MAF PID path, both speed-density grids, 16 ordinary coefficient rows, learned correction, two-stage recurrence, barometric bound and fuel divisor/scalar. [Offline verifier](airflow.py) checks 2,142 isolated cases and 54 modeled reference events with nonzero MAF.
- [Commanded mixture and deceleration recognition](fuel_control.md) traces the Q12 mixture target, two coolant enrichment clocks, mode and high-load ramps, DFCO request with entry/re-entry timers, and the distinct stock fuel-enable inhibition in modeled boots. [Verifier](fuel_control.py) checks 3,974 retained rows including exact writer transitions and 6,440 paired enrichment worker calls.
- [Transient fuel and oxygen feedback](transient_fuel.md) resolves the eight-channel film memory and demand-change supplement, the upstream command, 20 learned cells per bank, fuel-trim arithmetic and ordinary closed-loop correction, tying the integrated trim terms to PIDs $06–$09. [Verifier](transient_fuel.py) checks 5,110 retained rows, including 3,600 paired oxygen-worker calls represented by 684 snapshots.
- [Spark advance, knock response and timing command](spark_control.md) resolves the two base spark grids, signed angle scale, ordinary additive corrections, counter-based retard and severity learning, DFCO timing recovery, reference phase and CS4 timing writes. [Verifier](spark_control.py) checks 10,445 retained cases including 54 actual reference-event publications across three modeled boots.
- [Idle-speed and IAC control](idle_control.md) resolves target RPM, startup hold, air and spark feedback qualification, proportional and incremental airflow correction, air-demand-to-position conversion, periodic interrupt rate and Gray-code output on CS2. [Verifier](idle_control.py) checks 10,752 retained isolated cases.
- [IAC shutdown parking, startup and airflow memory](idle_memory.md) verifies the seven-state key-off sequence, phase-aligned barometric park, coordinate correction, four learned-air modes and temperature-compensation transfer. [Idle O2 feedback](idle_oxygen.md) verifies the RPM-error/change classes and the stock calibration's disabled alternate gain/zero timing additions. [Memory](idle_memory.py) and [O2](idle_oxygen.py) verifiers retain 6,409 additional rows.
- [Idle target additions, throttle follower and accessory-load transients](idle_transient.md) separates the speed-elevated RPM target, startup air reserve, true TPS/RPM dashpot, anticipatory accessory airflow and learned-mode clamps. [Verifier](idle_transient.py) retains 12,064 original-worker replay rows, including 32 throttle/coast/stop sequences.
- [Range selection, retained idle flags and scheduled execution](idle_state.md) traces the external range input, delayed learned-bank transition, MAP/RPM delta detection, shift airflow, voltage-dependent IAC interrupt inhibition and internal position control. [Verifier](idle_state.py) retains 7,348 cases including 564 consecutive real-scheduler rounds from reset.
- [Vehicle speed capture and accessory-load request](vehicle_accessory.md) resolves TPU edge count and timestamp, no-edge decay, filtered speed and PID $0D, request/feedback debounce, clock deadlines and anticipatory engagement/release airflow. [Verifier](vehicle_accessory.py) retains 5,063 rows including 1,020 real-scheduler rounds from reset.
- [Speed output, P0500 monitor and cooling-related output control](speed_fan.md) traces the TPU mode/period/host-request publication, real DTC set/clear, active-low request debounce and primary fan speed/hold interlocks, and the stock disabled secondary branch. [Verifier](speed_fan.py) retains 10,230 rows including 600 actual scheduler rounds.
- [Accessory feedback, timed release and reengagement](accessory_feedback.md) establishes the stock-disabled P1543/P1544 monitors, live feedback-dependent lockout, overspeed cut, post-output hold, and startup one-shot. [Verifier](accessory_feedback.py) retains 5,756 rows including 1,830 full scheduler rounds.
- [Shared diagnostic manager, reporting and aging](diagnostic_manager.md) maps all 150 diagnostic items, the active/group database, freeze-frame ring, MIL maturation, prior-cycle and 40-warmup aging, readiness, and original Mode $01/$02/$03/$07 formatters. [Verifier](diagnostic_manager.py) retains 38,555 rows including 1,120 scheduler rounds.
- [Remaining idle targets and adaptive reserve redistribution](idle_adaptive.md) verifies the TFT floor, low-voltage dwell and target, applied Bank 2 LTFT-triggered idle increase, inactive secondary/long-idle options, internal target decode and three distinct reserve paths. [Verifier](idle_adaptive.py) checks 21,720 retained original-instruction cases.
- [Coordinated DFCO fuel/spark/airflow](idle_dfco.md) verifies the original two-tick call order, previous-spark-latch fuel-scale handoff, five-state signed airflow, debounced input bypass and recovery. [Verifier](idle_dfco.py) retains 8,646 rows, including 36 coupled 1,670-round worker sequences.
- [J1850 message path](vpw.md) follows vector 25 through the receive queue, worker, dispatch and transmit routines. [Port accesses](vpw_accesses.csv) and [serial call sites](serial_calls.csv) give the individual PCs. An [offline replay](replay_serial.py) checks the selected paths with synthetic events.
- [Reset and interrupts](startup.md) follows the boot entry at `0x000800`, the application entry at `0x020800`, and the relocation of the vector base to `0x040000`. The reference contains executable startup and application code along with the calibration data. This establishes that the image is more than a calibration dump. It leaves the boot source and any additional internal code on the physical processor unverified.
- [Segment directory](segments.csv) lists seven pairs of inclusive bounds at `0x02000C + 8 × (segment − 1)`. Each pair is two big-endian 32-bit offsets. A 16-bit segment number at start + 2 matches the slot in all seven cases. The sum of all big-endian 16-bit words in each span, including the first word, is zero modulo 65,536. This is an integrity observation for this donor only.
- [Two vector tables](vectors.csv) compares 256 longwords per table. Add the relative offset to the appropriate table base. Slot 0 is a stack value. Slot 1 is the reset PC, even in the second table. The application enters at a different address.
- [Selected CPU accesses](accesses.csv) records the first eight writes at each entry and the bit-3-set paths for slot 25. Numeric values have a source and width. Physical device identities remain open.

In physical order the contiguous low spans are **2, 3, 4, 5, 7, 6** from `0x008000` through `0x01491B`. Span 1 runs from `0x020000` through `0x066F13`. Together they cover 342,064 bytes. Unlisted ranges include live reset code. Do not infer free space from the directory. Segment 6 contains vehicle-specific data and its ID field is intentionally blank.

## Persistent semantic trace ledger

Use the installed **ROM Semantic Trace** skill against `blackbox/.romtrace/96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc/`.
The initial two append-only batches import the existing atlas and selected
subsystem contracts; the third traces a new [demand-change latch lifecycle](delta_latch_lifecycle.md).
The fourth records [scheduler-driven shutdown, checksum retention and restart](shutdown_retention.md),
including independent single-low and corrupt-retention controls.
Batches five through seven [catch up the full existing evidence corpus and worker contracts](semantic_trace_catchup.md),
with a [verified portable ledger archive](checkpoints/blackbox_romtrace_ledger_9b4ca30a.zip).
Batch eight resolves [active-run restart, retention admission and pending report item 3](alternate_reset.md),
with a [new verified portable ledger archive](checkpoints/blackbox_romtrace_ledger_25bf6221.zip).
Batch nine reproduces the [wider executable inventory](executable_inventory.md): 77,321 rooted instructions,
281,236 decoded bytes and 9,208 unclassified bytes after explicit exclusions.
[Portable nine-batch ledger](checkpoints/blackbox_romtrace_ledger_90281840.zip).
Batch ten [consolidates the 26-suite PC-entry coverage](execution_coverage.md): 33,086 unique starts
and 119,982 instruction bytes reached, 42.6624% of decoded executable bytes.
[Portable ten-batch ledger](checkpoints/blackbox_romtrace_ledger_3b37f092.zip).
Each event has a predecessor hash. The raw BIN stays outside the tracked tree.
The imported evidence is historical/reported unless a new original-byte or
replay check explicitly establishes the observation; do not interpret imported
labels, sample traces or graph edge count as complete semantic coverage.

Run the skill's `trace.py status --store <ledger>`, `verify --store <ledger>
--rom <private donor>`, and `neighbors --store <ledger> --id ram:ff9c38
--depth 2`. Continue from the recorded resume queue; append revisions instead
of modifying historical event files. The bootstrap script
[semantic_trace_seed.py](semantic_trace_seed.py) is for a new empty ledger or
explicitly recovering the exact first structural import only. Do not reseed an
existing investigation. The current batch head and backup are independently
verifiable using the skill's verify and restore commands.

## Reproduce

Use Python 3.9+ with the standard library. From the repository root, run the snapshot tests with no BIN present.

```sh
python3 -m unittest discover -s blackbox -v
```

For full verification, keep the private donor locally in the ignored `blackbox/private/` directory. The public tree contains only derived evidence. The verifier checks size and exact SHA-256 before decoding any fields. It opens the image read-only.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/reference.py "$BLACKBOX_BIN"
python3 blackbox/serial_trace.py "$BLACKBOX_BIN"
python3 blackbox/flash_access.py "$BLACKBOX_BIN"
python3 blackbox/qspi_inventory.py "$BLACKBOX_BIN" --static-only
python3 blackbox/qspi_sensors.py "$BLACKBOX_BIN" --static-only
python3 -m unittest discover -s blackbox -v
```

Use `--emit` with a different new folder for each verifier to write separate reports. Without that option each verifier compares its checked-in reports. The optional reference-image test also changes a word in each span in memory to check that the sum test detects each change.

### Optional offline serial replay

The static tests above require only the standard library. The replays additionally require Unicorn 2.1.4 and the same private donor. Run them in a disposable Python environment.

```sh
python3 -m pip install unicorn==2.1.4
python3 blackbox/replay_serial.py "$BLACKBOX_BIN"
python3 blackbox/replay_reset.py "$BLACKBOX_BIN"
python3 blackbox/replay_security.py "$BLACKBOX_BIN"
python3 blackbox/qspi_inventory.py "$BLACKBOX_BIN"
python3 blackbox/qspi_sensors.py "$BLACKBOX_BIN" --jobs 4
python3 blackbox/actuator_path.py "$BLACKBOX_BIN"
python3 blackbox/engine_reference.py "$BLACKBOX_BIN"
python3 blackbox/airflow.py "$BLACKBOX_BIN"
python3 blackbox/fuel_control.py "$BLACKBOX_BIN"
python3 blackbox/transient_fuel.py "$BLACKBOX_BIN"
python3 blackbox/spark_control.py "$BLACKBOX_BIN"
python3 blackbox/idle_control.py "$BLACKBOX_BIN"
python3 blackbox/idle_memory.py "$BLACKBOX_BIN"
python3 blackbox/idle_oxygen.py "$BLACKBOX_BIN"
python3 blackbox/idle_transient.py "$BLACKBOX_BIN"
python3 blackbox/idle_dfco.py "$BLACKBOX_BIN"
python3 blackbox/idle_adaptive.py "$BLACKBOX_BIN"
python3 blackbox/idle_state.py "$BLACKBOX_BIN"
python3 blackbox/vehicle_accessory.py "$BLACKBOX_BIN"
python3 blackbox/speed_fan.py "$BLACKBOX_BIN"
python3 blackbox/accessory_feedback.py "$BLACKBOX_BIN"
python3 blackbox/diagnostic_manager.py "$BLACKBOX_BIN"
python3 blackbox/trace_alternate_reset.py "$BLACKBOX_BIN" --emit /tmp/alternate_reset.csv
```

The first command after installation calls selected routines in isolation. The second starts five fresh CPUs at the reset vector and checks their output against [reset.csv](reset.csv). The third checks the isolated security formatter and QSPI completion. The fourth exercises all eight static read builders and follows 809 modeled QSPI completions with live command and TX queue checks. The fifth runs 38 separate cold boots, injecting response bytes in the QSPI model, and checks the factory PID responses plus selected persistent RAM. The sixth executes the two compensations and command publication paths in isolation with synthetic state, checking all 256 codes, 360 whole-parent trials and 136 wrapper-gate cases. The seventh checks the reference-speed timeout and normal per-channel publication with 790 isolated cases and three independent cold boots. The eighth checks the MAF capture, air-charge recurrence and base-fuel normalization, including 39 running base calculations across three new cold boots. The ninth checks the mixture ratio and reciprocal divisor, separate enrichment clocks, deceleration eligibility and countdown, and observes the stock fuel-enable fault in three modeled boots. The tenth checks the fuel-film recurrence, demand history, upstream command, two-bank trim learning and application, normal closed-loop feedback, rear-sensor filtering with learning inactive, mode/readiness gates and 39 upstream calculations in three modeled boots. The eleventh checks the base spark surfaces, temperature axes, retard and severity state, deceleration spark state, angle limits, reference-phase capture, timing and dwell-like register writes, and Mode 01 PID $0E. The twelfth verifies idle target, feedback and stepper-output workers in isolation. The thirteenth checks shutdown/park and four-mode memory, and the fourteenth verifies idle-specific oxygen feedback in the stock calibrated state. The fifteenth verifies target addition ramps, speed compensation, startup airflow decay, accessory pre-engage/release and the throttle follower with sequential state. The sixteenth checks the signed DFCO air-state machine, its discrete input and barometric gain, including the coordinated request, fuel scale, spark and air workers in their static order. The seventeenth verifies the remaining idle target contributors, incremental learned-air and reserve transfers, independent low-RPM reserve and moving decay in bounded original workers. The eighteenth verifies the range and retained-state producers, and an actual reset/scheduler scenario through bank changes, air-feedback admission and disabled/re-enabled IAC interrupts. The nineteenth verifies TPU vehicle-speed capture and filtering, the original speed PID, accessory input debounce, output interlocks and a complete pre-engagement/release sequence with scheduler-driven airflow. The twentieth verifies the speed-dependent TPU mode and ordered hardware writes, P0500 qualification and real diagnostic-manager state, primary cooling output timing and simulated input-to-latch integration, and stock secondary-disable behavior. The twenty-first verifies feedback timing, disabled accessory DTCs, startup one-shot, post-output hold admission, overspeed release and full scheduler-driven automatic reengagement. The twenty-second verifies the all-item DTC database, immediate fail/pass manager, warning maturation, shutdown aging, freeze-frame ring, reporting, readiness and full reset/scheduler integration. See the [hardware model and limitations](reset.md#hardware-model) for how those runs advance.

## Next comparison

Compare the physical unit's read against the donor before transferring OS-specific addresses. The [PCM Hammer controller list](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/ECU/Controllers/BlackBox.cs#L31) associates this OS with different service numbers. A passive capture can help check the inferred status classes and the link between CPU-side events and frames. The [QSPI inventory](qspi_inventory.md#next-investigation) identifies literal bus signatures for the hardware comparison and RAM access targets for the next firmware trace. Keep raw captures, scan logs and VINs private.

### Architecture references

- [Motorola MC68332 user manual](https://community.nxp.com/pwmxy87654/attachments/pwmxy87654/coldfire/13972/1/MC68332UM.pdf) for CPU32 exception processing and absolute short addressing. Used as an interpretation aid, without assigning a specific MCU to the board.
- [Intel 28F400BX family data sheet](https://downloads.bl4ckb0x.de/download.intel.com/design/archives/flash/docs/29050101.pdf) for the external memory organization.
- [PCM Hammer Black Box controller definition](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/ECU/Controllers/BlackBox.cs) for the tool's model of this family.
