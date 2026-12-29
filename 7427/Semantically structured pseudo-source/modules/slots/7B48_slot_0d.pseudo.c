/* BMHM $31 — $7B48–$7B51.
 * Run the shared output writer before MAT and slot D diagnostics, then restore the dispatcher return.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_0d_7B48() {
L7B48: call_resident(0xCCC1,0x7B4B);
L7B4B: call_resident(0xDBFB,0x7B4E);
L7B4E: call_resident(0xDC89,0x7B51);
L7B51: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B48  BD CC C1  JSR
 * 7B4B  BD DB FB  JSR
 * 7B4E  BD DC 89  JSR
 * 7B51  39  RTS
 */
