/* BMHM $31 — $7B2F–$7B38.
 * Call EGR demand, slow IAC and VSS filtering in factory order before restoring the dispatcher frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_09_7B2F() {
L7B2F: call_resident(0xCF16,0x7B32);
L7B32: call_resident(0xA2B0,0x7B35);
L7B35: call_resident(0xD4DA,0x7B38);
L7B38: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B2F  BD CF 16  JSR
 * 7B32  BD A2 B0  JSR
 * 7B35  BD D4 DA  JSR
 * 7B38  39  RTS
 */
