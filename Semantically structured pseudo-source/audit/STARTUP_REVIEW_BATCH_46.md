# Batch 46 — Scheduled pressure/TCC and current reference

Baseline `3ced193`. This batch admits 772 rooted starts across 16 modules. The stock normal scheduler leg calls `$B56B` at `$7A0C` and returns through `$7A0F` to slot selection. The wrapper admits its six resident stages when both `$400F` option bits 6 and 7 are clear.

| Factory scope | Reviewed behavior |
|---|---|
| `$B56B–$B586` | Test option bits, then call pressure, current reference, learning count, event timers, throttle events and TCC command in that order. |
| `$B587–$B88C` | Preserve service and computed pressure paths, speed/pattern surface choice, staged temperature, shape and correction arithmetic, slip-hold/floor, range engagement, and headroom/cap/publication order. |
| `$B88D–$B960`, `$BA38–$BA5E` | Review pressure environmental modifiers, adaptive correction selection/hold, and the latched count of eligible learning events. |
| `$BC77–$BCC5`, `$D969–$D97F` | Preserve the ratio timer's flags across the restore of entry pressure and the literal BARO sign gate and scaling. |
| `$BE5C–$BEBB` | Select the current-reference surface using pressure history and hysteresis. Write the reference, reread live pressure and then write history. |
| `$BEBC–$C00A`, `$C271–$C2D5` | Review TCC throttle/event delay, slip and speed hysteresis, event timers and base command rounding/override. |

## Significant findings

- **SF-188.** Either option bit at `$400F & $C0` bypasses all six pressure/TCC stages. With the group enabled, absolute pressure service `$0111` writes `$00E2` directly, then the wrapper still runs current-reference and TCC stages.
- **SF-189.** `$BE5C` writes `$014D` before sampling pressure again for `$0147`. This applies even when fault `$0099.3` forces reference zero. A native fixture changes `$00E2` between the writes and verifies the later value reaches history.
- **SF-190.** In the shift-reduction helper, the branch after `PULA` uses the zero flag from the timer store. A zero timer bypasses reduction even with a nonzero pressure byte restored to A.
- **SF-191.** At `$B845`, switch correction repairs signed overflow using the subtraction's carry, then tests the repaired sign. A synthetic scalar of `$80` demonstrates a legacy C mismatch. The factory path floors the repaired negative result to zero, and the frozen C sign-saturates to positive 127. The recorded full-entry fixture has the same final pressure after its cap, with different `$00DF/$00E0` headroom state. The new instruction-indexed pseudo-source preserves the ROM behavior. The frozen legacy main-pressure routine remains pending migration.
- **SF-192.** The two TCC age comparisons suppress their wrapped stores, then the delay path decrements before an event reload. At `$BFAB`, a wrap-to-zero branch has no stable input: the predecessor admits increment only when the byte is strictly below another unsigned byte. The component suite observes the reachable 183 of 184 static outcomes.

## Optional extensions

The factory module-absent path is the stock reconstruction baseline. The reconstructed runtime may bypass external module execution altogether. The ROM audit preserves the call and continuation evidence for extension compatibility. These traces establish the resident interface, with the historical manufacturing use of the hook remaining an interpretation.

## Verification and remaining scope

- **7,345 component C/ROM comparisons passed**, exercising 410 starts and 183/184 static conditional outcomes. Seven previously admitted `$E664` starts keep their ownership.
- **4,618 joined and direct C/ROM comparisons passed** over seeded retained states, engagement edges and attempted write-failure prefixes. A separate regression witness checks the known legacy switch mismatch. The joined comparison and mismatch fixture reach 363 of 369 wrapper/main starts. Native continuation fixtures exercise the six remaining overflow-tail starts.
- Three native tests verify the wrapper's option gate and all six call frames, current-reference publication and pressure reread, and the arithmetic tails. `$BCC6` pressure shape and `$C00B` TCC apply/release ran in joined and directed component cases. Their broader path reviews remain pending.
- Electrical and hydraulic response, wider interrupt histories, and independent full equivalence remain open.

**Checkpoint.** Review `$BCC6` pressure shaping and `$C00B` TCC apply/release, with particular attention to the retained transition paths.
