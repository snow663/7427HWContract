/* BMHM $31 — AA1A..AA30;9 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_upper_limit.c
 * Finding: Bias subtraction first commits01EE. True signed BGT uses Z and N xor V, not N alone. Equality takes ADDD recovery with live command reread and store.
 * Open scope: Live bus, CCR/stack and interrupt permutations, joined semantic execution, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand; BGT=!Z && N==V, BLT=N!=V.
 * NEG/ASL set NZVC; LSR sets N=0, Z, C=old bit0, V=N xor C.
 * BIT/loads/stores set NZV and preserve C; INC/DEC preserve C.
 * MUL sets C from bit7, ABX/TSX/INS preserve flags. INX changes Z only.
 * CLR sets Z and clears N,V,C. transfer is nonreturning.
 * call_external pushes real return address; arbitrary supplied-code effects.
 * Not compilable firmware.
 */
machine_state spark_upper_limit_AA1A() {
LAA1A: D=nzv16(read16(0x01FD));
LAA1D: B=sub8(B,read8(0x4132));
LAA20: A=sub8_with_borrow(A,0x00,C);
LAA22: write16(0x01EE,nzv16(D));
LAA25: D=nzv16(read16(0x4144));
LAA28: D=sub16(D,read16(0x01EE));
LAA2B: if (!Z && N==V) transfer(0xAA33);
LAA2D: D=add16(D,read16(0x01EE));
LAA30: write16(0x01EE,nzv16(D));
    transfer(0xAA33);
}

/* Exact reviewed PC/byte anchors:
 * AA1A  FC 01 FD  LDD
 * AA1D  F0 41 32  SUBB
 * AA20  82 00  SBCA
 * AA22  FD 01 EE  STD
 * AA25  FC 41 44  LDD
 * AA28  B3 01 EE  SUBD
 * AA2B  2E 06  BGT
 * AA2D  F3 01 EE  ADDD
 * AA30  FD 01 EE  STD
 */
