/* BMHM $31 — F275..F27F;7 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/drivers/adc_mux.c
 * Finding: Legacy two fresh PORTD reads agree for X=3000. Restore indexed incoming X, three literal ASLA operations and final accumulator/CCR effects. Selector is not masked to three bits by this routine.
 * Open scope: hardware PORTD settling and nonstandard caller X/A contexts; interrupt interleavings
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state adc_mux_F275()
{
    write8(X+8,nzv8(read8(X+8)&0xC7)); // F275: first PORTD read/RMW
    A=asl8(A); // F278
    A=asl8(A); // F279
    A=asl8(A); // F27A
    A=nzv8(A|read8(X+8)); // F27B: second fresh PORTD read
    write8(X+8,nzv8(A)); // F27D
    PC=pull16(); transfer(PC); // F27F
}

/* Exact reviewed PC/byte anchors:
 * F275  1D 08 38  BCLR
 * F278  48  ASLA
 * F279  48  ASLA
 * F27A  48  ASLA
 * F27B  AA 08  ORAA
 * F27D  A7 08  STAA
 * F27F  39  RTS
 */
