# Batch 47 — Retained pressure shaping and TCC apply/release

Baseline `71b5875`. The review admits 418 rooted starts across nine modules. It follows the pressure shape returned by `$BCC6` to the pressure sum and the command produced by `$C00B` to retained `$0126`. The existing `$C271`, `$D8FE`, and lookup reviews still own the shared callees.

| Factory scope | Reviewed behavior |
|---|---|
| `$BCC6–$BD07` | Resolve range/fault and shift event priority, reset the shape on a new upshift, and qualify retained shaping by gear and observation age. |
| `$BD09–$BD77` | Apply the gear 1/2 ratio gates, seed once, and select the rate using ratio and the retained dwell. |
| `$BD7A–$BE17` | Use gear 3 timing, seed and rate selection. Apply the signed, saturating word update in the timed and shared rate paths. |
| `$BE19–$BE36` | Clear the active latch on the steady route, choose the gear curve, and publish and return the full shape word. |
| `$C00B–$C067` | Resolve absolute service, apply priority and hold. Preserve the hold counter through the command-clear path. |
| `$C069–$C100` | Form the approach command with the literal two-byte arithmetic. Admit convergence by slip countdown or upper limit, then initialize converged state. |
| `$C103–$C17D` | Preserve the direct upper-limit shortcut and converged apply's timers, temporary arithmetic and fractional-byte reload. |
| `$C180–$C23C` | Seed release, select rate, apply the literal subtraction, and choose or expire the slip-age phase. |
| `$C23F–$C270` | Apply the compare-and-select order for lower limit, upper limit and candidate. Publish the command and reconstructed adjustment, or clear the command and its transition state. |

## Significant findings

- **SF-193.** A new upshift clears `$013C/$013D` and the seed latch, and publishes zero shape. In a directed gear-1 history, the next two calls publish `$1008` and `$1010` with only one seed write. The down-event path then selects the steady word and clears the active shape latch.
- **SF-194.** Apply wins when both request bits are set. While an admitted hold remains below its limit, `$011F` advances and the command is cleared. At equality the hold ends and apply can start. In the directed fixture it converges and publishes the upper command limit.
- **SF-195.** Converged apply loads the updated `$F6` as the low byte before its half-word arithmetic. It restores `$F2` before the candidate publication. The native witness records `$615B` before halving, `$615A` before the fractional reload, and `$6161` in both the candidate and command.
- **SF-196.** Release switches to its later age window when slip rises above the calibrated limit, capturing `$012D` into `$E5`. At age equality it continues decrementing the command. The next age above the limit clears the command and the release-phase latch.
- **SF-197.** The hold overflow fallback at `$C039` is statically rooted but excluded by the unsigned compare at `$C02B` and its carry branch. Reaching `$C034` requires `D < word[$0121]`, so `D <= $FFFE` and adding one cannot carry. The anchor is retained with this exclusion.

## Verification

The pressure-shape C/ROM replay passed **379 comparisons** with all **166 starts and 44 conditional outcomes**. The TCC command replay passed **1,262 comparisons**, reaching **251 of 252 starts and 99 of 100 static conditional outcomes**. An additional **32 injected provider-write failure prefixes** passed. The comparisons check retained RAM and ordered provider writes across repeated calls. Three native tests verify the seed lifetime and returned D, apply/hold/release history, and the exact candidate register sequence.

The review covers software calculations and state. Physical clutch and hydraulic response, broader interrupt histories, and independent full equivalence remain open. Batch 46's separate frozen legacy main-pressure discrepancy remains recorded.

**Checkpoint.** Review nonelectronic TCC at `$ADAA` through slot 1 at `$7AAD`, including its retained lock/release and output handoff.
