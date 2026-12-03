/* BMHM $31 — CC7C..CCC0;34 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/drivers/refresh_registers.c;pseudo-source/src/startup/reset_cpu.c
 * Finding: Legacy 20 ordered register stores match with X=3000; first 17 writes are relative to incoming X, last 3 absolute. Preserve repeated immediate load, A/CCR and RTS effects.
 * Open scope: arbitrary X caller contexts, protected register acceptance and interrupt histories
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state register_refresh_CC7C()
{
    A = clear8(); // CC7C
    for_each_in_order(offset in {0x0C,0x0D,0x2C,0x0B,0x28,0x3E,0x5C,0x03})
        write8(X+offset,nzv8(A)); // CC7D..CC8B
    A = nzv8(0x26); write8(X+0x21,nzv8(A)); // CC8D/CC8F
    A = nzv8(0x40); write8(X+0x26,nzv8(A)); // CC91/CC93
    A = nzv8(0x38); write8(X+1,nzv8(A)); // CC95/CC97
    A = nzv8(0x38); write8(X+9,nzv8(A)); // CC99/CC9B
    A = nzv8(4); write8(X+0x2B,nzv8(A)); // CC9D/CC9F
    A = nzv8(0x15); write8(X+0x3C,nzv8(A)); // CCA1/CCA3
    A = nzv8(0xAC); write8(X+0x5D,nzv8(A)); // CCA5/CCA7
    A = nzv8(0xCB); write8(X+0x5F,nzv8(A)); // CCA9/CCAB
    A = nzv8(0); write8(X+0x5E,nzv8(A)); // CCAD/CCAF
    A = nzv8(0x90); write8(0x3061,nzv8(A)); // CCB1/CCB3
    A = nzv8(0xFF); write8(0x3063,nzv8(A)); // CCB6/CCB8
    A = nzv8(0); write8(0x3065,nzv8(A)); // CCBB/CCBD
    PC = pull16(); transfer(PC); // CCC0
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * CC7C  4F  CLRA
 * CC7D  A7 0C  STAA
 * CC7F  A7 0D  STAA
 * CC81  A7 2C  STAA
 * CC83  A7 0B  STAA
 * CC85  A7 28  STAA
 * CC87  A7 3E  STAA
 * CC89  A7 5C  STAA
 * CC8B  A7 03  STAA
 * CC8D  86 26  LDAA
 * CC8F  A7 21  STAA
 * CC91  86 40  LDAA
 * CC93  A7 26  STAA
 * CC95  86 38  LDAA
 * CC97  A7 01  STAA
 * CC99  86 38  LDAA
 * CC9B  A7 09  STAA
 * CC9D  86 04  LDAA
 * CC9F  A7 2B  STAA
 * CCA1  86 15  LDAA
 * CCA3  A7 3C  STAA
 * CCA5  86 AC  LDAA
 * CCA7  A7 5D  STAA
 * CCA9  86 CB  LDAA
 * CCAB  A7 5F  STAA
 * CCAD  86 00  LDAA
 * CCAF  A7 5E  STAA
 * CCB1  86 90  LDAA
 * CCB3  B7 30 61  STAA
 * CCB6  86 FF  LDAA
 * CCB8  B7 30 63  STAA
 * CCBB  86 00  LDAA
 * CCBD  B7 30 65  STAA
 * CCC0  39  RTS
 */
