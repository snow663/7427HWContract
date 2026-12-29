# Batch 27 — Current control and board-command publication

Baseline `f5157c1`. This batch reviews the stock $7C13–$7D20 body and joins it to its existing $7B9B–$7BA6 caller. The caller's instructions remain owned by the Batch 26 tick-service module.

| Factory scope | Reviewed behavior |
|---|---|
| $7C13–$7C53 | With $004C.5 clear, zero the accumulator, command and error in that order, then enter the common observation tail. Otherwise save the prior error weighted by $0154. Limit demand to $39, subtract the measured ADC mean at $014E and saturate the negative result at −128. Store zero for either one-count error. |
| $7C56–$7C76 | Weight the new error by $0153. TSX at $7C62 points to the two saved product bytes, with the caller return word immediately above them. Subtract that saved product, saturate the signed difference and round its arithmetic division by four. PULX consumes the temporary word. |
| $7C77–$7CA5 | Add the correction to the live accumulator at $0150. Preserve the wrapped sum comparison on the nonnegative path and the carry-based floor on the negative path. Store the accumulator before converting the register-held result with FDIV and rounding it to the command byte at $014C. |
| $7CA8–$7D20 | With both observation flags clear, exact full scale qualifies counting. The byte counter increments modulo 256 and expires when the incremented byte exceeds $6E54. At trip expiry, battery below the interpolated threshold sets inhibit and equality can set the fault. Recovery requires battery strictly above its own threshold. The tail performs fresh reads and can run even with the current calculation disabled. |
| $7B9E–$7BA6 | After $7D20 returns, read $014C into B, load A with $06, then write the full word to $3068 at $7BA3. A nested IRQ may change shared RAM while saving and restoring the older B of the interrupted caller. |

## Significant findings

- **SF-102.** $7C62 uses the native stack as an arithmetic operand. PSHB/PSHA stack the low and high bytes of the prior weighted error. TSX addresses that word for SUBD and PULX removes it before the ordinary return.
- **SF-103.** Trip and recovery use separate battery thresholds and different equality behavior. A full-scale trip at threshold equality sets the fault, while recovery at equality holds inhibit and its counter. The return tail can still run with current calculation disabled.
- **SF-104.** The command reload at $7B9E is a distinct publication boundary. With a nested tick just before it, the actual $3068 writes are $066A then $066A. With the same tick just afterward at $7BA1, the writes are $066A then $0660. Both end with $0150=1489 and $014C=106 decimal. These are supplied interrupt histories, subject to the existing arrival-time constraints.

## Legacy comparison and verification

The existing host differential matched 5,400 ROM results across 1,800 histories of three ticks. It exercises all 116 callee starts and 47 of 48 syntactic conditional outcomes. The remaining $7C91 fall-through follows an unsigned compare against zero and cannot occur with intact flags. The legacy routine preserves stable-state error arithmetic, clamping, command scaling and the observation decisions. It abstracts temporary stack traffic and CCR effects, and named host fields hide native RAM load/store boundaries. The scoped reconstruction retains those boundaries and references the separate caller module for the final write.

Directed native replay checks the actual signed word read at $7C63, both return words, the full $3068 write, stock battery equality on trip and recovery, the disabled route and the two nested command-reload histories. No established fixed address required a new role. The replay uses supplied ADC readiness and interrupt arrivals. Physical current response, the feasibility of all interrupt timings and independent full review remain open.

**Checkpoint.** Review the $91A3 IAC step and its handoff to the ADC/current sequence next.
