# Batch 43 — Scheduled TCC qualification, catalyst and purge

Baseline `63b7666`. This batch admits 473 rooted instruction starts across eight modules. The shared slot 5 and slot A ROM replay exercises every newly admitted start. The native dispatcher replay starts at `$7A44` and verifies that both slots use the saved `$7A51` continuation.

| Factory scope | Reviewed behavior |
|---|---|
| `$7B03–$7B13` | Run catalyst and manifold first, then sample `$400F.6` for electronic TCC admission. |
| `$7B39–$7B3C` | Call purge with the full phase byte still available. |
| `$C6BB–$C8B0` | Clear and build the two inhibit-reason bytes. Publish both command limits before service and normal request selection. Preserve the MAP bypass, speed threshold, and separate apply/release writes. |
| `$D8FE–$D92D` | Resolve the gear-indexed descriptor, preserving the cursor on stop and the loaded pointer on selection. A selected null sets carry and ends the search. |
| `$D92E–$D968` | Keep the incoming word when gain descriptor selection fails. Otherwise calculate gain at the callable `$D94B` entry and apply the rounded word product and saturating doubling. |
| `$D3B0–$D471` | Gate catalyst calculation by exact phase, option, and engine-running status. Preserve modeled temperature, age handling, and rich-request hysteresis. |
| `$D472–$D4A2` | Use the prior manifold request to select the calibration row and the raw-temperature admission check. |
| `$D2B2–$D3AF` | Preserve the phase hold, hot-start priority, retained multiplier and delay, and the final duty and request writes. |

## Significant findings

- **SF-173.** Slot 5 reaches the same wrapper at phases `$05` and `$15`. The catalyst calculation requires the full byte `$05`. Manifold runs at both, and the electronic TCC option is sampled after manifold returns. Both wrappers restore the saved dispatcher continuation.
- **SF-174.** TCC service selection follows reason collection and both limit writes. Selector 1 through 100 writes `$0126 = 652 × selector` and sets `$008A & $14`. Selectors 101 through 200 request apply, and 201 through 255 request release. Zero enters normal fault handling. The native witness holds the brake reason and normal fault active while exercising the boundaries.
- **SF-175.** The MAP bypass takes either live bit in `$0018 & $30` together with both reaction bits in `$5B2D & $30`. If the bypass fails, `$0089.6` selects which MAP threshold is sampled.
- **SF-176.** The kickdown descriptor can fail and fall back to the normal descriptor. The subsequent gain still uses the kickdown gain family if the live kickdown bit remains set. A selected null terminates that descriptor search, and the second descriptor failure clears both hard apply/release request bits.
- **SF-177.** Slot A phase bit 4 holds all purge state in the native witness. With that bit clear, a hot start requests full duty ahead of the normal DFCO gate while retaining multiplier and update delay.

## Verification

- The shared C/ROM replay passed **2,987 comparisons**, including **434 injected provider-failure prefixes**. It exercised all 538 reachable starts and both exits of all 108 conditional branches from slot 5, and all 123 reachable starts and both exits of all 24 conditional branches from slot A. Those reachability totals include shared and previously admitted callees. The 473 newly admitted starts are a subset of the exercised union.
- The legacy slot contract checks passed. Four directed native tests cover real scheduler frames, phase/option lifetime, TCC service writes and MAP bypass, and purge precedence.
- The previously admitted `$E674`, `$F459`, `$F4C1`, `$F4DE`, and `$F550` keep their existing ownership. The replay verifies software state and ordered provider transactions for its fixtures. Electrical clutch/purge response, broader interrupt histories, and independent full equivalence remain open.

**Checkpoint.** Trace the slot 3 and slot B shift/gear paths covered by their shared ROM replay.
