# Batch 32 — Running fuel from acceleration to delivery

Baseline `9421775`. This batch covers 666 new rooted instruction starts in 13 modules. It follows the authorized running branch at $7EB2 through the native delivery finalizer at $84F2. The existing $84F5 publisher, $852C schedule and $8548 async emitter keep their prior owners.

| Factory scope | Reviewed behavior |
|---|---|
| $7EB2–$7F85 | MAP AE rounds the delta before the entry threshold and truncates successive gain steps. TPS AE tests the fractional history before entry hysteresis, then runs a separate phase-bit history update after publishing the enrichment. |
| $7F86–$8031 | The VE path compresses high load before selecting a table and handles the idle reentry O2-reset request after interpolation. Base fuel assembles separate integer/fractional quotients using actual stack bytes and reloads $0234 for the AFR calculation after publishing $0232. |
| $8032–$8174 | Subtract the EGR term. Apply BLM through the native shared helper when admitted. $80EE pre-doubles the pulse, whereas $80FC enters directly at the multiplier. The RPM/VSS cut gate compares the old countdown and the reservoir update wraps after saturated byte additions. |
| $8175–$82EC | Preserve load/temperature/speed qualifications, delayed countdown, recovery and the direct reduction entry at $821D. Recovery adds the retained reservoir term with the factory carry replacement. Ordinary enleanment rounds TPS and MAP history before live subtraction and uses one multiplier for reservoir and pulse. |
| $82ED–$83B0 | Publish the raw RPM-dependent factor before clamping it for correction. Apply BARO and battery gains in order, then the signed INT/P term and the saturated MAP AE byte. Store the corrected pulse at $024E and as the running packet at $0254. |
| $83B1–$8475 | Use the actual ignition-off, CPI and TBI gates. The qualified CPI route reloads the pulse after CLI. The TBI async route clears $3FCE, executes the $F3ED delay, then reads the period for a wrapping 24-bit accumulator. Preserve the low fraction on the synchronous route's word clear. |
| $8476–$84F4 | Packet selection compares the wrapped total and debits RAM before SEI and the actual async emitter. The finalizer chooses the async bypass or the synchronous shaping path into $84F5. |

## Significant findings

- **SF-120.** TPS history fraction $7F versus $80 can decide whether a one-count TPS rise is admitted. With fraction $80, the subtraction of one count consumes that rise before the hysteresis test.
- **SF-121.** Base fuel uses separate period-normalized air and pulse paths. The AFR numerator reloads $0234 rather than using the newly published $0232. Saved integer high bytes and the PULA flag lifetime control saturation.
- **SF-122.** The BLM and decel scale entries differ. For input pulse $4000 and multiplier 128, the directed $80EE route stores $8000 then returns $4000. Direct $80FC returns $2000 with a single store.
- **SF-123.** Async routing can clear the synchronous hardware word while synchronous telemetry remains old. In the directed native trace, $8426 clears $3FCE, $842C samples the period after the delay, and the finalizer publishes raw pulse at $024C while retaining $0250.
- **SF-124.** Packet minimum equality emits no packet. Above maximum, a borrow from the accumulator debits the separate reservoir before interrupts are masked for emission.

## Verification

Reuse the existing fuel-cycle, mixture, air, delivery and feedback comparisons against recorded BMHM bytes. Directed native replay checks AE-to-base store order, the two shared scale entries, the async accumulator and stale synchronous word, and packet boundaries. The guarded $844F carry correction remains represented: after IDIV by 80, the remainder is at most 79 and its rounded fractional quotient cannot overflow a word. The replay uses fixture device state and checks CPU command publication at the ASIC interface. Physical injector response and cycle-accurate interrupt timing belong to board validation. Independent full source equivalence remains open.

**Checkpoint.** Continue with the scheduled oxygen-feedback, AFR and BLM producers and their joins into the now-reviewed running-fuel path.
