# Black Box USB service interface — revision 0.1

**Bench design draft. Not electrically tested, not a PCB, and not ready for attachment to an unverified PCM.** This adds two separate logic-side interfaces alongside the existing [physical VPW bench transceiver](../README.md). None of these sheets changes the donor ROM analysis or the original PCM hardware.

## Reviewed evidence and boundaries

- Main reviewed at `427eacdfbb77110babe55357b2e1cdfaaaa49e0d`; ROM-trace ledger batch 13, head `00bc43b7baa51768e50cd2210a3f3279337bb1e061d71aa4d8b066d61f057abe`. The latest tracked analysis covers 55 normal-return helper contracts, 620 sampled replay cases, and 443/479 bounded table-coordinate cases. The physical 16250279 has not been matched to the donor OS 16263425. Donor SHA-256 `96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`. This is a review of the tracked analysis, not a new raw ROM or ledger replay.
- The [J1850 analysis](../../vpw.md) establishes a separate memory-mapped controller, status/control at FF9000 and data at FF9001. The donor uses CSBAR6=FF90, CSOR6=F820, CSPAR1=00EE or 00A2. CSBAR6 defines the FF9000–FF97FF selection; this is not proof that all addresses are decoded uniquely by the external IC. CSPAR1[1:0]=10 selects an 8-bit port on DATA15:8 under the MC68332 model. CSOR6 uses synchronous ECLK cycles, not a UART/SPI or conventional software-initiated DSACK cycle. Word instructions can therefore cause two byte cycles.
- A new trace target follows from CSPAR1[9:8]=00: CS10/ADDR23 is reassigned to the discrete ECLK output (MC68332 132-pin reference 125; physical route unverified). Do not substitute CLKOUT. IRQ1 is a hypothesis based on vector 25, not a confirmed wire or electrical behavior. The DLC IC pinout remains unknown; initial BDM and DLC header matches and partial paths are reported below. The [flash analysis](../../flash_access.md) remains independent.
- **132-pin candidate package (owner identifies a likely 132-lead package with pin 1 at top center; 33 leads per side and function match to be confirmed).** The numbers formerly mislabeled as 144-pin actually match Motorola MC68332TS/D Figure 2 (132-pin QFP). Verified against the figure drawing, they are restored in a separate reference column only. The Delco-marked CPU variant, orientation and pin functions remain physically unverified; the board-header fields distinguish owner-reported direct continuity from partial/open paths and unverified signals. Do not wire or drive a numbered lead until its identity is independently proven. See the [132-pin reference map](mc68332_132_reference.csv), which is not a measured PCM netlist.

## Files

- [BDM schematic PDF](BDM_Bench.pdf) / [KiCad source](BDM_Bench.kicad_sch)
- [Parallel DLC schematic PDF](DLC_Parallel_Bench.pdf) / [KiCad source](DLC_Parallel_Bench.kicad_sch)
- [BOM](BOM.csv), [CPU continuity targets](cpu_trace_targets.csv), [90-via map](header_map.csv), [reported continuity ledger](continuity_measurements.csv), [combined RP GPIO allocation](integration_gpio.csv)
- [Pin intent and netlists](BDM_Bench.intent.json) ([BDM native](BDM_Bench.actual.xml), [DLC intent](DLC_Parallel_Bench.intent.json), [DLC native](DLC_Parallel_Bench.actual.xml))
- [Electrical rule results BDM](BDM_Bench.erc.txt) / [DLC](DLC_Parallel_Bench.erc.txt), [verification](verification.txt)
- `build_interfaces.py`, `verify_interfaces.py`: reproducible native schematic/netlist contract. Open each .kicad_sch with the supplied symbol library, table and project. No physical connector footprints/PCB layout are assigned. Connector numbers are adapter patch positions, not PCM development-header pads, not RP2350 package pins.

## Power and mode partition

RP2350 USB supplies the host board's regulated 3.3 V, not raw VBUS. PCM is independently powered through a fused, current-limited bench harness. Connect verified logic ground first with both supplies off. PCM VIO must be measured; the design is intended for a verified 3.3 V or 5 V logic domain within the devices' rated operating conditions. Feed VIO only to B-side translator supplies / target pullups; **never connect it to RP_3V3**. No target supply or external signal on these pages is 12 V or the physical 7 V VPW line. Keep grounds and short signals alongside one another; no long Dupont wires for active parallel emulation. Characterize the additional target regulator load and decoupling/inrush with a dummy supply. Do not attach either module if signal levels are out of range or if rail/ground identity is uncertain.

