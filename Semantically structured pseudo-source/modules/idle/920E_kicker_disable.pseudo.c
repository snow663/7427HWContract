/* BMHM $31 — 920E..9225;8 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_kicker_disable.c
 * Finding: Clear 0037 mask18 first; reread bit2, only then clear timer 088D and bit2. Conditional 0036.6 set avoids redundant RMW. Always set 004B.7. Legacy named effects agree under stable owner binding; actual reads/CLR and flags restored.
 * Open scope: alias binding, IAC physical output and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state iac_kicker_disable_920E()
{
    write8(0x0037,nzv8(read8(0x0037)&0xE7)); // 920E
    if(read8(0x0037)&4) { // 9211
        clear_memory8(0x088D); write8(0x0037,nzv8(read8(0x0037)&0xFB)); // 9215/9218
    }
    if(!(read8(0x0036)&0x40)) write8(0x0036,nzv8(read8(0x0036)|0x40)); // 921B/921F
    write8(0x004B,nzv8(read8(0x004B)|0x80)); // 9222
    PC=pull16(); transfer(PC); // 9225
}

/* Exact reviewed PC/byte anchors:
 * 920E  15 37 18  BCLR
 * 9211  13 37 04 06  BRCLR
 * 9215  7F 08 8D  CLR
 * 9218  15 37 04  BCLR
 * 921B  12 36 40 03  BRSET
 * 921F  14 36 40  BSET
 * 9222  14 4B 80  BSET
 * 9225  39  RTS
 */
