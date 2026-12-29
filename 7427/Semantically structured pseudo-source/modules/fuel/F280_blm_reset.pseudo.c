/* BMHM $31 — F280..F28D;7 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/fuel/blm_reset.c
 * Finding: Legacy count and value correct; restore literal inclusive range 02B3..02C7, X exit 02C8, A=80, final compare flags and RTS.
 * Open scope: RAM owner binding and asynchronous interrupt interleavings
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state blm_reset_F280()
{
    X=nzv16(0x02B3); A=nzv8(0x80); // F280/F283
    do {
        write8(X,nzv8(A)); X=inc16_z(X); (void)sub16(X,0x02C7); // F285/F287/F288
    } while (C||Z); // F28B
    PC=pull16(); transfer(PC); // F28D
}

/* Exact reviewed PC/byte anchors:
 * F280  CE 02 B3  LDX
 * F283  86 80  LDAA
 * F285  A7 00  STAA
 * F287  08  INX
 * F288  8C 02 C7  CPX
 * F28B  23 F8  BLS
 * F28D  39  RTS
 */
