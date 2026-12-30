# Native 7427 — hardware foundation v0.1

**Simulation-only engineering base, not a flashable release or an
engine-running controller.** Target GM 16197427. The factory BMHM $31 ROM
remains the immutable behavior/workload comparator. This new derivative
is not the frozen factory reconstruction, Rev B, the existing standalone
branch, or the historical [replacement OS prototype](../replacement_os/README.md).

## Reproduce the image

Run from the native 7427 directory using Python 3.11 or later:

```sh
python source/hardware_baseline/build_baseline.py
python source/hardware_baseline/build_baseline.py --check
python source/hardware_baseline/verify_baseline.py
```

- [7427_base_v0.1_sim.bin](7427_base_v0.1_sim.bin): 65,536-byte absolute
  address image. Below $4000 is padding, not runtime RAM or I/O content.
- [7427_base_v0.1_sim.hex](7427_base_v0.1_sim.hex): sparse, addressed Intel
  HEX, data records for executable and vectors only. The HEX checksum is
  record integrity, not an OEM calibration/image-validity checksum.
- [base.asm](base.asm), [build manifest](build_manifest.json), [vector allocation](vectors.csv),
  and [I/O allocation](io_allocation.csv) are the authoritative source,
  image hashes and ownership records. [Board I/O candidates](board_io_candidates.csv) records stock-observed endpoints and prospective owners without granting access; it is a cross-reference, not an electrical netlist. The emitter reuses the repository's
  strict reviewed HC11 instruction subset with decoder checks; it is
  not a general-purpose assembler.

There are 236 executable bytes at $7100–$71EB, 64 vector bytes at $FFC0–$FFFF
and FF fill everywhere else. The mapped $4000–$FFFF ROM window is 48 KiB.
No factory calibration, mask code/header, service/programming transport,
actuator driver, or engine-control algorithm is included. Do not write this
image to a vehicle PCM. Bench startup and board resource qualification are
separate work, not implied by simulation.

## Hardware foundation

| Function | v0.1 |
|---|---|
| Reset entry | $7100; known internal RAM/stack anchor SP=$03FF |
| COP reset | $7105; same initialization, separate recorded cause |
| Clock monitor | $71E4; park without touching relocated registers |
| CPU setup | INIT03, OPTION B8, TMSK2 03, OPT2.5 clear, BPROT 1B |
| Bus config | Stock F1-style chip-select values at $305C–$305F, HPRIO 15 |
| Interrupt timebase | OC3 vector $FFE4→$71A0, relative compare +819 timer counts |
| Reference observation | IRQ $FFF2→$71B8, count and sampled TCNT only |
| Unowned vectors | $71C8 trap, disable active mask/SCI/SPI, watchdog-serviced park |
| Timer output actions | Disconnected through CPU TCTL1/OC1M; other timer masks disabled |
| SCI/SPI | Disabled; BAUD 04 recorded, no traffic |
| Board I/O, ADC, GPIO latches/directions | Unassigned, not written |
| Idle | WAI, watchdog service, no algorithm dispatch |

The source anchors are [stock assembly](../stock_assembly/bmhm-stock.s)
($7100–$711A, $CC7C–$CCAF), the [CPU/chip-select map](../../docs/investigations/REVB_CS_EN_ADDRESS_MAP.md),
[factory interrupt timing](../../docs/analysis/FACTORY_INTERRUPT_AND_TIMING_CLOSURE.md)
and [stock vector map](../../maps/structure/factory_global_vectors.csv).
The stock four live sources are REF, OC1, OC3 and SCI. Only OC3 and REF
observation are admitted by this intentionally restricted derivative.
The fixture demonstrates 819 counts × divide-16 = 13,104 nominal E-clock
cycles, not actual oscillator frequency or an unconditional deadline.
Timer flags and IRQ edges can coalesce under overload; the counters record
admitted events, not a guaranteed elapsed-time/edge-count measurement.
The source does not assert real CPU or chip-select electrical equivalence.

## Owned low RAM, address independent of future calibrations

| Address | Field |
|---|---|
| $0000–$0001 | $7427 binary boot-complete signature |
| $0002–$0003 | Admitted OC3 count, unsigned modulo 65536 |
| $0004–$0005 | Admitted REF count, unsigned modulo 65536 |
| $0006–$0007 | Last sampled REF TCNT word |
| $0008 | Unexpected-vector latch |
| $0009 | Reset cause: 1 external, 2 COP, 3 clock monitor |
| $000A–$03BF | Not yet allocated |
| $03C0–$03FF | Provisional stack reservation (64 bytes); re-evaluate on each module |

