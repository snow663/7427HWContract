# Batch 26 — TOC3 entry, stack guard and busy service

Baseline `cb35c43`. Scope covers the ordinary timer handler at $793D–$7988 and its tick-service body at $7B6D–$7BA6.

| Factory scope | Reviewed behavior |
|---|---|
| $793D–$7955 | Advance the old TOC3 word by literal $0333 modulo 65536, issue the $20 acknowledgment at $3023, and set $0000.0. The factory gate then increments the raw phase byte and jumps to $FA5B before opening normal IRQ nesting. |
| $7958–$7977 | CLI, then TSX captures SP+1. PSHX/PULX touch the stack before the comparisons. Accept $03B0–$03F7 when idle and $03B0–$03EE when busy, inclusive. On rejection set $003A.3, clear $004F.2 with a fresh RMW, and load SP with $03F6. |
| $797A–$7988 | Call $7B6D using the accepted or recovered stack. Read busy again after the call. A clear busy bit admits $7989. A set busy bit overwrites $0003 from $0002, sets $003A.5, and returns through literal RTI. |
| $7B6D–$7B94 | Call $91A3 before SEI, select ADC control $07, and poll ready with no local timeout. Sum four ordered ADC reads in D, shift twice, round from carry and store at $014E. |
| $7B97–$7BA6 | Call $F245 while masked. CLI delays maskable admission through the following JSR, so a pending IRQ may enter at $7C13 with its return word already stacked. After $7C13 returns, reload $014C and issue the full $06xx word at $3068 before RTS. |

## Significant findings

- **SF-099.** The initial busy read selects an inclusive limit on the TSX value. Accepting $03EE busy versus $03F7 idle reserves nine additional bytes. Recovery writes the fault and clears busy before replacing SP and executing the same tick-service call as the accepted path.
- **SF-100.** Busy reentry completes the tick service before publishing pending. Repeated busy entries each rearm TOC3 and issue a current word, and each replaces the phase snapshot. A one-bit latch is the only catch-up request left by those entries.
- **SF-101.** The first ADC wait runs with I set and has no local timeout. F245 also runs under the mask. The CLI-protected JSR installs $7B9E before a pending maskable IRQ can enter $7C13.

## Legacy comparison and verification

Reviewed the five legacy bodies for periodic entry, resume, stack guard, tick service and ADC feedback. They preserve the stable-state scheduling choices and rounded ADC result. The host entry uses a configurable increment and boundary statuses for factory diversion and stack recovery. The stack guard receives a supplied X and leaves native TSX/PSHX/PULX, LDS and RTI to the target. The ADC host body collapses accumulator and CCR effects into a scalar sum and platform mask calls. The reviewed modules make those machine effects explicit. Existing address roles cover the observed accesses.

Directed ROM replay exercises all 55 instruction starts. Eight stack cases cover the inclusive lower and both upper limits and their adjacent rejected values. Factory diversion verifies wraparound, rearm and acknowledgment order, raw phase increment, and the first factory stack assignment. Recovery executes real $7B6D before entering the dispatcher. Eight complete busy IRQ passes cover four sum remainders, upper-byte carries, ready polling, interrupt masking, the nested return words, the command write, the overwritten snapshot and full RTI restoration. Device samples and arrival timing are fixture inputs.

**Checkpoint.** Trace the current-control callee at $7C13 and its output lifetime through $7BA3 next. The physical ADC and current interface, unspecified arrival histories, and independent full review remain open.