U1/U2 transceivers use partial-power-down isolation; the OD gates are rated for 5.5 V open-drain output and Ioff. Confirm specific device and supply range in source datasheets. Off-state isolation at valid off/on voltages is not proof of rail-ramp behavior. Connect/disconnect only powered off. No target data-bus pulls: DATA8, 9 and 11 participate in CPU reset configuration.

One RP2350 can reserve GP2/GP3 for existing VPW, GP4–9 and GP28 for BDM, GP10–21 plus GP0/22/26/27 for parallel DLC. Confirm exposed GPIOs on the exact module, not the RP package numbers. Shared ground and 3.3 V are common across boards. On boards with internal GPIO assignments, revise before wiring.

## BDM circuit

J2 is an AN1230-style 10-pin patch, not a claim that PCM already has a standard 10-pin socket.

| J2 | Target | 132-pin MC68332 reference | Direction at BDM |
|---:|---|---:|---|
| 1 | DS# | — | NC (not used) |
| 2 | BERR# | — | NC (not used) |
| 3,5 | VSS | verify reference VSS and board ground | ground |
| 4 | BKPT#/DSCLK | 56 | host sink |
| 6 | FREEZE | 58 | target → host |
| 7 | RESET# | 68 | bidirectional, host sink and monitor |
| 8 | IFETCH/DSI | 55 | host sink only after FREEZE |
| 9 | regulated VIO | verify actual supply | target → translator |
| 10 | IPIPE/DSO | 54 | target → host |

U1 is wired B→A only; GP28 detects translated target VIO presence (not a calibrated voltage reading). U2 sinks BKPT/DSCLK and RESET; U3 sinks DSI only when the translated FREEZE signal is high and GP5 requests low. Shunts JP1–3 independently isolate drive paths; keep all open at first. The 10k host-side pulls default sink requests low. Existing PCM RESET pull-up must be located and verified. R11/R12 optional 2.2k target-side pullups are DNP until verified; install only with compatible VIO, existing bias and allowable load on normal IFETCH output. For illustration, 2.2k and 100 pF reach 70% in ~0.265 us, with max static current 2.5 mA at 5.5 V; actual waveform is the criterion. 47 ohm series damping does not replace current limiting.

Bring-up:
1. Scope normal RESET#, FREEZE, BKPT/DSCLK, DSI/IFETCH and DSO/IPIPE with high-impedance probes; trace to 90-pad header powered off. Verify that the shared DSI line is CPU-driven during normal operation.
2. Test translator supply removal and output behavior with dummy target. Use known pullups, released shunts and GP4/5/8 low; confirm no forced lows. With PCM outputs/actuators all disconnected, verify reset and BKPT open-drain paths separately; no write operations.
3. Hold BKPT low at reset release per CPU32 BDM entry convention. Observe FREEZE and verify timing before closing DSI shunt. BDM host clocks only after FREEZE, start slowly (50–100 kHz trial, scope actual pull-up edge rates); use CPU32 17-bit transaction format. Handle a lost FREEZE/reset and watchdog by aborting and releasing requests. Do not treat a FREEZE assertion as proof that an application is safe to halt.
4. First prove read-only registers and repeatable image reads with matching hashes. Compare a physical flash programmer backup if available. No erase/program until the actual flash device, VPP, bus width and independent recovery plan are verified. BDM alone is not yet a demonstrated brick recovery mechanism.

## CPU-side parallel DLC circuit

J2 data order: J2.3–10 = CPU DATA8–15 = RP GP10–17. J2.11–16 = CS6#, A0, R/W, ECLK, candidate IRQ1#, RESET#. 33 ohm target-facing stubs for damping; not collision protection. U2 captures CPU control signals only (B→A). U1 transfers data with hardware DIR and /OE. Firmware selects the eight RP pins as inputs by default; preloads a byte and establishes direction with /OE disabled before requesting READY on a read. Firmware must return pins to input state before the next B→A transfer. PIO/DMA should do the critical turnaround, not USB or a general-purpose interrupt handler.

