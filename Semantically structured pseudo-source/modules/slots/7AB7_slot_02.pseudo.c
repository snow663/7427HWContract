/* BMHM $31 — $7AB7–$7ABC.
 * Mask the complete auxiliary ADC scan. Clear I and finish the slot RTS before maskable interrupt admission.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_02_7AB7() {
L7AB7: I=1;
L7AB8: call_resident(0xF20D,0x7ABB);
L7ABB: cli_with_admission_rule();
L7ABC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7AB7  0F  SEI
 * 7AB8  BD F2 0D  JSR
 * 7ABB  0E  CLI
 * 7ABC  39  RTS
 */
