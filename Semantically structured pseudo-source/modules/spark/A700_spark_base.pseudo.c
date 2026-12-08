/* BMHM $31 — A700..A72A;17 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_base.c
 * Finding: Shift old load history before fresh load sample for table. Retained 0050.6 selects idle table before current idle modifier. Low RPM coordinate <=40 hex uses 0061; otherwise fresh0062+10 hex saturates.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_base_A700() {
    B=nzv8(read8(0x01C1)); write8(0x01C2,nzv8(B)); // A700/A703
    B=nzv8(read8(0x01C0)); write8(0x01C1,nzv8(B)); // A706/A709
    X=nzv16(0x4166); if (read8(0x0050)&0x40) X=nzv16(0x428A); // A70C..A713
    B=nzv8(read8(0x01C0)); A=nzv8(read8(0x0061)); (void)sub8(A,0x40); // A716..A71B
    if (!C&&!Z) { A=nzv8(read8(0x0062)); A=add8(A,0x10,0); if (C) A=nzv8(0xFF); } // A71D..A725
    call_resident(0xF4DE,0xA72A); write8(0x01F8,nzv8(A)); transfer(0xA72D); // A727/A72A
}

/* Exact reviewed PC/byte anchors:
 * A700  F6 01 C1  LDAB
 * A703  F7 01 C2  STAB
 * A706  F6 01 C0  LDAB
 * A709  F7 01 C1  STAB
 * A70C  CE 41 66  LDX
 * A70F  13 50 40 03  BRCLR
 * A713  CE 42 8A  LDX
 * A716  F6 01 C0  LDAB
 * A719  96 61  LDAA
 * A71B  81 40  CMPA
 * A71D  23 08  BLS
 * A71F  96 62  LDAA
 * A721  8B 10  ADDA
 * A723  24 02  BCC
 * A725  86 FF  LDAA
 * A727  BD F4 DE  JSR
 * A72A  B7 01 F8  STAA
 */
