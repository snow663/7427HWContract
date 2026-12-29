/* BMHM $31 — F2FD..F325;21 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/system/ram_clear.c
 * Finding: Legacy count-aligned byte prefix and low-byte block wrap correct. CLR performs operand read before write; legacy write-only shortcut omits that effect. Exact register/CCR state and zero block count executing 256 iterations preserved.
 * Open scope: bus-read side effects, caller aliases and interrupt histories not replayed
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state ram_clear_F2FD()
{
    // X=start address, D=count. Align count, not address.
    for (;;) {
        (void)nzv8(B&7); // F2FD
        if (Z) break; // F2FF
        clear_memory8(X); // F301
        X = inc16_z(X); // F303
        D = sub16(D,1); // F304
        if (Z) goto done; // F307/F309
    }
    D = lsrd(D); D = lsrd(D); D = lsrd(D); // F30B/F30C/F30D
    A = nzv8(B); B = nzv8(8); // F30E/F30F
    Y = nzv16(0); // F311
    do {
        for_each_in_order(offset in {0,2,4,6})
            write16(X+offset,nzv16(Y)); // F315/F318/F31B/F31E
        X = u16(X+B); // F321
        A = dec8(A); // F322
    } while (!Z); // F323
done:
    PC = pull16(); transfer(PC); // F325
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * F2FD  C5 07  BITB
 * F2FF  27 0A  BEQ
 * F301  6F 00  CLR
 * F303  08  INX
 * F304  83 00 01  SUBD
 * F307  26 F4  BNE
 * F309  20 1A  BRA
 * F30B  04  LSRD
 * F30C  04  LSRD
 * F30D  04  LSRD
 * F30E  17  TBA
 * F30F  C6 08  LDAB
 * F311  18 CE 00 00  LDY
 * F315  1A EF 00  STY
 * F318  1A EF 02  STY
 * F31B  1A EF 04  STY
 * F31E  1A EF 06  STY
 * F321  3A  ABX
 * F322  4A  DECA
 * F323  26 F0  BNE
 * F325  39  RTS
 */
