/* BMHM $31 — 751B..7532;11 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/fuel/reference_event.c
 * Finding: ADC delay is literal ASLD and three MUL instructions with register/CCR effects, not merely a cycle callback. No polling. Live RAM 004F.4 selects run JMP7650 or crank fallthrough7535.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state reference_adc_dispatch_751B() {
    if (read8(0x0050)&1) { // 751B
        A=nzv8(5); write8(0x3030,nzv8(A)); // 751F/7521
        D=asld(D); // 7524
        D=u16(A*B); C=bit(D,7); // 7525
        D=u16(A*B); C=bit(D,7); // 7526
        D=u16(A*B); C=bit(D,7); // 7527
        A=nzv8(read8(0x3031)); write8(0x082E,nzv8(A)); // 7528/752B
    }
    if (read8(0x004F)&0x10) transfer(0x7650); // 752E/7532
    transfer(0x7535);
}

/* Exact reviewed PC/byte anchors:
 * 751B  13 50 01 0F  BRCLR
 * 751F  86 05  LDAA
 * 7521  B7 30 30  STAA
 * 7524  05  ASLD
 * 7525  3D  MUL
 * 7526  3D  MUL
 * 7527  3D  MUL
 * 7528  B6 30 31  LDAA
 * 752B  B7 08 2E  STAA
 * 752E  13 4F 10 03  BRCLR
 * 7532  7E 76 50  JMP
 */
