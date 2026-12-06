/* BMHM $31 — F326..F332;8 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/service/diagnostic_checksum.c
 * Finding: Existing negative byte sum is correct. Restore actual X=0014 descending through 000B, B count to zero, A modulo-256 subtraction, final DECB flags, X=000A and return. FF96 tail jump enters this same body.
 * Open scope: retained RAM alias binding, interrupt histories and unestablished external callers
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state retained_checksum_F326()
{
    X=nzv16(0x0014); B=nzv8(10); A=clear8(); // F326/F329/F32B
    do {
        A=sub8(A,read8(X)); X=dec16_z(X); B=dec8(B); // F32C/F32E/F32F
    } while (!Z); // F330
    PC=pull16(); transfer(PC); // F332
}

/* Exact reviewed PC/byte anchors:
 * F326  CE 00 14  LDX
 * F329  C6 0A  LDAB
 * F32B  4F  CLRA
 * F32C  A0 00  SUBA
 * F32E  09  DEX
 * F32F  5A  DECB
 * F330  26 FA  BNE
 * F332  39  RTS
 */
