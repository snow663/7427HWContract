# Batch 35 — Slow fuel, startup enrichment and closed-loop admission

Baseline `57b02dd`. This batch adds 290 instruction starts in 14 modules. It covers the complete slow-fuel task at $E286–$E561 and the callable Slot F suffix at $7B60–$7B6C. The $C514/$C4F5 caller prefix and the diagnostic bodies called by the suffix retain separate scope.

| Factory scope | Reviewed behavior |
|---|---|
| $7B60–$7B6C | Call $E62D and $E6E5 in order, then call slow fuel. After either slow-fuel return, request a refresh in $0051.2 and return to the caller. |
| $E286–$E2C7 | Qualify the pump feedback observation using the enable bit, retained stage, battery and feedback. Compare the incremented timer and preserve byte wrap. |
| $E2C8–$E30A | Use coolant directly or the MAT blend indexed by the earlier air quantity. Store the charge denominator and raw-battery injector offset before reading phase bit 4. |
| $E30B–$E38E | Publish three transient gains using the native table and byte multiply order. With fuel stopped, seed enrichment unless the retained bit suppresses it. Both stopped routes refresh the decay gains and jump to $E477. |
| $E38F–$E476 | Refresh the low nibble of $003F inside the literal interrupt mask window. Handle AFR hold, reload and truncated decay. Continue independently through the spark hold and decay. |
| $E477–$E561 | Apply fault gates, service selection, the old activity age, and the low byte of the right-shifted runtime word. Select closed loop or warmup I/P, then gate BLM learning separately through AFR, load and RPM. |

## Significant findings

- **SF-134.** Phase bit 4 gates the work after the denominator and offset stores. The directed Slot F suffix replay writes $9480 to $0236 and $1B to $0256 at both $08 and $18. Only $08 reaches transient gains, startup and closed-loop admission. Both passes request refresh after slow fuel returns.
- **SF-135.** A held startup AFR still permits spark hold to count down. Spark hold tests whether the upper phase nibble is zero, so both $08 and $0F qualify. The upstream analysis now records the full $00–$0F range.
- **SF-136.** Suppressing the stopped-engine reseed preserves the five enrichment state bytes but still rewrites $0267 and $01FF. The stopped path skips the running decay blocks.
- **SF-137.** O2 activity expires on a call entering with age at the limit. A pass that increments age from three to four with limit four retains activity and can still qualify for BLM learning. The next pass expires it.
- **SF-138.** Service selector $0392.0 has opposite effects at the two oxygen gates. With service admitted, set enables the slow closed-loop selection and resets the faster I/P path. Clear disables the slow selection and admits the faster I/P path.

## Verification

The complete slow-fuel ROM comparison passed 22,168 cases, including phase and caller joins. Focused selections from the air, mixture and feedback comparisons passed 82,671, 73,116 and 74,999 cases respectively. Together these recorded 290 of 290 new instruction starts. The five directed native cases assert the Slot F return and word/byte store order, spark-hold phases, suppressed reseeding, activity aging and both service routes.

The pump observation describes CPU state and conditional fault publication. Electrical behavior and the caller-wide order of the remaining diagnostic tasks require separate review.

**Checkpoint.** Trace the Slot F diagnostic prefix at $C4F5 and the fault-reaction calls at $E62D and $E6E5.
