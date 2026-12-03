/* BMHM $31 — 7459..7469;7 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/startup/reset_timers.c;pseudo-source/src/drivers/timer_arm.c
 * Finding: Factory +8 literal rather than tunable first_compare_counts. Acknowledge TFLG1 before TCNT word read, add16 wrap, TOC3 store, TMSK1 A0 enable. No invented C return.
 * Open scope: physical timer phase and interrupt arrival histories
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state first_timer_arm_7459()
{
    A = nzv8(0xFF); write8(0x3023,nzv8(A)); // 7459/745B
    D = nzv16(read16(0x300E)); // 745E
    D = add16(D,8); // 7461
    write16(0x301A,nzv16(D)); // 7464
    A = nzv8(0xA0); write8(0x3022,nzv8(A)); // 7467/7469
    transfer(0x746C);
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 7459  86 FF  LDAA
 * 745B  B7 30 23  STAA
 * 745E  FC 30 0E  LDD
 * 7461  C3 00 08  ADDD
 * 7464  FD 30 1A  STD
 * 7467  86 A0  LDAA
 * 7469  B7 30 22  STAA
 */
