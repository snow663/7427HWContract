/* BMHM $31 — F3ED..F3ED;1 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/drivers/board_latch.c;pseudo-source/src/startup/reset_outputs.c
 * Finding: F3ED is literal RTS. Host delay approximates JSR/RTS but loses stack effects. No invented timer routine.
 * Open scope: call-site timing and peripheral settling not qualified; callers reviewed separately
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state delay_return_F3ED()
{
    PC = pull16(); transfer(PC); // F3ED RTS
    // Extended JSR + RTS: nominal 11 E cycles. No delay loop.
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * F3ED  39  RTS
 */
