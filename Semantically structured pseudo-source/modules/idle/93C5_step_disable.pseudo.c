/* BMHM $31 — 93C5..93CF;5 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_step_disable.c
 * Finding: If reset bit 0009.0 set, no control-byte read/write. Otherwise read 000A, retain mask 0C and publish; preserve raw flags and RTS. Legacy matches.
 * Open scope: coil state electrical meaning and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state iac_step_disable_93C5()
{
    if(!(read8(0x0009)&1)) { // 93C5
        A=nzv8(read8(0x000A)); A=nzv8(A&0x0C); store8_nzv(0x000A,A); // 93C9..93CD
    }
    PC=pull16(); transfer(PC); // 93CF
}

/* Exact reviewed PC/byte anchors:
 * 93C5  12 09 01 06  BRSET
 * 93C9  96 0A  LDAA
 * 93CB  84 0C  ANDA
 * 93CD  97 0A  STAA
 * 93CF  39  RTS
 */
