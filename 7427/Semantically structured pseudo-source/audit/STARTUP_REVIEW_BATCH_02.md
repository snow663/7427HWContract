# Startup semantic review batch 2

Merged baseline ad8615c21c7897d396ce8c1e6594cbb122d98292. 7 new scoped-reviewed modules; 362 distinct rooted instruction starts matched directly to recorded ROM evidence; 11 additional legacy routine mappings and 4 resident helper entries.

| Module | Starts | Finding |
|---|---:|---|
| 71C3 | 211 | Legacy recovery algorithms are substantially correct. Restore Y checksum ABI, exact 7208 captured-A nonreturning loop, three clear calls, stack-saved B and cumulative-sum observation. Nineteen recovery groups are unrolled ROM, not an extra machine loop; final three stores use live B=0. ID AA bypasses checksum mismatch only after CONFIG=0B. |
| 7393 | 60 | Legacy controller seeding matches high-level order and saturating MAP arithmetic. Restore exact MUL/ASLD flags, PSHA/PULB of old coolant across three calls, individual byte stores and literal callee PC continuations. No low-byte zeroing except explicit CLRB/STD. |
| 7431 | 16 | Legacy reset_serial name misleading: literal scheduler phase 0E, BLM seed 80, startup counter 14, COP 55/AA and output shadow 40. Exact RAM[0004].3 controls ROM[4D96] to 02CE. No SCI init or calibration-phase parameter here. |
| F280 | 7 | Legacy count and value correct; restore literal inclusive range 02B3..02C7, X exit 02C8, A=80, final compare flags and RTS. |
| F28E | 13 | Boot maximum/minimum are loaded once from 48FD/48FE. Each cell is reread for lower-bound test after optional upper write; two independent comparisons, not else-if or normalized bounds. Legacy algorithm agrees for stable owner storage; raw reads/registers explicit. |
| F2AA | 47 | Legacy restricted X=4008 byte sum and COP cadence agree. Preserve general incoming X alignment prefix, stack-temporary extraction, D/Y exchange and Y result, 8-byte unrolled additions with carry, actual COMA and wrap-to-zero exit. General alternate X entry is represented but not validated as a supported caller. |
| F326 | 8 | Existing negative byte sum is correct. Restore actual X=0014 descending through 000B, B count to zero, A modulo-256 subtraction, final DECB flags, X=000A and return. FF96 tail jump enters this same body. |

ROM checksum reduction for recorded X=4008: sum over 4008..FFFF = 688C; stored word 4006 = 688C; ID 4008 = 31. Static byte sum, not a new CPU replay. For rooted X=4008, 255 initial groups then 23 groups of 256, with eight bytes per group and 24 watchdog pairs. The routine returns sum in Y, not D.

Startup now has contiguous scoped representation from 7100 through 74D1, with manufacturing admission jumping to 7459 and ROM failure possibly remaining at 7208. 74D3 helper is also represented. The legacy reset_sequence is a host orchestration contract, not an independent factory entry: keep pending until joined startup/ISR and callee review. The 7100 resident entry remains pending as a whole until that joined review, rather than inflating full-entry status. No independent full semantic ledger claim. No legacy C, ROM or calibration changes.

Next review: startup callees and interrupt handlers; check complete joined ordinary and manufacturing paths, actual shared RAM owners, and interrupt admission. The present review is static, not a newly executed full-reset replay.
