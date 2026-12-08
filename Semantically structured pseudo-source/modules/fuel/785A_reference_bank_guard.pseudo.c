/* BMHM $31 — 785A..7874;12 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/fuel/reference_bank_guard.c
 * Finding: ROM 5B03 bit6 gates observation; counter084E saturates without rewriting FF, compares strictly greater than 4E6F, latches 0019.6 without clearing it on other paths. Legacy scalar agrees; physical fault identity not inferred.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state reference_bank_guard_785A() {
    A=nzv8(read8(0x5B03)); (void)nzv8(A&0x40); // 785A/785D BITA
    if (Z) goto done; // 785F
    A=nzv8(read8(0x084E)); (void)sub8(A,0xFF); // 7861/7864
    if (!Z) { A=inc8(A); write8(0x084E,nzv8(A)); } // 7866/7868/7869
    (void)sub8(A,read8(0x4E6F)); // 786C
    if (!C&&!Z) write8(0x0019,nzv8(read8(0x0019)|0x40)); // 786F/7871
done:
    PC=pull16(); transfer(PC); // 7874
}

/* Exact reviewed PC/byte anchors:
 * 785A  B6 5B 03  LDAA
 * 785D  85 40  BITA
 * 785F  27 13  BEQ
 * 7861  B6 08 4E  LDAA
 * 7864  81 FF  CMPA
 * 7866  27 04  BEQ
 * 7868  4C  INCA
 * 7869  B7 08 4E  STAA
 * 786C  B1 4E 6F  CMPA
 * 786F  23 03  BLS
 * 7871  14 19 40  BSET
 * 7874  39  RTS
 */
