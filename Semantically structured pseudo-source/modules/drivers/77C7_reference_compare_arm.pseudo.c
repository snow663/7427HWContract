/* BMHM $31 — 77C7..77F6;77F7..7826;36 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/drivers/reference_timer_arm.c
 * Finding: Mirrored arm routines use min delay 6, wrapping TCNT addition, publish armed RAM before acknowledgment and enable. Actual D reload from armed RAM before CPD and again before STD; legacy caches candidate, equivalent only for stable owner values. N-only comparison and actual RTS.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state reference_arm_77C7() {
    X=nzv16(0x3000); D=nzv16(read16(0x081F)); // 77C7/77CA
    (void)sub16(D,6); if (C) D=nzv16(6); // 77CD/77D1/77D3
    D=add16(D,read16(X+0x0E)); write16(0x0821,nzv16(D)); // 77D6/77D8
    A=nzv8(0x08); write8(X+0x23,nzv8(A)); // 77DB/77DD
    write8(X+0x22,nzv8(read8(X+0x22)|0x08)); // 77DF
    if (read8(X)&0x08) { // 77E2
        D=nzv16(read16(0x0821)); (void)sub16(D,read16(X+0x1E)); // 77E6/77E9
        if (!N) goto done; // 77EC
    }
    write8(X+0x20,nzv8(read8(X+0x20)|0x03)); // 77EE
    D=nzv16(read16(0x0821)); write16(X+0x1E,nzv16(D)); // 77F1/77F4
done:
    PC=pull16(); transfer(PC); // 77F6
}
machine_state reference_arm_77F7() {
    X=nzv16(0x3000); D=nzv16(read16(0x081F)); // 77F7/77FA
    (void)sub16(D,6); if (C) D=nzv16(6); // 77FD/7801/7803
    D=add16(D,read16(X+0x0E)); write16(0x0823,nzv16(D)); // 7806/7808
    A=nzv8(0x10); write8(X+0x23,nzv8(A)); // 780B/780D
    write8(X+0x22,nzv8(read8(X+0x22)|0x10)); // 780F
    if (read8(X)&0x10) { // 7812
        D=nzv16(read16(0x0823)); (void)sub16(D,read16(X+0x1C)); // 7816/7819
        if (!N) goto done; // 781C
    }
    write8(X+0x20,nzv8(read8(X+0x20)|0x0C)); // 781E
    D=nzv16(read16(0x0823)); write16(X+0x1C,nzv16(D)); // 7821/7824
done:
    PC=pull16(); transfer(PC); // 7826
}


/* Exact reviewed PC/byte anchors:
 * 77C7  CE 30 00  LDX
 * 77CA  FC 08 1F  LDD
 * 77CD  1A 83 00 06  CPD
 * 77D1  24 03  BCC
 * 77D3  CC 00 06  LDD
 * 77D6  E3 0E  ADDD
 * 77D8  FD 08 21  STD
 * 77DB  86 08  LDAA
 * 77DD  A7 23  STAA
 * 77DF  1C 22 08  BSET
 * 77E2  1F 00 08 08  BRCLR
 * 77E6  FC 08 21  LDD
 * 77E9  1A A3 1E  CPD
 * 77EC  2A 08  BPL
 * 77EE  1C 20 03  BSET
 * 77F1  FC 08 21  LDD
 * 77F4  ED 1E  STD
 * 77F6  39  RTS
 * 77F7  CE 30 00  LDX
 * 77FA  FC 08 1F  LDD
 * 77FD  1A 83 00 06  CPD
 * 7801  24 03  BCC
 * 7803  CC 00 06  LDD
 * 7806  E3 0E  ADDD
 * 7808  FD 08 23  STD
 * 780B  86 10  LDAA
 * 780D  A7 23  STAA
 * 780F  1C 22 10  BSET
 * 7812  1F 00 10 08  BRCLR
 * 7816  FC 08 23  LDD
 * 7819  1A A3 1C  CPD
 * 781C  2A 08  BPL
 * 781E  1C 20 0C  BSET
 * 7821  FC 08 23  LDD
 * 7824  ED 1C  STD
 * 7826  39  RTS
 */
