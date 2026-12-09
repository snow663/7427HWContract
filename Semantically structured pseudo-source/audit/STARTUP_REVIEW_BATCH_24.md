# Batch 24 — Shift-lamp qualification and slot 7 return

Baseline `aed6274`. The fifth slot 7 JSR at $7B27 enters $ACA7. The shift-lamp RTS at $ADA9 returns to $7B2A, where a second RTS consumes the original dispatcher's frame.

| Factory scope | Reviewed behavior |
|---|---|
| $ACA7–$ACD0 | Feature disabled preserves the entire prior state. Stopped diagnostic indication takes priority over service; service independently selects the request bit. These routes skip the counter. |
| $ACD3–$AD0F | Sample the counter once, save it on the stack, subtract the prior baseline and publish the delta before restoring and storing the new baseline. Coolant equality rejects; throttle equality passes. Speed must be at least five raw counts. The upper RPM override sets the request before ratio estimation or hold aging. |
| $AD12–$AD50 | Use the FDIV quotient and a wrapped 16-bit scaled counter delta for IDIV. The low quotient byte selects a candidate on threshold equality. Four misses leave gear five. Reload selection uses the then-current gear; a direct override can bypass reloading. |
| $AD52–$ADA9 | Candidate-specific RPM must strictly exceed its threshold. TPS gain rounds the doubled product and saturates on either carry. Select an RPM view using gear and retained lamp state. Apply the barometric view and saturate the doubled product. Equality qualifies. Old hold one clears the request while writing zero; an old zero asserts it. |

The retained C implementation agrees on these decisions for stable inputs. The new notation preserves register-width arithmetic, fresh reads, both F4BD lookup calls and the actual stack exchanges. Exceptional divide remainder is unspecified and is overwritten or unused on these paths. No new fixed address role was established.

**Verification.** The ordered slot test enters $7B1B, runs all five actual resident callees with the optional module absent, checks the two stacked return addresses and observes return to the caller. It covers feature-off retention, stopped diagnostic priority, service-off override and the normal sample-before-coolant-rejection path with a wrapped counter. A local one-step check exercised 32 states per new PC (3,744 cases) against the repository interpreter with shared arithmetic primitives. It excluded only the unspecified remainder on exceptional divides. The 117 new starts are scoped software evidence; the external $180C implementation and physical counter/lamp behavior remain unresolved.

**Checkpoint.** All five direct resident targets now have scoped reviews. Next is the scheduler root, starting with slot selection at $7A44 and its caller in the dispatcher at $7989.
