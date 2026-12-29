/* BMHM $31 — A9E0..A9E4;2 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_extension.c
 * Finding: Shared0086.6 gates genuine JSR1812; supplied module body and ABI unknown. Preserve external call and continuation, no invented successful return.
 * Open scope: Live bus, CCR/stack and interrupt permutations, joined semantic execution, physical output and independent full review remain open; external 1812 body and ABI unknown
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand; BGT=!Z && N==V, BLT=N!=V.
 * NEG/ASL set NZVC; LSR sets N=0, Z, C=old bit0, V=N xor C.
 * BIT/loads/stores set NZV and preserve C; INC/DEC preserve C.
 * MUL sets C from bit7, ABX/TSX/INS preserve flags. INX changes Z only.
 * CLR sets Z and clears N,V,C. transfer is nonreturning.
 * call_external pushes real return address; arbitrary supplied-code effects.
 * Not compilable firmware.
 */
machine_state spark_extension_A9E0() {
LA9E0: if ((!(read8(0x0086) & 0x40))) transfer(0xA9E7);
LA9E4: call_external(0x1812,0xA9E7); /* genuine JSR; unknown body may not return */
    transfer(0xA9E7);
}

/* Exact reviewed PC/byte anchors:
 * A9E0  13 86 40 03  BRCLR
 * A9E4  BD 18 12  JSR
 */
