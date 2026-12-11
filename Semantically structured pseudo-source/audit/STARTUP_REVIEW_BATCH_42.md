# Batch 42 — Scheduled transmission spark and coolant handoff

Baseline `aaceb3c`. This batch admits 300 rooted instruction starts across five modules. The ordinary scheduler path reaches `$7A35` after the earlier phase gates. With phase bit 1 set there, it calls the main IAC routine at `$93D0`, then `$C4E5`. The native wrapper returns to `$7A3F`, which joins slot selection at `$7A44`.

| Factory scope | Reviewed behavior |
|---|---|
| `$C4E5–$C4F4` | Calls TPS at `$B0E4`, mode at `$D9B7`, range retard at `$DA6F`, shift retard at `$DAE2`, and coolant/override at `$C40A`. Each stage sees the state left by the previous call. |
| `$D9B7–$DA6E` | Compares live `$00A2` with saved `$00A3` for range entry. Applies the option, gear and speed gates, saturates range age at `$FF`, and loads decay when leaving the elevated range state. Entry and retention use separate hysteresis thresholds. |
| `$DA6F–$DAE1` | Checks inhibit before active-shift retention. Resolves range surface, fixed value, decay, floor and clear in factory priority order. |
| `$DAE2–$DBE2` | Gives range state priority over shift cleanup. Selects the gear-indexed peak surface and shapes it by ratio for gears 1/2 or by age for gears 0/3. Preserves the direction-dependent division endpoint. |
| `$C40A–$C482` | Applies the nonzero override directly. With zero override, independently qualifies the shift and range coolant windows and applies their two rounded products in order. |

## Significant findings

- **SF-168.** The wrapper publishes through five native calls. The directed scheduler replay verifies every return address, two earlier clears of `$015A`, then the final `$0119` override at `$C47F`. The shared `$015A` byte feeds the separately reviewed engine spark sum.
- **SF-169.** At `$DA6F`, `$0099.4` clears retard before an active shift can retain it. At `$DAE2`, any `$00A4 & $17` takes the early return ahead of inhibit and shift cleanup. A zero retard request can coexist with the shift bit still set.
- **SF-170.** Decay writes the scaled retard before decrementing `$015E`. With the floor inactive, entry at one writes zero to the timer and clears the decay flag. Entry at zero wraps to `$FF` and leaves the flag set. The floor path can end decay independently of the decremented count.
- **SF-171.** Gears 1/2 use four indirect ratio-knot pairs, with the selected gear picking the column. The timed path uses the retained shift age. An integer quotient above one byte selects zero on the rising side or the retained peak on the falling side.
- **SF-172.** When both coolant gates qualify, the second window reads the first window's publication. A directed fixture with nonzero gains verifies `$015A` changes from 208 to 52, then from 52 to 13. These gains are fixture inputs.

## Verification

- The combined transmission spark C/ROM replay passed **1,969 comparisons** across the wrapper, repeated passes and isolated mode/range/shift calls. It covers **236 starts and 110 conditional outcomes**. It compares retained RAM and ordered provider writes across successful runs and injected provider-write failure prefixes.
- The standalone coolant C/ROM replay passed **2,304 comparisons**, **64 starts** and **14 conditional outcomes**, using stock and seeded calibration cases.
- Four native tests verify the five call frames and scheduler return, inhibit and range priority, ordered coolant chaining, and decay expiry/wrap. The TPS producer `$B0E4`, shared `$F4DE` lookup and engine spark consumer retain their existing review ownership.

The directed fixtures and C/ROM replay leave wider interrupt interleavings, physical spark validation and independent full equivalence open.

**Checkpoint.** Trace scheduled TCC qualification and the related slot-5/slot-A paths from the existing ROM replay.
