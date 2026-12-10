# Batch 34 — Governor target and actuator handoff

Baseline `eae9018`. This batch adds 263 instruction starts in nine modules. The new governor span is $8EB4–$90D2. It also covers the $7D4B–$7DB5 ignition entry from the same controller replay. The $852C scheduled tail, $7E36 option gate and $90D3 actuator retain their prior module ownership.

| Factory scope | Reviewed behavior |
|---|---|
| $7D4B–$7DB5 | Use the ignition counter captured on entry. Clear spark/fuel-running state on the qualified shutdown route. Either increment the saved counter and service COP, or write $08 to $3039 and enter the native TAP/STOP sequence. |
| $8EB4–$8EE3 | Require the option, spark-running and a clear inhibit mask. Failed admission publishes $FF to $0299 and leaves the other governor state. The active route publishes RPM error before the optional $1809 call. Returned carry selects the returned A as the target. |
| $8EE4–$8F5E | Use the entire filtered speed word for VSS error. The VSS entry changes only the high byte of the target accumulator. Separate mode bits preserve RPM/VSS entry, hysteresis and priority. |
| $8F5F–$900F | Derive the step from the old target and preserve intermediate writes. Apply the step to the retained accumulator and use lead for the transient candidate. Read the calibration floor at each native use. |
| $9010–$9096 | Use signed BLT to choose anticipation reduction or recovery. Reduction clears the fraction after reading it. Recovery can retain the whole word or cap it on carry. |
| $9097–$90D2 | Apply the speed correction and publish $0299 before mode release. Only the high byte of the actuator integral controls the zero test. |
| $852C and $7E36–$9166 | Phase low three bits $3 selects the target after battery capture and a fresh phase read. The target returns to $8547. A later option-admitted input pass calls $90D3 from $7E3D. The actuator reads $0299 and publishes the $1Fxx command at $306C before returning to $7E40. |

## Significant findings

- **SF-129.** The governor target and the actuator communicate through RAM. A supplied $1809 fixture returns A=$60 with carry set and the scheduled target stores $60 while skipping local VSS/target arithmetic. That call issues no governor board write. The next actuator call with TPS=$C0 sees an error of $60 and writes $1F48 at $9163.
- **SF-130.** Filtered speed fraction affects VSS entry even with the high byte exactly at its reference. With speed $3280 and reference $32, the native code stores error $02. Its entry seed changes accumulator $9077 to $5077, preserving the fraction.
- **SF-131.** Anticipation reduction clears the fraction. With retained $5077, derivative $01 selects the reducing arm and writes a zero fraction. Derivative $80 selects recovery through N xor V and the directed zero-gain case retains $77.
- **SF-132.** Release uses the high byte of $0288. In the recovery-mode witness, $00F0 allows release and $0100 retains the mode, with the same published target.
- **SF-133.** Ignition cleanup clears governor admission state before STOP. TAP requests CCR $50 and cannot set a previously cleared X mask. The native replay reaches STOP with CCR $50 from X=1 and $10 from X=0.

## Verification

The dedicated governor suite passed 12,065 C/ROM comparisons. The full controller suite passed 16,493 comparisons, including phase selection, governor state, hooks, retained histories and command publication. The controller suite reached all 222 new governor starts and 38 ignition starts. Native replay executes TAP, bringing coverage to 261 of 263 new starts. The STOP instruction and following self-loop are represented from factory bytes. Execution of STOP and hardware clock recovery remain open. The five directed native cases cover the handoff, VSS fraction, signed anticipation, integral-high release and ignition cleanup.

The supplied $1809 fixture demonstrates the caller ABI and returned-A path. The optional implementation and physical governor actuation remain open.

**Checkpoint.** Continue with the scheduled startup AFR enrichment and closed-loop admission producers at $E30B–$E561.
