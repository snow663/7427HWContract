/* BMHM $31 — $E6E4–$E6E4.
 * Literal adjacent RTS entry. No state publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_reserved_return_E6E4() {
LE6E4: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E6E4  39  RTS
 */
