/* BMHM $31 — 718A..71C0;23 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/startup/reset_sensors.c;pseudo-source/src/system/factory_admit.c
 * Finding: Diagnostic window latches 0050.3 before later gates; persists if later gate fails. Raw reads/ordering, CLR operand read and tail JMP7459 replace host boundary. Calls preserve actual machine context.
 * Open scope: F20D/F245/C56F callee semantics and RAM aliases; manufacturing-mode runtime body
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state sample_and_admit_718A()
{
    call_resident(0xF20D,0x718D); // 718A
    call_resident(0xF245,0x7190); // 718D
    call_resident(0xC56F,0x7193); // 7190
    A = nzv8(read8(0x082F)); (void)sub8(A,0x64); // 7193/7196
    if (!C) goto normal; // 7198
    (void)sub8(A,0x28); if (C) goto normal; // 719A/719C
    write8(0x0050,nzv8(read8(0x0050)|8)); // 719E
    A = nzv8(read8(0x00A6)); (void)sub8(A,0xFC); // 71A1/71A3
    if (C) goto normal; // 71A5
    A = nzv8(read8(0x082D)); (void)sub8(A,0xFC); // 71A7/71AA
    if (C) goto normal; // 71AC
    A = nzv8(read8(0x00A5)); (void)sub8(A,5); // 71AE/71B0
    if (!C&&!Z) goto normal; // 71B2
    write8(0x0044,nzv8(read8(0x0044)|1)); // 71B4
    clear_memory8(0x0001); // 71B7
    X = nzv16(0xB93A); write16(0x3FFC,nzv16(X)); // 71BA/71BD
    transfer(0x7459); // 71C0 JMP
normal:
    transfer(0x71C3);
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 718A  BD F2 0D  JSR
 * 718D  BD F2 45  JSR
 * 7190  BD C5 6F  JSR
 * 7193  B6 08 2F  LDAA
 * 7196  81 64  CMPA
 * 7198  24 29  BCC
 * 719A  81 28  CMPA
 * 719C  25 25  BCS
 * 719E  14 50 08  BSET
 * 71A1  96 A6  LDAA
 * 71A3  81 FC  CMPA
 * 71A5  25 1C  BCS
 * 71A7  B6 08 2D  LDAA
 * 71AA  81 FC  CMPA
 * 71AC  25 15  BCS
 * 71AE  96 A5  LDAA
 * 71B0  81 05  CMPA
 * 71B2  22 0F  BHI
 * 71B4  14 44 01  BSET
 * 71B7  7F 00 01  CLR
 * 71BA  CE B9 3A  LDX
 * 71BD  FF 3F FC  STX
 * 71C0  7E 74 59  JMP
 */
