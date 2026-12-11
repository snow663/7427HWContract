/* BMHM $31 — $7B3D–$7B43.
 * Join the same gear selector and output writer without the slot 3 prefix.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_0b_7B3D() {
L7B3D: call_resident(0xD4EB,0x7B40);
L7B40: call_resident(0xC514,0x7B43);
L7B43: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B3D  BD D4 EB  JSR
 * 7B40  BD C5 14  JSR
 * 7B43  39  RTS
 */
