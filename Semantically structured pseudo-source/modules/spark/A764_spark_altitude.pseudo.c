/* BMHM $31 — A764..A777;8 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_altitude.c
 * Finding: Disabled altitude retains previous 01FB. Enabled path samples barometer and vacuum, then literal lookup and store.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_altitude_A764() {
    A=nzv8(read8(0x400D)); (void)nzv8(A&4); // A764/A767
    if (!Z) { A=nzv8(read8(0x01CC)); B=nzv8(read8(0x01C9)); X=nzv16(0x44D5);
        call_resident(0xF4DE,0xA777); write8(0x01FB,nzv8(A)); } // A769..A777
    transfer(0xA77A);
}

/* Exact reviewed PC/byte anchors:
 * A764  B6 40 0D  LDAA
 * A767  85 04  BITA
 * A769  27 0F  BEQ
 * A76B  B6 01 CC  LDAA
 * A76E  F6 01 C9  LDAB
 * A771  CE 44 D5  LDX
 * A774  BD F4 DE  JSR
 * A777  B7 01 FB  STAA
 */
