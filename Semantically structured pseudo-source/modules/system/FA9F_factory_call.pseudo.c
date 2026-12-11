/* BMHM $31 — $FA9F–$FAA7.
 * Arm the supplied action, capture the full target word and perform the native indexed call. Resume only after its return.
 * call_supplied pushes the native JSR return and transfers to the captured X value.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_call_FA9F() {
LFA9F: write8(0x0001,nzv8(read8(0x0001) | 0x01));
LFAA2: X=nzv16(read16(0x038E));
LFAA5: call_supplied(X,0xFAA7);
LFAA7: transfer(0xFAC7);
}

/* Exact reviewed PC/byte anchors:
 * FA9F  14 01 01  BSET
 * FAA2  FE 03 8E  LDX
 * FAA5  AD 00  JSR
 * FAA7  20 1E  BRA
 */
