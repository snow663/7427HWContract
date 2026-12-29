/* BMHM $31 — $7B44–$7B47.
 * Call the shared register-service chain and return to the scheduler.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_0c_7B44() {
L7B44: call_resident(0xCC35,0x7B47);
L7B47: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B44  BD CC 35  JSR
 * 7B47  39  RTS
 */
