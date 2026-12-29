# Batch 25 — Scheduler slot selection and interrupt return

Baseline `54c7b00`. The dispatcher at $7989 advances the phase for an admitted pass. $7A44 samples the live phase for an indexed JSR, and the selected slot's RTS consumes the return word $7A51. The outer interrupt frame survives until $7A84 or a separate recovery transfer.

| Factory scope | Reviewed behavior |
|---|---|
| $7989–$79D8 | Claim busy and process the optional service mirror. On an enabled set, clear $0072.7 before reading $0390 and setting it again. Advance phase and wrap when the increment produces $A0. At the wrap, toggle $0043.5 and conditionally advance the run word. A wrapped X of zero leaves the stored $FFFF in place and participates in the threshold comparison. Rebuild $003B.2 under SEI, then CLI. |
| $79D9–$7A41 | Special mode skips the normal fast groups. Its odd phases set $0043.7, call $AC51 and write $AA then $55 to $303A. Normal mode runs $7BA7 first, uses separate phase reads for parity and subgroup, and samples both service gates at the heartbeat decision. Both routes converge at $7A44. |
| $7A44–$7A50 | Read $0002, take the low nibble, double it and load a full big-endian target word from $7A85–$7AA4 into X. Indexed JSR at $7A4F pushes $7A51 for every slot. |
| $7A51–$7A84 | SEI, then clear busy. Optional profiling samples phase again, reads TCNT before TOC3, adds $0333 and adds it once more if pending. Update the unsigned peak only on a strict increase. A fresh pending test chooses between RTI and clearing pending, executing CLI and jumping to $7989 with the original IRQ frame. |

## Significant findings

- **SF-096.** The fast groups and slot selection sample $0002 independently. An earlier phase test does not freeze the table index. $7AA5 is a separate alternate RTS and the 16 words end at $7AA4.
- **SF-097.** Slot 7 returns in two steps. $ADA9 consumes the lamp's return word $7B2A. $7B2A consumes the selector's return word $7A51. The interrupt frame remains below the two JSR frames.
- **SF-098.** Pending catch-up reuses the IRQ frame. The JMP after CLI is the protected following instruction, so a pending maskable interrupt can enter at $7989 before the busy claim. The existing timer history demonstrates coalescing while busy. The profile adjustment adds one pending increment regardless of how many arrivals coalesced.

## Legacy comparison and verification

Reviewed six legacy outlines. Their stable-state phase wrap, fast-call order, table choice, profile arithmetic and catch-up decisions are retained. The service mirror assignment collapses the native clear/read/optional-set sequence. The special odd path lacks the local $0043.7 set in its outline. The host function-pointer call and status return abstract native JSR/RTS/RTI. The legacy profile function derives its index after the timer reads and pending adjustment, while the ROM fixes the index first. The factory tail contains the literal $0333 increment. The established fixed-address roles were sufficient for this trace.

The review matched all 100 instruction starts and mapped their exact byte anchors. Directed replay covers all 100 starts, all 256 raw phase bytes through the 16 real table words and slot wrappers, native slot 7 through both return words and RTI, and a fixture that varies phase at successive reads and tests the profiling tie. The broad replay uses the existing stand-ins for leaf calls. The native slot 7 case uses actual resident code, flat RAM and an absent optional module, entering $7989 after synthetic IRQ stacking. Pseudo-source was checked instruction by instruction against the byte decode. The replay executes factory bytes.

**Checkpoint.** Trace the $793D–$7988 timer entry and pre-dispatch admission next, including the stack guard, factory diversion, $7B6D service ordering and the busy reentry branch. Time-dependent hardware behavior, other native callee histories, and independent full review remain open.