**No card should drive the data bus against the original DLC.** A present and powered original peripheral is the first monitor target. J3 is the OEM side of physically separated CS and IRQ paths; its pins are only candidate connections until traced. Verify IRQ isn't wired-OR with other devices before isolation. Use an exclusive keyed mode plug, changed only with both supplies off:

| J4 | STOCK / passive monitor | EMULATE / bench only |
|---|---|---|
| 1–2 | bridge CPU CS6# to OEM CS# | open; OEM CS# held high via R29 |
| 3–4 | bridge OEM IRQ# to CPU IRQ# | open |
| 3–5 | open | bridge CPU IRQ# to emulator open drain |
| 6–8 | strap low | open |
| 6–7 | open | strap high at RP_3V3 |

STOCK restores the original CS/IRQ paths without USB power. First monitor **without cutting traces**, leave the original connections intact, and connect only the receive-only sensing patch and stock strap, after proving the adapter outputs high-Z. J3/J4 cut-side architecture comes later. EMULATE requires measured proof that OEM DLC data outputs are high impedance when deselected, including power-up, reset, brownout and IRQ cases; otherwise physically isolate those data outputs too. Pull-up R30 is DNP; fit an appropriate target pullup if the original CPU-side IRQ pull-up is absent. If neither plug is installed after path cuts, the PCM lacks a functional DLC; this is not an automatic failover. No live mode switching or vehicle use.

Combinational truth contract:
```
ARM       = STRAP AND FW_ARM
DIR       = ARM AND RW               (1: RP → PCM)
SELECT    = NOT CS6_N AND ECLK AND RESET_OK
DATA_OE_N = NOT (SELECT AND (NOT DIR OR READY))
IRQ_SINK  = ARM AND IRQ_LO             (open drain)
```

- STOCK: only B→A during selected ECLK reads and writes, regardless of firmware ARM request.
- EMULATE: writes B→A; reads A→B only when READY is asserted during the selected phase. No read response is possible until PIO and register model are running. RESET low disables the data translator through U3/U4.
- The truth table is checked for all 256 Boolean combinations, **not** for dynamic hazards. Propagation through U2, 2–3 gates, U1, RP PIO synchronization/direction changes, signals' actual phase, and trace/stub capacitance all consume timing margin. The MC68332 comparison timing table A-8/A-8a includes a 25 ns read setup, 5 ns read hold, and ECLK synchronous access budgets dependent on clock and EDIV. These are comparison values, not measured PCM limits. Scope CS6/ECLK/RW/A0/DATA and measure read/write setup/hold and actual non-overlap. If READY or DIR is stale, or ECLK phase/delay is not adequate, the simple gating may fail; revise using a latched direction/enable or dedicated timing logic before any emulation. The 33 ohm resistors cannot safely absorb deliberate contention.
- Capture OEM startup and diagnostic exchanges, decode the ordered byte cycles at FF9000/FF9001, model its status/command changes, FIFO, IRQ clearing and reset defaults. Do not infer every bit from protocol payload alone. USB uses a queue to the controller model; PIO must respond from local data without waiting for a host USB round-trip. Validate with quiet PCM bench tasks and repeated fixture replay. No 4x or vehicle-network compliance is asserted. OEM physical VPW functionality is retained in STOCK; EMULATE would require the separate VPW physical transceiver plus a tested firmware bridge if the original external network must still work.

## References

