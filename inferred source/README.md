# Inferred BMHM $31 source

This directory reconstructs how the factory firmware could have been organized
as source. It uses controller-level names, functions, and decisions grounded
in the factory code. Names and function boundaries are inferred. The separate
[stock assembly](../source/stock_assembly/bmhm-stock.s) builds the 27C512 image
and supplies the address reference for this work.

| Recovered source | Factory scope | Behavior |
|---|---|---|
| [startup.c](startup.c), `bmhm_external_reset` | `$FFFE → $FC29 → $7100–$7162`, including `$CC7C–$CCC0` | Latch the external-reset cause, set the stack, configure the relocated CPU registers, initialize the board latches and SCI, then clear the initial ASIC command words. |
| [startup.c](startup.c), `bmhm_boot_to_wait` | `$7164–$74D0` and startup helpers | Clear working RAM, admit manufacturing mode or check calibration and retained state, seed controllers and the scheduler, then prepare the foreground wait. |
| [startup.c](startup.c), `bmhm_arm_first_tick` | `$7459–$746B` | Clear pending timer flags, set TOC3 eight counts beyond the sampled counter, and write the initial interrupt mask. |
| [interrupts.c](interrupts.c), `bmhm_admit_toc3` | `$FFE4 → $793D–$7988`, including `$7B6D–$7BA6` | Advance and acknowledge TOC3, check the IRQ stack, run fast IAC/ADC/current service, and route to factory mode, the dispatcher, or a busy return. |
| [interrupts.c](interrupts.c), `bmhm_first_reference` | `$FFF2 → $74EA–$755D`, with the factory and first-crank RTI tails | Acknowledge a manufacturing REF or schedule the normal compare, publish REF state, and qualify the crank path. |
| [scheduler.c](scheduler.c), `bmhm_dispatch_slot` | `$7A44–$7A84` and the 16 words at `$7A85–$7AA4` | Call the slot selected by the current phase, clear busy on return, optionally update the peak time, and choose between interrupt return and a pending pass. |

The C uses [controller.h](controller.h) for hardware transactions and native
call boundaries. The host adapter observes word transactions in big-endian
order and records interrupt mask changes. The native assembly implements the
actual JSR, RTS, RTI, and WAI frames, condition codes, and interrupt admission
timing. The C returns native boundary addresses for the captured-sample
hold at `$7208`, `WAI`, interrupt exits, and the remaining REF continuations.
The ADC backend supplies ready state and conversion results, including the
sample read after the native delay at `$7524–$7527`.

The boot checks distinguish the ROM checksum, the retained-RAM checksum,
and the adaptive-cell sum. A failed ROM/config check takes the fallback path
before the retained-RAM comparison. Its `$7208` hold reuses the sampled value.
The adaptive-cell test checks both the final sum and whether any intermediate
sum was nonzero. A valid balanced bank survives, while an all-zero bank is
initialized to `$80`.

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
changes, profiling ties, and pending-pass reentry. Additional cases cover
ROM and retained-RAM failures, a valid balanced adaptive bank, the foreground
refresh cursor wrap, normal and manufacturing startup through `WAI`, TOC3
stack guard boundaries, and REF returns after waking from `WAI`. The joined
startup comparison executes the native controller and ADC leaves at their
recorded register and stack inputs. The selector and TOC3 admission tests use
stand-ins for their respective resident leaves. The native factory replays
exercise real slot and REF exception frames.

The next source joins are the dispatcher fast groups at `$7989–$7A43` and
the qualified crank and running REF continuations at `$755F` and `$7650`.
