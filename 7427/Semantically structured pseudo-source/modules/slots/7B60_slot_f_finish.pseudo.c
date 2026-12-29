/* BMHM $31 — $7B60–$7B6C.
 * Run native diagnostic calls, then slow fuel. Set the refresh request only after slow fuel returns.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_f_finish_7B60() {
L7B60: call_resident(0xE62D,0x7B63);
L7B63: call_resident(0xE6E5,0x7B66);
L7B66: call_resident(0xE286,0x7B69);
L7B69: write8(0x0051,nzv8(read8(0x0051) | 0x04));
L7B6C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B60  BD E6 2D  JSR
 * 7B63  BD E6 E5  JSR
 * 7B66  BD E2 86  JSR
 * 7B69  14 51 04  BSET
 * 7B6C  39  RTS
 */
