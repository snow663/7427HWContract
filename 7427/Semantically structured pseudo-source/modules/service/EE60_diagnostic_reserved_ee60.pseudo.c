/* BMHM $31 — $EE60–$EE60.
 * Literal reserved return in the common Slot 04 sequence.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_reserved_ee60_EE60() {
LEE60: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EE60  39  RTS
 */
