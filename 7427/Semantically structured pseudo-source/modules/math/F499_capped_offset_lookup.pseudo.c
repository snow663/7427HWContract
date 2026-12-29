/* BMHM $31 — F499..F4A3;7 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/math/lookup_capped.c;pseudo-source/src/math/lookup16.c
 * Finding: Legacy capped scalar helper matches F499 with stable knots and zero offset. F49A is a distinct entry preserving incoming B, caps A before subtracting B in F4BD, rereads the cap only when exceeded, advances X past the cap, makes a literal BSR and returns. Legacy helper does not expose the nonzero-offset ABI.
 * Open scope: live bus/read timing, actual nested F4BD stack and CCR replay, caller alias and interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state capped_offset_lookup_F499()
{
    B=clear8(); // F499 CLRB; direct F49A bypasses this
L_F49A:
    compare8(A,read8(X)); // F49A CMPA
    if (!(C || Z)) A=nzv8(read8(X)); // F49C/F49E; fresh cap read
    X=inc16_z(X); // F4A0
    bsr_resident(0xF4BD,0xF4A3); // F4A1
    PC=pull16(); transfer(PC); // F4A3 RTS
}
// Stable memory: q=max(min(input,cap)-offset,0).
// F499 offset=0; F49A offset=incoming B. Table starts at incoming X+1.
// Do not replace the conditional second cap read with a cached value.

/* Exact reviewed PC/byte anchors:
 * F499  5F  CLRB
 * F49A  A1 00  CMPA
 * F49C  23 02  BLS
 * F49E  A6 00  LDAA
 * F4A0  08  INX
 * F4A1  8D 1A  BSR
 * F4A3  39  RTS
 */