- [MC68332 User's Manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf): §4.8, Appendix D CSPAR1/CSOR6, Appendix A ECLK timing and Figure A-15, reset configuration. Use the matching package diagram only after the actual package is identified.
- [Motorola AN1230 — CPU32 Background Debug Mode](https://www.nxp.com/docs/en/application-note/AN1230.pdf): BDM connector and serial protocol.
- TI: [SN74LVC8T245](https://www.ti.com/lit/ds/symlink/sn74lvc8t245.pdf), [SN74LVC2G06](https://www.ti.com/lit/ds/symlink/sn74lvc2g06.pdf), [SN74LVC1G38](https://www.ti.com/lit/ds/symlink/sn74lvc1g38.pdf), [SN74LVC08A](https://www.ti.com/lit/ds/symlink/sn74lvc08a.pdf), [SN74LVC00A](https://www.ti.com/lit/ds/symlink/sn74lvc00a.pdf).
- [Existing hardware trace work PR #73](https://github.com/snow663/7427HWContract/pull/73): preliminary 90-pad/connector indexing, not a measured netlist.

- [Motorola MC68332 Technical Summary, p. 7, Figure 2](https://www.farnell.com/datasheets/2293642.pdf#page=7): verified 132-pin top-view drawing. CSV side position counts top/bottom left-to-right and left/right top-to-bottom. ECLK is a configurable CS10 alternative inferred from the SIM register model, not printed as ECLK in the package figure.

## JDEV physical coordinate convention and first continuity batch

Component-side view: CPU pin 1 at top center, barcode row and via array above CPU, blue FPC toward the left, Intel flash toward the right. A = barcode/board-edge row, B = middle row, C = CPU-side row. Position 01 at left (FPC end), 30 at right (flash end); pin 1 approximately aligned with column 04. Through-hole vias, not a proven connector. Keep the owner-selected 3×30 coordinate convention; the label obscures some pads. Do not mirror the map when accessing the opposite face.

| CPU lead | MC68332 reference signal | JDEV reported pad |
|---:|---|---|
| 54 | IPIPE/DSO | C18 |
| 55 | IFETCH/DSI | C20 |
| 56 | BKPT#/DSCLK | A02 |
| 58 | FREEZE | A01 |
| 68 | RESET# | A19 |
| 1 | VDD candidate | C30 |
| 2 | VSS candidate | C27 |

All seven matches are owner-reported continuity beeps, not resistance measurements or powered function verification. In particular C30 and C27 are **candidate** VDD and VSS via CPU pins 1 and 2, not yet independently verified voltage/ground rails. No other pad is presumed connected unless separately reported below. Preserve exact endpoint evidence separately from architectural signal hypotheses. The existing circuit drawings remain bench drafts and no drive paths have been connected.

## DLC control trace batch (owner report)

| CPU lead | Reference signal | Reported location / route | Evidence state |
|---:|---|---|---|
| 121 | CS6# | B10 | continuity beep |
| 125 | ADDR23/CS10/ECLK | B02 via apparently unpopulated series component/jumper | open/partial; not a usable direct signal |
| 90 | ADDR0 | C12 | continuity beep |
| 79 | R/W | A09 | continuity beep |
| 77 | PF1/IRQ1# | apparent two-resistor series route to CPU 78 (PF0/MODCLK); midpoint branches to an unpopulated component/jumper whose other end appears ground | visual/partial; no header pad or resistance yet |

The owner identifies the same unidentified IC (provisional endpoint ID CANDIDATE_DLC_IC) at CPU R/W (79), CS6 (121), and ADDR0 (90). R/W was described as routed from the CPU to that IC terminal first and then to JDEV A09; this is physical routing, not proof that the IC internally forwards the signal. The CS6 and ADDR0 connections are owner-reported as reaching the same chip, with their JDEV endpoints previously reported as B10 and C12. This converging evidence, especially the donor-specific CS6 selection, strongly supports a CPU-facing memory-mapped controller or integrated ASIC rather than solely a physical VPW transceiver. Actual device marking, package pin numbers, per-net resistance, upper byte bus and communication behavior remain unverified. Do not assume every unspecified path or physical layer function.

The ECLK mapping is a route hypothesis until the two terminals of the vacant footprint and the CPU/header endpoints are checked independently. Do not bridge it. The IRQ network is not a verified interrupt source or direct net; **do not short or drive the optional midpoint ground path**. The MC68332 model samples MODCLK during reset for clock-source selection (User's Manual §4.6.3.2); the Delco variant and actual resistor purposes remain unverified. Determine both resistor values and endpoint connections, then scope candidate IRQ1 in normal operation. Capture remains possible with independent control inputs only after actual timing and signal identities have been proven.

## Next action: remaining DLC targets

Independently confirm the candidate VSS and regulated VDD at C27 and C30, and record resistance both directions relative to the meter leads. Next locate DATA8–15 (100, 99, 98, 97, 94, 93, 92, 91). Independently trace the sides of the vacant ECLK footprint, and the two resistors and vacant ground-branch footprint near CPU 77/78; do not populate either footprint. Keep the board unpowered for continuity measurements. Preserve the reported BDM results and measure actual rail voltage and waveforms only after confirming power and ground. No probing with drive enabled. Do not use the proposed interconnects as a substitute for the physical net map.
