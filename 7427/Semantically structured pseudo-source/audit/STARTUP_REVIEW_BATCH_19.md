# Batch 19 — Complete resident spark command

Baseline 4f59a3bbe6d203742f4d25b6f6a3493b2a4d7d14; all three batch 18 final workflows passed. 315 rooted starts, ten routine migrations, no new resident entries. A700..AB43 now covered locally; AB44 output conversion remains open. Explicit supplied-code call1812 at A9E4 is not reconstructed. Wrapper migration remains pending joined review.

- A84E: Idle direction uses unsigned SUBD borrow, not N; overflow path still executes the discarded subtraction. Actual stack holds curve pointer and amplitude; large-error coordinate uses carry and high-byte threshold; only positive correction capped.
- A906: Disabled paths retain state; idle seeds baseline. Off-idle error stored before lag; byte offset wraps before cap. Second sign read and fresh correction sample determine add/subtract.
- A97A: Shared startup/recovery word01F2. DFCO saves and subtracts retard; expiration clears latch but still applies recovery in same call. Fresh0208 read after rounded product.
- A9E0: Shared0086.6 gates genuine JSR1812; supplied module body and ABI unknown. Preserve external call and continuation, no invented successful return.
- A9E7: Disabled retains latch; enabled request, strict coolant and entry/retained TPS gates. Success replaces entire composite; failure clears latch.
- AA1A: Bias subtraction first commits01EE. True signed BGT uses Z and N xor V, not N alone. Equality takes ADDD recovery with live command reread and store.
- AA33: Burst expiry still subtracts gain even after clearing latch; following normal KR can execute on same pass. DEC memory wraps; arm path does not subtract.
- AA81: Literal SEI/read/CLR/CLI; low speed AND RPM retains old020C without subtracting. Fault bypasses cap; ASLD carry bypasses old020C. TSX stack operand read and INS preserved.
- AADC: Transmission precedence bit08 then mask17 with independent samples, recovery TPS gate otherwise normal. Signed BLT uses N xor V; equal stores; early414A read retained.
- AB1A: Service edits follow signed limits; independent indexed flag reads, optional zero, wrapping byte adjustment. Both command stores unconditional; no final clamp.

Instruction-indexed effect form chosen for larger batch to retain exact register and branch effects; not a compilable translation. Static review 87 branch/jump edges, 7 JSR sites (6 admitted resident helper calls, one external) and all continuations. Exhaustive scalar check: all 65,536 unsigned idle error magnitudes match literal ASLD/coordinate selection and piecewise formula. Existing modifier 225,622 and command 356,872 C/ROM comparisons preserved, not rerun. No new formal source certificates or frozen legacy/BIN changes.

Next: AB44..ABCA output conversion and A466..A4EB prelude; joined root audit. Retain unknown physical output and external ABI.
