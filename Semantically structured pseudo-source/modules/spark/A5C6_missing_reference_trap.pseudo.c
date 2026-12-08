/* BMHM $31 — A5C6..A5D7;7 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_timeout.c
 * Finding: Timeout clears only 004F bits 90 and 0044.3; preserves EST qualification. Sets 005F to FFFF, clears 3060.4 via RMW, executes SWI at A5D7. SWI creates a frame with PC A5D8 and vectors through FFF6; alternate A5D8 already owned separately. No immediate reset or host return.
 * Open scope: Joined runtime histories of the new representation, all live alias/interrupt permutations, physical acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; COM sets NZ, V=0, C=1; SBCA subtracts operand+incoming C, sets NZVC.
 * compare leaves operand unchanged. FDIV follows existing machine-state contract.
 * Not compilable firmware.
 */
machine_state spark_timeout_A5C6() {
    write8(0x004F,nzv8(read8(0x004F)&0x6F)); // A5C6
    write8(0x0044,nzv8(read8(0x0044)&0xF7)); // A5C9
    D=nzv16(0xFFFF); write16(0x005F,nzv16(D)); // A5CC/A5CF
    X=nzv16(0x3060); write8(X,nzv8(read8(X)&0xEF)); // A5D1/A5D4
    push16(0xA5D8); push16(Y); push16(X); push8(A); push8(B); push8(CCR); // A5D7 SWI
    I=1; PC=read16(0xFFF6); transfer(PC); // actual FC04 trap; no assumed watchdog reset
}

/* Exact reviewed PC/byte anchors:
 * A5C6  15 4F 90  BCLR
 * A5C9  15 44 08  BCLR
 * A5CC  CC FF FF  LDD
 * A5CF  DD 5F  STD
 * A5D1  CE 30 60  LDX
 * A5D4  1D 00 10  BCLR
 * A5D7  3F  SWI
 */
