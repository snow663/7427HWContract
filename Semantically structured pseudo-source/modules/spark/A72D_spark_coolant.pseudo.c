/* BMHM $31 — A72D..A761;25 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_coolant.c
 * Finding: Mode byte43AE sampled after vacuum; alternate load fresh read. INX advances to header43AF. Coolant transform and fresh cold-idle floor read; idle bit0050.7 tested by LDAB/BPL.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_coolant_A72D() {
    X=nzv16(0x43AE); B=nzv8(read8(0x01C9)); A=nzv8(read8(X)); // A72D..A733
    if (!Z) B=nzv8(read8(0x01C0)); // A735/A737
    X=inc16_z(X); B=lsrb(B); A=nzv8(read8(0x0006)); // A73A..A73C
    (void)sub8(A,0xB0); // A73E
    if (!C&&!Z) { (void)sub8(A,0xD0); if (!C&&!Z) A=nzv8(0xD0); A=sub8(A,0x58); A=asla(A); } // A740..A74A
    call_resident(0xF4DE,0xA74E); B=nzv8(read8(0x0050)); // A74B/A74E
    if (N) { // A750
        B=nzv8(read8(0x0006)); (void)sub8(B,read8(0x4140)); // A752/A754
        if (C) { (void)sub8(A,read8(0x413C)); if (C) A=nzv8(read8(0x413C)); } // A757..A75E
    }
    write8(0x01F9,nzv8(A)); transfer(0xA764); // A761
}

/* Exact reviewed PC/byte anchors:
 * A72D  CE 43 AE  LDX
 * A730  F6 01 C9  LDAB
 * A733  A6 00  LDAA
 * A735  27 03  BEQ
 * A737  F6 01 C0  LDAB
 * A73A  08  INX
 * A73B  54  LSRB
 * A73C  96 06  LDAA
 * A73E  81 B0  CMPA
 * A740  23 09  BLS
 * A742  81 D0  CMPA
 * A744  23 02  BLS
 * A746  86 D0  LDAA
 * A748  80 58  SUBA
 * A74A  48  ASLA
 * A74B  BD F4 DE  JSR
 * A74E  D6 50  LDAB
 * A750  2A 0F  BPL
 * A752  D6 06  LDAB
 * A754  F1 41 40  CMPB
 * A757  24 08  BCC
 * A759  B1 41 3C  CMPA
 * A75C  24 03  BCC
 * A75E  B6 41 3C  LDAA
 * A761  B7 01 F9  STAA
 */
