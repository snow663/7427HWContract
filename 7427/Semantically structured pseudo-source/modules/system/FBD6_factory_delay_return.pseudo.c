/* BMHM $31 — $FBD6–$FBD6.
 * Literal RTS shared by the board gaps. Preserve each call site and its native return PC.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_delay_return_FBD6() {
LFBD6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * FBD6  39  RTS
 */
