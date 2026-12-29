# Batch 30 — Input qualification, VSS consumption and shared arithmetic

Baseline `b3a12f1`. One combined review covers seven semantic modules, 149 new instruction starts, nine legacy routines and eight resident entries. The MAP hold producer is inline fuel code. It has no separate resident-entry row. Existing shared interpolation and lag tails retain their prior owners.

| Factory scope | Reviewed behavior |
|---|---|
| $7D21–$7D4A brake filter | Clears the count when the inverse input agrees with the debounced state. Otherwise it compares the old count with the limit. The call that increments to the limit keeps the prior state. At expiry, clear the state before rereading the input and setting it when appropriate. |
| $9167–$91A2 switch housekeeping | Writes the $AA watchdog prefix first, optionally updates both A/C mirrors and always clears the P/N mirror before the option-selected decode. Samples $400F again for the second decode. |
| $7DB6–$7DF0 MAP gain hold | Rebuilds context from the A/C and optional range bits. A context/RPM/idle/coolant rejection reloads the hold. A qualifying nonzero hold decrements while keeping transient gain selected. A qualifying call that enters with zero clears the selection. Falls through to $7DF1. |
| $F3E4–$F3EC board bit | XORs $3066.7 and preserves all other bits. Physical pin behavior remains open. |
| $D4A3–$D4EA VSS calculation and lag | The first observation after timeout seeds timestamp history. Later observations compute a fractional quotient using the wrapped numerator and wrapped timestamp interval. A zero interval or overflow returns $FFFF. The filter uses the separate $F436 lag and writes $0284. |
| $F4A4–$F4BB lookup prefixes | Both entries stack X and B for the shared $F4C5 tail. One applies offset/floor and cap before the scale read, and the direct entry starts at the scale byte. The shared tail restores both registers. |
| $F5A2–$F5CE unsigned multiply | Four byte products assemble an unrounded 32-bit result. D returns the high word and X returns the low word from overwritten saved-X bytes. The $B001 and $B250 paths use D for their following shifts. |

## Significant findings

- **SF-112.** Brake debounce qualifies from the entry count, not the newly incremented count. Expiry rereads $004D only after clearing the state bit. MAP gain hold also tests the old count. A call that decrements one to zero still selects the transient gain.
- **SF-113.** VSS consumes distinct captured timestamps. After expiry the first observation refreshes the baseline and age without calculating speed. The next qualified division uses the wrapped timestamp difference and can saturate to $FFFF.
- **SF-114.** The low half of the $F5A2 product is live in X. Native stack writes replace the outer saved-X word before the final PULX. The legacy scalar interface intentionally exposes the high word used by the reviewed callers.
- **SF-115.** The two scaled lookup entries join with the same saved-B/saved-X frame. The offset entry can reread its cap when exceeded. The direct entry preserves A as its incoming coordinate.

## Verification

The existing Board I/O suite from Batch 29 supplies exhaustive brake and housekeeping evidence on the unchanged factory and legacy source. The seven relevant MAP and VSS groups from the scheduled-input suite passed 591,872 C-to-ROM comparisons and exercised all 59 instruction starts in those modules. A native regression checks the brake publication reread, switch and board writes, MAP hold expiry, VSS observation/timeout, 2,048 scaled lookup cases and 2,148 multiply cases, including both result words and stack restoration. This reuses recorded ROM identity and evidence while keeping the review at the instruction and call-frame level. No new fixed-address role was required.

**Checkpoint.** Continue through the fuel input prefix at $7DF1 and its joins. Physical signal timing, electrically measured outputs and independent full equivalence remain open.
