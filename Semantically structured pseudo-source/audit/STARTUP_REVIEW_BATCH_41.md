# Batch 41 — Factory-cycle admission and action dispatch

Baseline `60119d3`. This batch adds 155 instruction starts across eight modules, covering $FA5B–$FBD6. It joins the stock TOC3 manufacturing diversion to staged ADC qualification, accepted-ID action selection, board output rows, and the terminal wait. The ADC helpers, SWI trap, board heartbeat, and SCI reply starter retain their existing module ownership.

| Factory scope | Reviewed behavior |
|---|---|
| $FA5B–$FA82 | Replace SP with $03FF, select the ADC, and enforce the channel 1 window before attempting channel 3. Reject through SWI; retain the normal return from the bounded ADC helper on timeout. |
| $FA83–$FAA7 | Enable interrupt admission, service the watchdog, capture the accepted ID, and route the heartbeat and armed action. Preserve the captured target and the native return address on the supplied-action branch. |
| $FAA9–$FAC7 | Preserve the fixed-count resident copy, source reads, end-of-copy ID complement, and branch to the terminal wait. |
| $FACA–$FB47 | Gate cycling by the captured ID and port bit. Preserve the early output stores, phase clamp, and the output-row selection or default path. |
| $FB4A–$FBD1 | Merge the selected row with board state, retain the masked word update and short gaps, and issue the SCI acknowledgement only for the cycling row. |
| $FBD4–$FBD6 | Preserve the nonreturning self-branch and the separate literal RTS used by the short gaps. |

## Significant findings

- **SF-163.** The first ADC sample must be at least $28 and below $64 to request channel 3. The second must be above $1A. Directed native failures enter the stock SWI handler with a stacked resume PC of $FA83 and no watchdog publication.
- **SF-164.** The terminal wait is a literal self-branch. A subsequent TOC3 entry in manufacturing mode creates a hardware frame, then $FA5B replaces SP with $03FF and starts a fresh cycle. The native replay verifies both stack states and the two watchdog service pairs.
- **SF-165.** The cycling path writes its initial output words before the phase test. Phase $11 reaches those stores and skips the row publication and SCI acknowledgement. Phase $10 selects a row and acknowledges. Phase $50 first clamps to zero, then takes the row boundary.
- **SF-166.** The action decision uses the ID sampled before the heartbeat. The replay mutates the live ID on the heartbeat access and verifies the captured decision. A supplied action's effects remain a separate boundary.
- **SF-167.** Disabled/default conditions skip the cycling acknowledgement, but still publish the default row and its fixed board words. The stock wait follows that publication.

## Verification

The factory runtime differential passed 2,807 comparisons. It covers the ADC boundaries and timeout prefixes, accepted-ID histories, all phase bytes, output rows, resident copy effects and the supplied-action call boundary. It covers 152 scoped starts under its comparison contract. Three native tests cover entry SP replacement, real SWI, the terminal self-branch and restart, and the row/acknowledgement phase join. The existing joined-state replay executes the indexed call with a supplied fixture and verifies the return and reentry. Together the traces reach all 155 new starts.

Physical ADC and board output timing, arbitrary supplied-action effects, and exhaustive timer interleavings remain open.

**Checkpoint.** Trace the scheduled transmission spark wrapper and its resident spark contributors.
