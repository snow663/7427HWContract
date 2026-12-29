/* BMHM $31 — $BD09–$BD77.
 * Use the two ratio boundaries in gears 1/2, seed once and use separate timed rate paths.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_shape_ratio_BD09() {
LBD09: sub8(B,0x02);
LBD0B: if (!C) transfer(0xBD7A);
LBD0D: X=nzv16(0x5F19);
LBD10: X=u16(X+B);
LBD11: X=u16(X+B);
LBD12: X=nzv16(read16(X));
LBD14: sub16(X,read16(0x00F9));
LBD16: if (!C && !Z) goto LBD1E;
LBD18: D=nzv16(0x0000);
LBD1B: transfer(0xBE33);
LBD1E: if ((read8(0x0091) & 0x10) == 0x10) goto LBD71;
LBD22: if ((read8(0x008F) & 0x01) == 0x01) goto LBD3B;
LBD26: X=nzv16(0xBE55);
LBD29: X=u16(X+B);
LBD2A: X=u16(X+B);
LBD2B: X=nzv16(read16(X));
LBD2D: A=nzv8(read8(0x00B2));
LBD2F: call_resident(0xF4C1,0xBD32);
LBD32: A=sub8(A,0x80);
LBD34: B=clear8();
LBD35: write16(0x013E,nzv16(D));
LBD38: write8(0x008F,nzv8(read8(0x008F) | 0x01));
LBD3B: X=nzv16(0xBE37);
LBD3E: B=nzv8(read8(0x00D9));
LBD40: B=dec8(B);
LBD41: B=asl8(B);
LBD42: X=u16(X+B);
LBD43: X=nzv16(read16(X));
LBD45: A=nzv8(read8(0x00B2));
LBD47: call_resident(0xF4C1,0xBD4A);
LBD4A: sub8(A,read8(0x00F9));
LBD4C: if (!C) goto LBD54;
LBD4E: X=nzv16(0xBE3D);
LBD51: transfer(0xBDFA);
LBD54: X=nzv16(0x5F1D);
LBD57: X=u16(X+B);
LBD58: X=nzv16(read16(X));
LBD5A: sub16(X,read16(0x00F9));
LBD5C: if (C) goto LBD74;
LBD5E: write8(0x013D,inc8(read8(0x013D)));
LBD61: X=nzv16(0xBE49);
LBD64: X=u16(X+B);
LBD65: X=nzv16(read16(X));
LBD67: A=nzv8(read8(0x00B2));
LBD69: call_resident(0xF4C1,0xBD6C);
LBD6C: sub8(A,read8(0x013D));
LBD6F: if (!C) goto LBD74;
LBD71: transfer(0xBE19);
LBD74: X=nzv16(0xBE43);
LBD77: transfer(0xBDFA);
}

/* Exact reviewed PC/byte anchors:
 * BD09  C1 02  CMPB
 * BD0B  24 6D  BCC
 * BD0D  CE 5F 19  LDX
 * BD10  3A  ABX
 * BD11  3A  ABX
 * BD12  EE 00  LDX
 * BD14  9C F9  CPX
 * BD16  22 06  BHI
 * BD18  CC 00 00  LDD
 * BD1B  7E BE 33  JMP
 * BD1E  12 91 10 4F  BRSET
 * BD22  12 8F 01 15  BRSET
 * BD26  CE BE 55  LDX
 * BD29  3A  ABX
 * BD2A  3A  ABX
 * BD2B  EE 00  LDX
 * BD2D  96 B2  LDAA
 * BD2F  BD F4 C1  JSR
 * BD32  80 80  SUBA
 * BD34  5F  CLRB
 * BD35  FD 01 3E  STD
 * BD38  14 8F 01  BSET
 * BD3B  CE BE 37  LDX
 * BD3E  D6 D9  LDAB
 * BD40  5A  DECB
 * BD41  58  ASLB
 * BD42  3A  ABX
 * BD43  EE 00  LDX
 * BD45  96 B2  LDAA
 * BD47  BD F4 C1  JSR
 * BD4A  91 F9  CMPA
 * BD4C  24 06  BCC
 * BD4E  CE BE 3D  LDX
 * BD51  7E BD FA  JMP
 * BD54  CE 5F 1D  LDX
 * BD57  3A  ABX
 * BD58  EE 00  LDX
 * BD5A  9C F9  CPX
 * BD5C  25 16  BCS
 * BD5E  7C 01 3D  INC
 * BD61  CE BE 49  LDX
 * BD64  3A  ABX
 * BD65  EE 00  LDX
 * BD67  96 B2  LDAA
 * BD69  BD F4 C1  JSR
 * BD6C  B1 01 3D  CMPA
 * BD6F  24 03  BCC
 * BD71  7E BE 19  JMP
 * BD74  CE BE 43  LDX
 * BD77  7E BD FA  JMP
 */
