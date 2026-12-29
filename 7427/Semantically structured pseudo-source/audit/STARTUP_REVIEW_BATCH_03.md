# Startup semantic review batch 3: ADC and acquisition

Merged baseline beb4f3ac8d207d0415610df41a8663593c2a07b9. 8 new scoped-reviewed modules;
157 distinct rooted instruction starts matched directly to recorded ROM evidence;
8 additional legacy routine mappings and 9 resident entry mappings.

| Module | Starts | Finding |
|---|---:|---|
| F275 | 7 | Legacy two fresh PORTD reads agree for X=3000. Restore indexed incoming X, three literal ASLA operations and final accumulator/CCR effects. Selector is not masked to three bits by this routine. |
| F25F | 9 | Existing twelve-poll timeout logic is correct for X=3000. Literal 001A.1 is cleared first; ADCTL start is absolute 3030 while status poll is X+30. Timeout sets 003A.0 and 001A.1 but returns normally. No abort or fresh-result guarantee; B contains remaining poll count. |
| F20D | 24 | Legacy mux7/6/1 acquisition and publication order match. Restore exact X base, JSR versus BSR call forms, raw stores 082D,01A1,082F,00A5,00A7 and shared RTS tail at F25E. No mask mutation in this body; timeout still samples. |
| F245 | 11 | Legacy TPS/MAP/O2 order and sample_map gate agree. Preserve raw 0050.0 test after TPS publication; when set, ADR2 is not read and 082E remains untouched. Shared RTS at F25E also serves F20D. Timeout does not bypass reads. |
| C56F | 10 | Mux2 selection occurs before SEI; conversion and ADR4 capture in B under mask; CLI precedes STAB0055. The instruction following CLI executes before maskable IRQ admission per current ISA contract. This is not save-and-restore of prior I; startup caller can leave with I cleared. |
| C614 | 34 | Interior BARO seed entry uses retained high byte 02F4; only zero triggers default 4E68 and full word seed with B=0. Below 13 selects literal 8F; otherwise rounded 151/256 scaling. Four independent live lookup calls preserve separate reads and raw output stores. No new MAP acquisition here. |
| C96A | 37 | Existing table selection and 106/120 hysteresis agree. Preserve short-circuit 0043.7 then 004E.0 reads; converted sample published to A8 before range change. Fault fallback reads late default before runtime threshold and conditionally replaces it with early default; no-fault path rereads A8. Index is computed from fresh 0006 after first-conversion flag clear. |
| F4BD | 25 | Legacy scalar interpolation matches stable unsigned knots. Factory F4BD subtracts B offset with underflow clamp then falls into F4C1; F4C1 preserves incoming B/X using stack, reads both adjacent knots as one word and rereads first knot after rounded product. A returns interpolated value with live CCR. F499/F49A cap wrapper remains separate. |

The startup calls at 718A/718D/7190 now have explicit resident bodies.
The synchronous MAP gate at F250 only suppresses the ordinary MAP read
and publication; this does not by itself establish the entire synchronous
sampling path. C56F clears I rather than restoring prior state. Its
STAB0055 follows CLI, subject to the documented instruction-admission rule.

The C96A fault path is an example of a transaction discrepancy hidden by
equivalent scalar values: it reads 5B1A before reading the runtime word
and threshold, and may then read 5B1B. F4C1 similarly rereads the first
knot after its rounded product. Literal read order is preserved.

F20D owns its unique prefix and tail-branches to F25E, owned by F245;
F4BD and F4C1 share a module and are separate entry points. No duplicate
instruction accounting. The capped F499/F49A wrapper stays pending.

No legacy C, ROM or calibration changes. Static review, no new dynamic
ROM replay or full semantic certificates. Next: C9F7/CA6B shared
environment and spark producer paths, remaining startup callees and
interrupt handlers, then joined reset execution.
