/* BMHM $31 — $DAE2–$DBE2.
 * Range requests bypass shift shaping and cleanup. Preserve gear-indexed peak and ratio reads, timed shaping, and direction-selected saturation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_shift_retard_DAE2() {
LDAE2: if ((read8(0x00A4) & 0x17) == 0) goto LDAE9;
LDAE6: goto LDBE2;
LDAE9: A=clear8();
LDAEA: if ((read8(0x00A2) & 0x70) == 0) goto LDAF0;
LDAEE: goto LDB65;
LDAF0: if ((read8(0x0099) & 0x10) == 0x10) goto LDB65;
LDAF4: write8(0x00A4,nzv8(read8(0x00A4) & 0x7F));
LDAF7: if ((read8(0x0083) & 0x01) == 0) goto LDB04;
LDAFB: write8(0x00A4,nzv8(read8(0x00A4) | 0x08));
LDAFE: clear_memory8(0x015B);
LDB01: clear_memory8(0x015C);
LDB04: if ((read8(0x00A4) & 0x08) == 0) goto LDB65;
LDB08: if ((read8(0x0083) & 0x08) == 0x08) goto LDB65;
LDB0C: B=nzv8(read8(0x00D9));
LDB0E: B=asl8(B);
LDB0F: X=nzv16(0xDBE3);
LDB12: X=u16(X+B);
LDB13: X=nzv16(read16(X));
LDB15: B=nzv8(read8(0x01C0));
LDB18: A=nzv8(read8(0x0061));
LDB1A: sub8(A,0x40);
LDB1C: if (C || Z) goto LDB26;
LDB1E: A=nzv8(read8(0x0062));
LDB20: A=add8(A,0x10);
LDB22: if (!C) goto LDB26;
LDB24: A=nzv8(0xFF);
LDB26: call_resident(0xF4DE,0xDB29);
LDB29: sub8(A,read8(0x015B));
LDB2C: if (C) goto LDB31;
LDB2E: write8(0x015B,nzv8(A));
LDB31: B=nzv8(read8(0x00D9));
LDB33: sub8(B,0x01);
LDB35: if (Z) goto LDB3B;
LDB37: sub8(B,0x02);
LDB39: if (!Z) goto LDB84;
LDB3B: B=dec8(B);
LDB3C: B=asl8(B);
LDB3D: Y=nzv16(0xDBEB);
LDB41: Y=u16(Y+B);
LDB43: X=nzv16(read16(u16(Y+0x04)));
LDB46: A=nzv8(read8(0x00F9));
LDB48: sub8(A,read8(X));
LDB4A: if (C || Z) goto LDB69;
LDB4C: write8(0x00A4,nzv8(read8(0x00A4) | 0x80));
LDB4F: X=nzv16(read16(Y));
LDB52: B=nzv8(read8(X));
LDB54: push8(B);
LDB55: X=nzv16(read16(u16(Y+0x04)));
LDB58: B=sub8(B,read8(X));
LDB5A: A=clear8();
LDB5B: swap(D,X);
LDB5C: A=pull8();
LDB5D: A=sub8(A,read8(0x00F9));
LDB5F: if (!C) goto LDB67;
LDB61: A=clear8();
LDB62: goto LDBDF;
LDB65: goto LDBDB;
LDB67: goto LDBC2;
LDB69: X=nzv16(read16(u16(Y+0x0C)));
LDB6C: sub8(A,read8(X));
LDB6E: if (C || Z) goto LDBDB;
LDB70: X=nzv16(read16(u16(Y+0x08)));
LDB73: B=nzv8(read8(X));
LDB75: X=nzv16(read16(u16(Y+0x0C)));
LDB78: B=sub8(B,read8(X));
LDB7A: A=clear8();
LDB7B: push8(B);
LDB7C: push8(A);
LDB7D: A=nzv8(read8(0x00F9));
LDB7F: A=sub8(A,read8(X));
LDB81: X=pull16();
LDB82: goto LDBC2;
LDB84: A=nzv8(read8(0x015C));
LDB87: A=inc8(A);
LDB88: if (Z) goto LDBDB;
LDB8A: write8(0x015C,nzv8(A));
LDB8D: sub8(A,read8(0x70CF));
LDB90: if (!C) goto LDBAA;
LDB92: write8(0x00A4,nzv8(read8(0x00A4) | 0x80));
LDB95: B=nzv8(read8(0x70CF));
LDB98: B=sub8(B,read8(0x70CE));
LDB9B: A=clear8();
LDB9C: swap(D,X);
LDB9D: A=nzv8(read8(0x015C));
LDBA0: A=sub8(A,read8(0x70CE));
LDBA3: if (!C) goto LDBA8;
LDBA5: A=clear8();
LDBA6: goto LDBDF;
LDBA8: goto LDBC2;
LDBAA: sub8(A,read8(0x70D1));
LDBAD: if (!C) goto LDBDB;
LDBAF: B=nzv8(read8(0x70D1));
LDBB2: B=sub8(B,read8(0x70D0));
LDBB5: A=clear8();
LDBB6: swap(D,X);
LDBB7: A=nzv8(read8(0x70D1));
LDBBA: A=sub8(A,read8(0x015C));
LDBBD: if (!C) goto LDBC2;
LDBBF: A=clear8();
LDBC0: goto LDBDF;
LDBC2: B=clear8();
LDBC3: idiv();
LDBC4: swap(D,X);
LDBC5: test8(A);
LDBC6: if (Z) goto LDBD2;
LDBC8: A=clear8();
LDBC9: if ((read8(0x00A4) & 0x80) == 0x80) goto LDBDF;
LDBCD: A=nzv8(read8(0x015B));
LDBD0: goto LDBDF;
LDBD2: A=nzv8(read8(0x015B));
LDBD5: D=u16(A*B); C=bit(D,7);
LDBD6: D=add16(D,0x0080);
LDBD9: goto LDBDF;
LDBDB: write8(0x00A4,nzv8(read8(0x00A4) & 0xF7));
LDBDE: A=clear8();
LDBDF: write8(0x015A,nzv8(A));
LDBE2: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * DAE2  13 A4 17 03  BRCLR
 * DAE6  7E DB E2  JMP
 * DAE9  4F  CLRA
 * DAEA  13 A2 70 02  BRCLR
 * DAEE  20 75  BRA
 * DAF0  12 99 10 71  BRSET
 * DAF4  15 A4 80  BCLR
 * DAF7  13 83 01 09  BRCLR
 * DAFB  14 A4 08  BSET
 * DAFE  7F 01 5B  CLR
 * DB01  7F 01 5C  CLR
 * DB04  13 A4 08 5D  BRCLR
 * DB08  12 83 08 59  BRSET
 * DB0C  D6 D9  LDAB
 * DB0E  58  ASLB
 * DB0F  CE DB E3  LDX
 * DB12  3A  ABX
 * DB13  EE 00  LDX
 * DB15  F6 01 C0  LDAB
 * DB18  96 61  LDAA
 * DB1A  81 40  CMPA
 * DB1C  23 08  BLS
 * DB1E  96 62  LDAA
 * DB20  8B 10  ADDA
 * DB22  24 02  BCC
 * DB24  86 FF  LDAA
 * DB26  BD F4 DE  JSR
 * DB29  B1 01 5B  CMPA
 * DB2C  25 03  BCS
 * DB2E  B7 01 5B  STAA
 * DB31  D6 D9  LDAB
 * DB33  C1 01  CMPB
 * DB35  27 04  BEQ
 * DB37  C1 02  CMPB
 * DB39  26 49  BNE
 * DB3B  5A  DECB
 * DB3C  58  ASLB
 * DB3D  18 CE DB EB  LDY
 * DB41  18 3A  ABY
 * DB43  CD EE 04  LDX
 * DB46  96 F9  LDAA
 * DB48  A1 00  CMPA
 * DB4A  23 1D  BLS
 * DB4C  14 A4 80  BSET
 * DB4F  CD EE 00  LDX
 * DB52  E6 00  LDAB
 * DB54  37  PSHB
 * DB55  CD EE 04  LDX
 * DB58  E0 00  SUBB
 * DB5A  4F  CLRA
 * DB5B  8F  XGDX
 * DB5C  32  PULA
 * DB5D  90 F9  SUBA
 * DB5F  24 06  BCC
 * DB61  4F  CLRA
 * DB62  7E DB DF  JMP
 * DB65  20 74  BRA
 * DB67  20 59  BRA
 * DB69  CD EE 0C  LDX
 * DB6C  A1 00  CMPA
 * DB6E  23 6B  BLS
 * DB70  CD EE 08  LDX
 * DB73  E6 00  LDAB
 * DB75  CD EE 0C  LDX
 * DB78  E0 00  SUBB
 * DB7A  4F  CLRA
 * DB7B  37  PSHB
 * DB7C  36  PSHA
 * DB7D  96 F9  LDAA
 * DB7F  A0 00  SUBA
 * DB81  38  PULX
 * DB82  20 3E  BRA
 * DB84  B6 01 5C  LDAA
 * DB87  4C  INCA
 * DB88  27 51  BEQ
 * DB8A  B7 01 5C  STAA
 * DB8D  B1 70 CF  CMPA
 * DB90  24 18  BCC
 * DB92  14 A4 80  BSET
 * DB95  F6 70 CF  LDAB
 * DB98  F0 70 CE  SUBB
 * DB9B  4F  CLRA
 * DB9C  8F  XGDX
 * DB9D  B6 01 5C  LDAA
 * DBA0  B0 70 CE  SUBA
 * DBA3  24 03  BCC
 * DBA5  4F  CLRA
 * DBA6  20 37  BRA
 * DBA8  20 18  BRA
 * DBAA  B1 70 D1  CMPA
 * DBAD  24 2C  BCC
 * DBAF  F6 70 D1  LDAB
 * DBB2  F0 70 D0  SUBB
 * DBB5  4F  CLRA
 * DBB6  8F  XGDX
 * DBB7  B6 70 D1  LDAA
 * DBBA  B0 01 5C  SUBA
 * DBBD  24 03  BCC
 * DBBF  4F  CLRA
 * DBC0  20 1D  BRA
 * DBC2  5F  CLRB
 * DBC3  02  IDIV
 * DBC4  8F  XGDX
 * DBC5  4D  TSTA
 * DBC6  27 0A  BEQ
 * DBC8  4F  CLRA
 * DBC9  12 A4 80 12  BRSET
 * DBCD  B6 01 5B  LDAA
 * DBD0  20 0D  BRA
 * DBD2  B6 01 5B  LDAA
 * DBD5  3D  MUL
 * DBD6  C3 00 80  ADDD
 * DBD9  20 04  BRA
 * DBDB  15 A4 08  BCLR
 * DBDE  4F  CLRA
 * DBDF  B7 01 5A  STAA
 * DBE2  39  RTS
 */
