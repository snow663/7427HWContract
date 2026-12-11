/* BMHM $31 — $FBD4–$FBD4.
 * Literal nonreturning branch. A new factory timer entry can replace the frame and start another cycle.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_wait_FBD4() {
LFBD4: goto LFBD4;
}

/* Exact reviewed PC/byte anchors:
 * FBD4  20 FE  BRA
 */
