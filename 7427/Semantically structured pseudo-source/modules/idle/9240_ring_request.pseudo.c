/* BMHM $31 — 9240..9246;3 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_boot.c
 * Finding: Literal LDX 004C, indexed BSET mask10, RTS. Legacy boot inline update lacks X and machine call effects. Separate resident entry without duplicating boot routine migration.
 * Open scope: actual consumer, hardware timing and interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state iac_ring_request_9240()
{
    X=nzv16(0x004C); // 9240
    write8(X,nzv8(read8(X)|0x10)); // 9243
    PC=pull16(); transfer(PC); // 9246
}

/* Exact reviewed PC/byte anchors:
 * 9240  CE 00 4C  LDX
 * 9243  1C 00 10  BSET
 * 9246  39  RTS
 */
