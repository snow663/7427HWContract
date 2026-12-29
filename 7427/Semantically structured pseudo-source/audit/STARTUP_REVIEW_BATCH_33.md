# Batch 33 — Scheduled oxygen feedback, commanded AFR and BLM

Baseline `4202ea9`. Factory span $863D–$8EB3, with 885 rooted instruction starts in 17 modules. The previously reviewed $852C tail calls oxygen feedback at $8530 and AFR/BLM at $853F on different phases. Oxygen returns to $8533 for VSS. AFR/BLM returns to $8542, then $8547 returns to the fuel caller.

| Factory scope | Reviewed behavior |
|---|---|
| $863D–$86F1 | Sample raw O2 for activity, prepare airflow-dependent thresholds and direction, and track changes and age. In-band direction uses the previous AFR-task sample at $01D4. |
| $86F2–$891D | Qualify I/P using local service, fuel cut, PE, decel and reset state. The neutral branch retains the filter fraction. Admitted control preserves the stack-resident P window, signed feedback direction and equality stops, and writes the signed encoding to $026F. Running fuel reads that byte at $8381. |
| $891E–$8A91 | Form base AFR, apply idle qualification and departure lag, then apply phase and REF-counted biases. A stopped-engine path jumps straight to the common AFR publication at $8C6D. |
| $8A92–$8C72 | Compute PE using true native counter and phase comparisons. The vehicle qualification can use the previous $0818 speed delta. Refresh TPS history and apply the optional AFR limit. A qualified service value bypasses the distinct $1800 extension. Copy final $024A to $024B before falling through to BLM. |
| $8C73–$8DEE | Update the speed delta only on full phase equality $9F. Choose or hold a BLM cell, validate retained contents and run the $F280 reset when admitted. Classify cell transitions using the N bit of the wrapped byte difference. |
| $8DEF–$8EB3 | Update decel TPS/MAP lag words on entry-zero countdown. Update the selected BLM cell on admitted direction, deadband and cadence. Publish the selected gain at $0248, then snapshot engine speed and raw O2 even when learning is skipped. Running fuel consumes $0248 from $804C. |

## Significant findings

- **SF-125.** The local O2 reset writes the high filter byte, preserving its low byte. The directed scheduled pass changes $01D2 from $887D to $667D and clears $026F. The same service selector at $0392.0 has opposite local polarity at the slower $E477 admission gate. The latter is an existing analysis/C/ROM reference and is outside this batch's semantic span.
- **SF-126.** On phase $9F, PE can read the old $0818 value earlier in the same AFR/BLM call. The directed pass reads zero at $8BF3 before BLM writes $0220 at $8C85. Phase $1F executes the same PE read and leaves $0818 unchanged.
- **SF-127.** A stopped fuel pass skips the PE and AFR finish blocks but still copies $024A to $024B and runs BLM. On the running path the service AFR wins over $1800. If the extension is reached, its real return is $8C6D and BLM begins only after execution returns.
- **SF-128.** Learning permission governs cell writes. The AFR/BLM tail still stores current engine speed to $0065 and raw O2 to $01D4 with learning disabled. Subsequent PE and oxygen-direction calls use those samples.

## Verification

The focused legacy C/ROM suites use the hash-checked stock image, including the AFR/PE and O2/BLM state machines, observed calibration reads, and retained histories. The full-entry suite starts at $7D4B. The directed scheduled replay checks both native returns, the filter fraction, exact-phase speed publication, service priority, stopped-fuel flow and the extension frame. The feedback and mixture suites passed 664,823 and 83,052 focused comparisons respectively. Another 3,096 full-entry comparisons passed. The focused executions reached 883 of the 885 newly admitted starts. The two remaining starts are defensive saturation assignments at $8996 and $8BB8. The increasing AFR lag cannot round beyond its byte target, and the rounded product of the byte ratio and portion cannot exceed the portion. Both guards remain in the reconstruction. All 230 factory tests passed, including the five directed native cases.

The $1800 body and its side effects require supplied external code. The stock caller, priority and native frame are represented. Review of the separate $E477 admission and $8EB4 governor-target bodies remains open in the semantic migration.

**Checkpoint.** Continue with the $8EB4 governor-target branch of the same scheduled tail and its $90D3 output consumer.
