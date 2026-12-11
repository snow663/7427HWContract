/* BMHM $31 — $7B52–$7B59.
 * Set the late-refresh latch only while the request is live. Preserve it on the clear-request return.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_0e_7B52() {
L7B52: if ((read8(0x0051) & 0x04) == 0) goto L7B59;
L7B56: write8(0x0004,nzv8(read8(0x0004) | 0x04));
L7B59: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B52  13 51 04 03  BRCLR
 * 7B56  14 04 04  BSET
 * 7B59  39  RTS
 */
