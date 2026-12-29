/* BMHM $31 — 7164..7188;14 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/startup/reset_ram.c;pseudo-source/src/serial/serial_clear_ram.c;pseudo-source/src/system/ram_clear.c
 * Finding: Three exact RAM clear calls then serial byte loop. Legacy ranges correct; restore CLR read-before-write, X/CCR and call effects. 03FF excluded.
 * Open scope: retained-memory stage 71C3..7392; provider aliases and interrupt histories
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state reset_ram_7164()
{
    X = nzv16(0x0036); D = nzv16(0x00CA); // 7164/7167
    call_resident(0xF2FD,0x716D); // 716A
    X = nzv16(0x0100); D = nzv16(0x019D); // 716D/7170
    call_resident(0xF2FD,0x7176); // 7173
    X = nzv16(0x0800); D = nzv16(0x0100); // 7176/7179
    call_resident(0xF2FD,0x717F); // 717C
    X = nzv16(0x0360); // 717F
    do {
        clear_memory8(X); // 7182
        X = inc16_z(X); // 7184
        (void)sub16(X,0x03FF); // 7185
    } while (!Z); // 7188
    transfer(0x718A);
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 7164  CE 00 36  LDX
 * 7167  CC 00 CA  LDD
 * 716A  BD F2 FD  JSR
 * 716D  CE 01 00  LDX
 * 7170  CC 01 9D  LDD
 * 7173  BD F2 FD  JSR
 * 7176  CE 08 00  LDX
 * 7179  CC 01 00  LDD
 * 717C  BD F2 FD  JSR
 * 717F  CE 03 60  LDX
 * 7182  6F 00  CLR
 * 7184  08  INX
 * 7185  8C 03 FF  CPX
 * 7188  26 F8  BNE
 */
