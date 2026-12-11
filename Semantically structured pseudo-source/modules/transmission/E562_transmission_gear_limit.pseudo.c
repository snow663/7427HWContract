/* BMHM $31 — $E562–$E57B.
 * Select the range table row, substituting six for zero range bits, and return the smaller gear.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_gear_limit_E562() {
LE562: B=nzv8(read8(0x00A2));
LE564: B=nzv8(B & 0x07);
LE566: if (!Z) goto LE56A;
LE568: B=nzv8(0x06);
LE56A: B=lsr8(B);
LE56B: push8(A);
LE56C: A=nzv8(0x04);
LE56E: D=u16(A*B); C=bit(D,7);
LE56F: X=nzv16(0xE57C);
LE572: X=u16(X+B);
LE573: B=pull8();
LE574: X=u16(X+B);
LE575: A=nzv8(read8(X));
LE577: sub8(A,B);
LE578: if (C || Z) goto LE57B;
LE57A: A=nzv8(B);
LE57B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E562  D6 A2  LDAB
 * E564  C4 07  ANDB
 * E566  26 02  BNE
 * E568  C6 06  LDAB
 * E56A  54  LSRB
 * E56B  36  PSHA
 * E56C  86 04  LDAA
 * E56E  3D  MUL
 * E56F  CE E5 7C  LDX
 * E572  3A  ABX
 * E573  33  PULB
 * E574  3A  ABX
 * E575  A6 00  LDAA
 * E577  11  CBA
 * E578  23 01  BLS
 * E57A  17  TBA
 * E57B  39  RTS
 */
