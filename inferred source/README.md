# Inferred BMHM $31 source

This directory reconstructs how the factory firmware could have been organized
as source. It uses controller-level names, functions, and decisions grounded
in the factory code. Names and function boundaries are inferred. The separate
[stock assembly](../source/stock_assembly/bmhm-stock.s) builds the 27C512 image
and supplies the address reference for this work.

| Recovered source | Factory scope | Behavior |
|---|---|---|
| [startup.c](startup.c), `bmhm_external_reset` | `$FFFE → $FC29 → $7100–$7162`, including `$CC7C–$CCC0` | Latch the external-reset cause, set the stack, configure the relocated CPU registers, initialize the board latches and SCI, then clear the initial ASIC command words. |
| [startup.c](startup.c), `bmhm_arm_first_tick` | `$7459–$746B` | Clear pending timer flags, set TOC3 eight counts beyond the sampled counter, and write the initial interrupt mask. |
| [scheduler.c](scheduler.c), `bmhm_dispatch_slot` | `$7A44–$7A84` and the 16 words at `$7A85–$7AA4` | Call the slot selected by the current phase, clear busy on return, optionally update the peak time, and choose between interrupt return and a pending pass. |

The C uses [controller.h](controller.h) for hardware transactions and native
call boundaries. The host adapter observes word transactions in big-endian
order and records interrupt mask changes. The native assembly implements the
actual JSR, RTS, RTI, and WAI frames, condition codes, and interrupt admission
timing. The scheduler reconstruction begins after timer admission and fast
groups, and calls the resident slots through the adapter.

## Verify against the factory ROM

From the repository root, run on a host with Python 3 and a C compiler:

```sh
python3 'inferred source/verify.py' -v
```

[verify.py](verify.py) compiles the C with warnings treated as errors and runs
the comparable factory instructions in the HC11 emulator. It compares
ordered writes, word reads, calls, and the dispatch exit where applicable.
Cases cover both board-control calibration branches, two supplied latch values
during board initialization, timer wrap, all 256 phase bytes, delayed phase
changes, profiling ties, and pending-pass reentry. The selector replay uses a
stand-in slot return to isolate the handoff from the slot bodies.

The next uncovered joins are startup from `$7164` through retained-state
recovery and WAI, and TOC3 admission from `$793D` through the fast groups.
The first REF interrupt handler starts at `$74EA`.
