/* BMHM $31 — $EE5F–$EE5F.
 * Literal reserved return in the common Slot 04 sequence.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_reserved_ee5f_EE5F() {
LEE5F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EE5F  39  RTS
 */
