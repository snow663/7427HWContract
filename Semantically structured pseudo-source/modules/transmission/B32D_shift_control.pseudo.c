/* BMHM $31 — $B32D–$B333.
 * Run movement then observation and return to the scheduler at $7A44.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_control_B32D() {
LB32D: call_resident(0xB334,0xB330);
LB330: call_resident(0xB367,0xB333);
LB333: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B32D  BD B3 34  JSR
 * B330  BD B3 67  JSR
 * B333  39  RTS
 */
