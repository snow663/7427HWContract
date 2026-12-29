/* BMHM $31 — A7D7..A81B;31 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_sum.c
 * Finding: Incoming D is EGR producer's just-stored word, not reread01F4. ADDD0080 wraps; ABX builds sum without CCR effects; sequential SUBB/SBCA borrows subtract biases, conditional transmission bias and two retard terms.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_sum_A7D7() {
    D=add16(D,0x0080); B=nzv8(A); X=nzv16(0); X=u16(X+B); // A7D7..A7DE
    B=nzv8(read8(0x01FB)); X=u16(X+B); // A7DF/A7E2
    B=nzv8(read8(0x01F8)); X=u16(X+B); // A7E3/A7E6
    B=nzv8(read8(0x01FC)); X=u16(X+B); // A7E7/A7EA
    B=nzv8(read8(0x01F9)); X=u16(X+B); // A7EB/A7EE
    B=nzv8(read8(0x02CB)); X=u16(X+B); swap(D,X); // A7EF..A7F3
    B=sub8(B,read8(0x413B)); A=sub8_with_borrow(A,0,C); // A7F4/A7F7
    B=sub8(B,read8(0x413C)); A=sub8_with_borrow(A,0,C); // A7F9/A7FC
    B=sub8(B,read8(0x413D)); A=sub8_with_borrow(A,0,C); // A7FE/A801
    B=sub8(B,read8(0x413E)); A=sub8_with_borrow(A,0,C); // A803/A806
    if (read8(0x00A4)&0x0F) { B=sub8(B,read8(0x55F2)); A=sub8_with_borrow(A,0,C); } // A808..A80F
    B=sub8(B,read8(0x020B)); A=sub8_with_borrow(A,0,C); // A811/A814
    B=sub8(B,read8(0x015A)); A=sub8_with_borrow(A,0,C); // A816/A819
    write16(0x01FD,nzv16(D)); transfer(0xA81E); // A81B
}

/* Exact reviewed PC/byte anchors:
 * A7D7  C3 00 80  ADDD
 * A7DA  16  TAB
 * A7DB  CE 00 00  LDX
 * A7DE  3A  ABX
 * A7DF  F6 01 FB  LDAB
 * A7E2  3A  ABX
 * A7E3  F6 01 F8  LDAB
 * A7E6  3A  ABX
 * A7E7  F6 01 FC  LDAB
 * A7EA  3A  ABX
 * A7EB  F6 01 F9  LDAB
 * A7EE  3A  ABX
 * A7EF  F6 02 CB  LDAB
 * A7F2  3A  ABX
 * A7F3  8F  XGDX
 * A7F4  F0 41 3B  SUBB
 * A7F7  82 00  SBCA
 * A7F9  F0 41 3C  SUBB
 * A7FC  82 00  SBCA
 * A7FE  F0 41 3D  SUBB
 * A801  82 00  SBCA
 * A803  F0 41 3E  SUBB
 * A806  82 00  SBCA
 * A808  13 A4 0F 05  BRCLR
 * A80C  F0 55 F2  SUBB
 * A80F  82 00  SBCA
 * A811  F0 02 0B  SUBB
 * A814  82 00  SBCA
 * A816  F0 01 5A  SUBB
 * A819  82 00  SBCA
 * A81B  FD 01 FD  STD
 */
