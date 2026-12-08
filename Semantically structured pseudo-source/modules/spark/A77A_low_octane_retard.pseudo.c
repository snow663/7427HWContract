/* BMHM $31 — A77A..A78F;10 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/low_octane_retard.c
 * Finding: F4C1 preserves input B (RPM factor). Two successive MUL/ADCA roundings with fresh activity020A in between, not combined product.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state low_octane_retard_A77A() {
    B=nzv8(read8(0x0841)); A=nzv8(read8(0x01C0)); X=nzv16(0x45C7); // A77A..A780
    call_resident(0xF4C1,0xA786); D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // A783..A787
    B=nzv8(read8(0x020A)); D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // A789..A78D
    write8(0x020B,nzv8(A)); transfer(0xA792); // A78F
}

/* Exact reviewed PC/byte anchors:
 * A77A  F6 08 41  LDAB
 * A77D  B6 01 C0  LDAA
 * A780  CE 45 C7  LDX
 * A783  BD F4 C1  JSR
 * A786  3D  MUL
 * A787  89 00  ADCA
 * A789  F6 02 0A  LDAB
 * A78C  3D  MUL
 * A78D  89 00  ADCA
 * A78F  B7 02 0B  STAA
 */