An event's snapshot or multi-byte counter is not automatically atomic
to arbitrary external readers; future foreground/ALDL interfaces must
define their concurrency protocol. No EEPROM writes or low-memory padding
interpretation are permitted.

## Verification and remaining qualification

Seven executable-byte tests verify deterministic binary and HEX address
membership, reset order and inventory, disabled vector trapping,
REF-only observation, 84 counter-selected OC3 compares through a
16-bit wrap, reset-class handling, and observed instruction-clock costs.
The F1-shaped fixture explicitly models 1 KiB RAM and 96 CPU registers,
relocation, divide-16 compare flags, WAI/RTI and modeled interrupt entry.
No external IO1/IO2 writes are permitted by the fixture. The ordinary
interrupt workload observation is:

| Fixture interval | E cycles |
|---|---:|
| Reset to first WAI | 215 |
| INIT write instruction start | 16 |
| TMSK2 write instruction start | 28 |
| OC3 service from WAI through RTI | 48 |
| Idle return to WAI, including next stack frame | 27 |
| REF service from WAI through RTI | 38 |

These are deterministic observed simulator values, not measured CPU
bus phases, physical watchdog proof or WCET. The separate fresh simulator
does not yet implement every opcode in this baseline (e.g. immediate
ANDA), so this is not a second-core execution certificate. Chip-select
routing, input wiring, physical timer phase, watchdog expiry, board-output
default levels, firmware loader format and physical interrupts remain to
be qualified. Undefined board-output electrical states must never be
inferred inactive merely because software did not command them.

## Future controller roadmap

The [OEM system design proposal](design/OEM_SYSTEM_DESIGN_PROPOSAL.md) is the board-level roadmap: preliminary retain/redesign/option/omit/hold decisions, a gap register for brainstorming, and final architecture review gates. It precedes system implementation and must be reviewed before the new module specifications are finalized. The [owner decision register](design/OWNER_REVIEW_DECISIONS.md) records the completed preliminary designation pass (82/82), its [submitted JSON](design/7427_owner_decisions.json), and the agenda for creative engineering review separately from the original proposal. The standalone [decision questionnaire](design/7427_decision_questionnaire.html) provides one-at-a-time review, recommendations, local progress, and JSON import/export. Download and open it in a browser; return the exported decision JSON for a subsequent repository update. The file is seeded with the submitted decisions and retains the original recommendations; a previously saved browser session can override these defaults, so import the recorded JSON to restore the submitted snapshot. It is not a live GitHub write interface.

The [creative engineering review questionnaire](design/7427_creative_review_questionnaire.html) is the second-round, 36-question concept review. It builds on the recorded OEM dispositions without changing them. Choose a proposed approach, enter an alternative, delegate, defer, or skip; return the exported answer JSON even if incomplete. Recommendations are provisional and unselected by default. This review does not authorize implementation or hardware operation. The [creative engineering review record](design/CREATIVE_ENGINEERING_REVIEW.md) preserves all 36 submitted responses and their [unaltered JSON](design/7427_creative_review_answers.json), summarizes the proposed architecture, and identifies the remaining questions for final review. The R6 donor and integration boundary remain unresolved.

## New module specification — not constrained by the factory table layout

Start each subsystem by defining the physical job, then derive the necessary
calibration and code representation. Do not reserve a generic fixed-size
table, preassign algorithm RAM, or select a resolution before studying the
domain and error budget.

For each new subsystem, record:

1. Physical quantities, units, observable inputs/outputs, valid domain,
   failure cases and timing/ownership contract.
2. The factory executable reference, calibration identity, semantic parameter
   mapping and measured workload; distinguish calibration-only variation.
3. Intended mathematical model, ideal physical model (including assumptions)
   and independent measured observations with uncertainty.
4. Table dimensions, axis breakpoints/ranges, units, interpolation,
   quantization, integer widths, signedness, overflow/saturation and error
   budgets derived from accuracy needs. Compare candidate sizes and methods;
   no predetermined table sizes or calibration memory addresses.
5. Persistent differential scenarios across calibrations and state histories;
   command/timing tolerances, mode/diagnostic transitions, worst-case
   numerical errors and CPU budget, interrupt contention, RAM/stack/ROM.
6. Admit the implementation only after the factory-baseline non-regression
   and intentional-improvement criteria are met. Generate XDF/ADX definitions
   from the actual linked layout and declared scaling.

This is a development sequence, not authorization to add actuator outputs:
qualify board I/O and input acquisition first; then scheduler and resource
ownership, isolated physical output interfaces, and individual algorithms
with their new specs and simulations. Engine operation remains prohibited
until its separate integrated hardware, fault and execution evidence exists.
