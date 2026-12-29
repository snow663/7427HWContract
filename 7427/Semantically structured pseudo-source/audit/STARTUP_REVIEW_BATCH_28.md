# Batch 28 — IAC step and ADC/current handoff

Baseline `5215fd8`. Scope covers the stock $91A3–$920D body and its join into the previously reviewed $7B6D tick-service sequence. The caller's anchors remain owned by the Batch 26 module.

| Factory scope | Reviewed behavior |
|---|---|
| $91A3–$91C0 | Raw battery above $A9 clears the IAC enable bit in B and sets the protection flag. At or below $A9, $0044.4 bypasses the low threshold. Without that bypass, battery must strictly exceed $4EB6. Low-limit rejection sets the protection flag and retains the previous enable bit. |
| $91C2–$91E6 | Equal count and target clear direction. With unequal counts, reset suppresses movement only when both low bits of the live phase are set. The original compare carry selects the direction. A reversal commits direction without changing count. With matching direction, advance the software count by one. |
| $91E8–$9200 | Test the retained ring with separate all-set and all-clear reads. Toggle exactly one ring bit for the selected direction and ring state, then store the latched mode at $000A before masking interrupts. |
| $9202–$920D | Mask IRQs, read current $004C, preserve its $E3 field and merge only $1C from B. The merge preserves current-control enable at $004C.5. CLI protects the subsequent RTS, which returns to $7B70. |
| $7B70–$7BA6 | The caller masks IRQs again, selects ADC $07, publishes the rounded four-read average at $014E, runs $F245 and $7C13, then issues the full word at $3068. The IAC step has updated a RAM shadow. The busy-return trace issues no $3062 latch write. |

## Significant findings

- **SF-105.** The upper and lower voltage gates have different effects on enable. Upper rejection clears $000A.4 even with the ignition-off bypass set. Lower rejection holds the old enable while setting $003E.2. Direction reversal and reset-phase suppression also leave the count and phase bits unchanged.
- **SF-106.** A nested tick can split IAC state from its output shadow. At $9202 in the directed fixture, the nested tick advances count to seven and mode to $1C. The restored outer B then changes the shared shadow from $BF to $B7. Move the arrival to $7B70 after the outer shadow store, and it ends at $BF. The count and mode end alike in both runs.
- **SF-107.** The handoff from $920D restores the caller at $7B70. The preceding CLI defers admission through RTS, so a pending maskable IRQ can enter before the caller's SEI. The directed busy path places the $004C write before ADC selection and the later $3068 word write, with no physical IAC latch write in that trace.

## Legacy comparison and verification

The preserved C body matches the stable-state battery, direction, reset phase, ring and shadow rules. Its named fields and scalar comparisons abstract the live CCR and repeated reads of $000A; platform mask callbacks abstract native CLI/RTS timing. The scoped notation preserves the read boundaries, register-held mode and exact return word. The existing address roles cover this trace.

The legacy C/ROM suite passed 376,456 comparisons and exercised all 48 step instruction starts, including complete position/target, battery/threshold, and old mode/shadow byte-pair sweeps, reset phases, callback effects, and joined state histories. Directed native replay verifies both battery limits, the reset phase and reversal behavior, the $7B70 return frame, ordered IAC/ADC/current writes and two complete nested IRQ histories. IRQ arrival points and device samples are supplied inputs. These witnesses leave physical IAC motion, actual latch cadence, and unrestricted interrupt timing open.

**Checkpoint.** Review the $7BA7 common-I/O path and its $F3EE/$F411 publication join next.
