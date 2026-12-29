/* BMHM $31 — $BD7A–$BE17.
 * Use the gear-3 timing paths and shared signed word rate updates, including the literal saturating operations.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_shape_timed_BD7A() {
LBD7A: X=nzv16(0x6864);
LBD7D: A=nzv8(read8(0x00B2));
LBD7F: call_resident(0xF4C1,0xBD82);
LBD82: sub8(A,read8(0x013C));
LBD85: if (C) goto LBD91;
LBD87: A=nzv8(read8(0x00DB));
LBD89: write8(0x013C,nzv8(A));
LBD8C: A=clear8();
LBD8D: B=clear8();
LBD8E: transfer(0xBE33);
LBD91: X=nzv16(0x6787);
LBD94: A=nzv8(read8(0x00B2));
LBD96: call_resident(0xF4C1,0xBD99);
LBD99: A=add8(A,read8(0x013C));
LBD9C: if (!C) goto LBDA0;
LBD9E: A=nzv8(0xFF);
LBDA0: sub8(A,read8(0x00DB));
LBDA2: if (C) goto LBDE2;
LBDA4: if ((read8(0x008F) & 0x01) == 0x01) goto LBDBE;
LBDA8: X=nzv16(0xBE55);
LBDAB: B=nzv8(0x04);
LBDAD: X=u16(X+B);
LBDAE: X=nzv16(read16(X));
LBDB0: A=nzv8(read8(0x00B2));
LBDB2: call_resident(0xF4C1,0xBDB5);
LBDB5: A=sub8(A,0x80);
LBDB7: B=clear8();
LBDB8: write16(0x013E,nzv16(D));
LBDBB: write8(0x008F,nzv8(read8(0x008F) | 0x01));
LBDBE: X=nzv16(0xBE3D);
LBDC1: B=nzv8(0x04);
LBDC3: X=u16(X+B);
LBDC4: X=nzv16(read16(X));
LBDC6: A=nzv8(read8(0x00B2));
LBDC8: call_resident(0xF4C1,0xBDCB);
LBDCB: B=nzv8(A);
LBDCC: A=clear8();
LBDCD: B=sub8(B,0x80);
LBDCF: A=sub8_with_borrow(A,0x00,C);
LBDD1: D=asld(D);
LBDD2: D=asld(D);
LBDD3: D=asld(D);
LBDD4: D=add16(D,read16(0x013E));
LBDD7: if (!V) goto LBDE0;
LBDD9: D=nzv16(0x7FFF);
LBDDC: B=add8(B,0x00,C);
LBDDE: A=add8(A,0x00,C);
LBDE0: transfer(0xBE33);
LBDE2: X=nzv16(0xBE49);
LBDE5: B=nzv8(0x04);
LBDE7: X=u16(X+B);
LBDE8: X=nzv16(read16(X));
LBDEA: A=nzv8(read8(0x00B2));
LBDEC: call_resident(0xF4C1,0xBDEF);
LBDEF: sub8(A,read8(0x013D));
LBDF2: if (C) transfer(0xBE19);
LBDF4: write8(0x013D,inc8(read8(0x013D)));
LBDF7: X=nzv16(0xBE43);
LBDFA: X=u16(X+B);
LBDFB: X=nzv16(read16(X));
LBDFD: A=nzv8(read8(0x00B2));
LBDFF: call_resident(0xF4C1,0xBE02);
LBE02: B=nzv8(A);
LBE03: A=clear8();
LBE04: B=sub8(B,0x80);
LBE06: A=sub8_with_borrow(A,0x00,C);
LBE08: D=asld(D);
LBE09: D=asld(D);
LBE0A: D=asld(D);
LBE0B: D=add16(D,read16(0x013E));
LBE0E: if (!V) goto LBE17;
LBE10: D=nzv16(0x7FFF);
LBE13: B=add8(B,0x00,C);
LBE15: A=add8(A,0x00,C);
LBE17: transfer(0xBE33);
}

/* Exact reviewed PC/byte anchors:
 * BD7A  CE 68 64  LDX
 * BD7D  96 B2  LDAA
 * BD7F  BD F4 C1  JSR
 * BD82  B1 01 3C  CMPA
 * BD85  25 0A  BCS
 * BD87  96 DB  LDAA
 * BD89  B7 01 3C  STAA
 * BD8C  4F  CLRA
 * BD8D  5F  CLRB
 * BD8E  7E BE 33  JMP
 * BD91  CE 67 87  LDX
 * BD94  96 B2  LDAA
 * BD96  BD F4 C1  JSR
 * BD99  BB 01 3C  ADDA
 * BD9C  24 02  BCC
 * BD9E  86 FF  LDAA
 * BDA0  91 DB  CMPA
 * BDA2  25 3E  BCS
 * BDA4  12 8F 01 16  BRSET
 * BDA8  CE BE 55  LDX
 * BDAB  C6 04  LDAB
 * BDAD  3A  ABX
 * BDAE  EE 00  LDX
 * BDB0  96 B2  LDAA
 * BDB2  BD F4 C1  JSR
 * BDB5  80 80  SUBA
 * BDB7  5F  CLRB
 * BDB8  FD 01 3E  STD
 * BDBB  14 8F 01  BSET
 * BDBE  CE BE 3D  LDX
 * BDC1  C6 04  LDAB
 * BDC3  3A  ABX
 * BDC4  EE 00  LDX
 * BDC6  96 B2  LDAA
 * BDC8  BD F4 C1  JSR
 * BDCB  16  TAB
 * BDCC  4F  CLRA
 * BDCD  C0 80  SUBB
 * BDCF  82 00  SBCA
 * BDD1  05  ASLD
 * BDD2  05  ASLD
 * BDD3  05  ASLD
 * BDD4  F3 01 3E  ADDD
 * BDD7  28 07  BVC
 * BDD9  CC 7F FF  LDD
 * BDDC  C9 00  ADCB
 * BDDE  89 00  ADCA
 * BDE0  20 51  BRA
 * BDE2  CE BE 49  LDX
 * BDE5  C6 04  LDAB
 * BDE7  3A  ABX
 * BDE8  EE 00  LDX
 * BDEA  96 B2  LDAA
 * BDEC  BD F4 C1  JSR
 * BDEF  B1 01 3D  CMPA
 * BDF2  25 25  BCS
 * BDF4  7C 01 3D  INC
 * BDF7  CE BE 43  LDX
 * BDFA  3A  ABX
 * BDFB  EE 00  LDX
 * BDFD  96 B2  LDAA
 * BDFF  BD F4 C1  JSR
 * BE02  16  TAB
 * BE03  4F  CLRA
 * BE04  C0 80  SUBB
 * BE06  82 00  SBCA
 * BE08  05  ASLD
 * BE09  05  ASLD
 * BE0A  05  ASLD
 * BE0B  F3 01 3E  ADDD
 * BE0E  28 07  BVC
 * BE10  CC 7F FF  LDD
 * BE13  C9 00  ADCB
 * BE15  89 00  ADCA
 * BE17  20 1A  BRA
 */
