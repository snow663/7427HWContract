/* BMHM $31 — $EC79–$ECCB.
 * Use temperature-dependent entering and retained-fault battery thresholds.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_battery_compensated_EC79() {
LEC79: if ((read8(0x003B) & 0x04) == 0x04) goto LECCB;
LEC7D: X=nzv16(0x5B00);
LEC80: if ((read8(u16(X+0x07)) & 0x80) == 0) goto LECC7;
LEC84: D=nzv16(read16(0x01AC));
LEC87: sub16(D,read16(0x5B9B));
LEC8B: if (C) goto LECC7;
LEC8D: if ((read8(0x001D) & 0x80) == 0x80) goto LEC9C;
LEC91: B=nzv8(read8(u16(X+0x97)));
LEC93: B=sub8(B,read8(u16(X+0x96)));
LEC95: A=nzv8(read8(0x00B5));
LEC97: D=u16(A*B); C=bit(D,7);
LEC98: A=add8(A,read8(u16(X+0x96)),C);
LEC9A: goto LECA5;
LEC9C: B=nzv8(read8(u16(X+0x99)));
LEC9E: B=sub8(B,read8(u16(X+0x98)));
LECA0: A=nzv8(read8(0x00B5));
LECA2: D=u16(A*B); C=bit(D,7);
LECA3: A=add8(A,read8(u16(X+0x98)),C);
LECA5: B=nzv8(A);
LECA6: A=nzv8(read8(0x0178));
LECA9: sub8(B,read8(0x00A7));
LECAB: if (!C && !Z) goto LECBB;
LECAD: if ((read8(0x001D) & 0x80) == 0) goto LECC7;
LECB1: A=inc8(A);
LECB2: sub8(A,read8(u16(X+0x9A)));
LECB4: if (C) goto LECC8;
LECB6: write8(0x001D,nzv8(read8(0x001D) & 0x7F));
LECB9: goto LECC7;
LECBB: if ((read8(0x001D) & 0x80) == 0x80) goto LECC7;
LECBF: A=inc8(A);
LECC0: sub8(A,read8(u16(X+0x9A)));
LECC2: if (C) goto LECC8;
LECC4: write8(0x001D,nzv8(read8(0x001D) | 0x80));
LECC7: A=clear8();
LECC8: write8(0x0178,nzv8(A));
LECCB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EC79  12 3B 04 4E  BRSET
 * EC7D  CE 5B 00  LDX
 * EC80  1F 07 80 43  BRCLR
 * EC84  FC 01 AC  LDD
 * EC87  1A B3 5B 9B  CPD
 * EC8B  25 3A  BCS
 * EC8D  12 1D 80 0B  BRSET
 * EC91  E6 97  LDAB
 * EC93  E0 96  SUBB
 * EC95  96 B5  LDAA
 * EC97  3D  MUL
 * EC98  A9 96  ADCA
 * EC9A  20 09  BRA
 * EC9C  E6 99  LDAB
 * EC9E  E0 98  SUBB
 * ECA0  96 B5  LDAA
 * ECA2  3D  MUL
 * ECA3  A9 98  ADCA
 * ECA5  16  TAB
 * ECA6  B6 01 78  LDAA
 * ECA9  D1 A7  CMPB
 * ECAB  22 0E  BHI
 * ECAD  13 1D 80 16  BRCLR
 * ECB1  4C  INCA
 * ECB2  A1 9A  CMPA
 * ECB4  25 12  BCS
 * ECB6  15 1D 80  BCLR
 * ECB9  20 0C  BRA
 * ECBB  12 1D 80 08  BRSET
 * ECBF  4C  INCA
 * ECC0  A1 9A  CMPA
 * ECC2  25 04  BCS
 * ECC4  14 1D 80  BSET
 * ECC7  4F  CLRA
 * ECC8  B7 01 78  STAA
 * ECCB  39  RTS
 */
