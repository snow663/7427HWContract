/* BMHM $31 — $AEA4–$B00F.
 * Sample switch and port state before decoding range. Preserve independent hold bits and the two protected capture transactions.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_input_aea4_AEA4() {
LAEA4: write8(0x0076,nzv8(read8(0x0076) & 0x7F));
LAEA7: A=nzv8(read8(0x3000));
LAEAA: nzv8(A & 0x40);
LAEAC: if (Z) goto LAEB1;
LAEAE: write8(0x0076,nzv8(read8(0x0076) | 0x80));
LAEB1: B=nzv8(read8(0x3002));
LAEB4: B=nzv8(~B); C=1;
LAEB5: B=nzv8(B & 0x0F);
LAEB7: A=nzv8(read8(0x3060));
LAEBA: A=nzv8(A ^ read8(0x3062));
LAEBD: A=nzv8(A & 0x03);
LAEBF: A=asl8(A);
LAEC0: A=asl8(A);
LAEC1: A=asl8(A);
LAEC2: A=asl8(A);
LAEC3: A=add8(A,B);
LAEC4: write8(0x009E,nzv8(A));
LAEC6: A=nzv8(read8(0x009C));
LAEC8: write8(0x009D,nzv8(A));
LAECA: write8(0x009C,nzv8(read8(0x009C) & 0xFB));
LAECD: if ((read8(0x003D) & 0x20) == 0) goto LAED4;
LAED1: write8(0x009C,nzv8(read8(0x009C) | 0x04));
LAED4: write8(0x009C,nzv8(read8(0x009C) & 0x7F));
LAED7: if ((read8(0x0050) & 0x10) == 0) goto LAEE2;
LAEDB: if ((read8(0x0086) & 0x80) == 0x80) goto LAEE2;
LAEDF: write8(0x009C,nzv8(read8(0x009C) | 0x80));
LAEE2: Y=nzv16(0x5D02);
LAEE6: B=nzv8(read8(0x004D));
LAEE8: A=nzv8(B);
LAEE9: A=nzv8(A ^ read8(0x009B));
LAEEB: write8(0x009B,nzv8(B));
LAEED: nzv8(A & 0x01);
LAEEF: if (Z) goto LAEF6;
LAEF1: if ((read8(u16(Y+0x01)) & 0x04) == 0x04) goto LAF00;
LAEF6: write8(0x009C,nzv8(read8(0x009C) & 0xFD));
LAEF9: nzv8(B & 0x01);
LAEFB: if (Z) goto LAF00;
LAEFD: write8(0x009C,nzv8(read8(0x009C) | 0x02));
LAF00: nzv8(A & 0x80);
LAF02: if (Z) goto LAF11;
LAF04: swap(D,X);
LAF05: A=nzv8(read8(0x5D2F));
LAF08: write8(0x01AB,nzv8(A));
LAF0B: swap(D,X);
LAF0C: if ((read8(u16(Y+0x01)) & 0x10) == 0x10) goto LAF1B;
LAF11: write8(0x009C,nzv8(read8(0x009C) | 0x20));
LAF14: nzv8(B & 0x80);
LAF16: if (Z) goto LAF1B;
LAF18: write8(0x009C,nzv8(read8(0x009C) & 0xDF));
LAF1B: test8(read8(0x01AB));
LAF1E: if (Z) goto LAF23;
LAF20: write8(0x01AB,dec8(read8(0x01AB)));
LAF23: nzv8(A & 0x1C);
LAF25: if (Z) goto LAF2C;
LAF27: if ((read8(u16(Y+0x01)) & 0x02) == 0x02) goto LAF49;
LAF2C: B=nzv8(B & 0x1C);
LAF2E: B=lsr8(B);
LAF2F: B=lsr8(B);
LAF30: X=nzv16(0xB010);
LAF33: X=u16(X+B);
LAF34: B=nzv8(read8(X));
LAF36: A=nzv8(read8(0x00A1));
LAF38: A=inc8(A);
LAF39: if (Z) goto LAF3D;
LAF3B: write8(0x00A1,nzv8(A));
LAF3D: A=nzv8(read8(0x00A2));
LAF3F: write8(0x00A3,nzv8(A));
LAF41: sub8(A,B);
LAF42: if (Z) goto LAF49;
LAF44: clear_memory8(0x00A1);
LAF47: write8(0x00A2,nzv8(B));
LAF49: B=nzv8(read8(0x0076));
LAF4B: A=nzv8(B);
LAF4C: A=nzv8(A ^ read8(0x0077));
LAF4E: write8(0x0077,nzv8(B));
LAF50: nzv8(A & 0x80);
LAF52: if (Z) goto LAF59;
LAF54: if ((read8(u16(Y+0x01)) & 0x08) == 0x08) goto LAF63;
LAF59: write8(0x009C,nzv8(read8(0x009C) | 0x40));
LAF5C: nzv8(B & 0x80);
LAF5E: if (Z) goto LAF63;
LAF60: write8(0x009C,nzv8(read8(0x009C) & 0xBF));
LAF63: D=nzv16(0x0078);
LAF66: X=nzv16(read16(0x005F));
LAF68: fdiv();
LAF69: swap(D,X);
LAF6A: sub16(D,0x0078);
LAF6E: if (!C && !Z) goto LAF72;
LAF70: A=clear8();
LAF71: B=clear8();
LAF72: write16(0x00B7,nzv16(D));
LAF74: I=1;
LAF75: X=nzv16(0x3000);
LAF78: B=nzv8(read8(0x3027));
LAF7B: Y=nzv16(read16(u16(X+0x10)));
LAF7E: sub8(B,read8(0x3027));
LAF81: if (Z) goto LAF87;
LAF83: Y=nzv16(read16(u16(X+0x10)));
LAF86: B=inc8(B);
LAF87: X=nzv16(0x00B9);
LAF8A: write8(u16(X+0x08),nzv8(B));
LAF8C: write16(u16(X+0x06),nzv16(Y));
LAF8F: cli_with_admission_rule();
LAF90: Y=nzv16(0x00B9);
LAF94: B=nzv8(read8(0x5D11));
LAF97: X=nzv16(read16(0x5D12));
LAF9A: call_resident(0xE58C,0xAF9D);
LAF9D: write16(0x00BD,nzv16(D));
LAF9F: X=nzv16(read16(0x00BD));
LAFA1: A=nzv8(read8(0x00D9));
LAFA3: sub8(A,0x03);
LAFA5: if (C) goto LAFAD;
LAFA7: swap(D,X);
LAFA8: D=lsrd(D);
LAFA9: X=nzv16(read16(0x5D15));
LAFAC: fdiv();
LAFAD: write16(0x00C4,nzv16(X));
LAFAF: X=nzv16(0x3FE0);
LAFB2: Y=nzv16(0x3FC2);
LAFB6: A=nzv8(0x10);
LAFB8: nzv8(A & read8(0x5D02));
LAFBB: if (Z) goto LAFC4;
LAFBD: X=nzv16(0x3FC6);
LAFC0: Y=nzv16(0x3FF8);
LAFC4: I=1;
LAFC5: D=nzv16(read16(X));
LAFC7: call_resident(0xF3ED,0xAFCA);
LAFCA: push16(Y);
LAFCC: Y=nzv16(read16(Y));
LAFCF: call_resident(0xF3ED,0xAFD2);
LAFD2: sub16(D,read16(X));
LAFD5: if (Z) goto LAFE2;
LAFD7: call_resident(0xF3ED,0xAFDA);
LAFDA: Y=pull16();
LAFDC: Y=nzv16(read16(Y));
LAFDF: B=inc8(B);
LAFE0: goto LAFE4;
LAFE2: SP=u16(SP+1);
LAFE3: SP=u16(SP+1);
LAFE4: X=nzv16(0x00C8);
LAFE7: write8(u16(X+0x08),nzv8(B));
LAFE9: write16(u16(X+0x06),nzv16(Y));
LAFEC: cli_with_admission_rule();
LAFED: Y=nzv16(0x00C8);
LAFF1: X=nzv16(read16(0x5D19));
LAFF4: B=nzv8(read8(0x5D18));
LAFF7: call_resident(0xE58C,0xAFFA);
LAFFA: if ((read8(0x009C) & 0x20) == 0) goto LB00D;
LAFFE: X=nzv16(read16(0x5D1C));
LB001: call_resident(0xF5A2,0xB004);
LB004: D=asld(D);
LB005: if (C) goto LB00A;
LB007: D=asld(D);
LB008: if (!C) goto LB00D;
LB00A: D=nzv16(0xFFFF);
LB00D: write16(0x00CC,nzv16(D));
LB00F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * AEA4  15 76 80  BCLR
 * AEA7  B6 30 00  LDAA
 * AEAA  85 40  BITA
 * AEAC  27 03  BEQ
 * AEAE  14 76 80  BSET
 * AEB1  F6 30 02  LDAB
 * AEB4  53  COMB
 * AEB5  C4 0F  ANDB
 * AEB7  B6 30 60  LDAA
 * AEBA  B8 30 62  EORA
 * AEBD  84 03  ANDA
 * AEBF  48  ASLA
 * AEC0  48  ASLA
 * AEC1  48  ASLA
 * AEC2  48  ASLA
 * AEC3  1B  ABA
 * AEC4  97 9E  STAA
 * AEC6  96 9C  LDAA
 * AEC8  97 9D  STAA
 * AECA  15 9C 04  BCLR
 * AECD  13 3D 20 03  BRCLR
 * AED1  14 9C 04  BSET
 * AED4  15 9C 80  BCLR
 * AED7  13 50 10 07  BRCLR
 * AEDB  12 86 80 03  BRSET
 * AEDF  14 9C 80  BSET
 * AEE2  18 CE 5D 02  LDY
 * AEE6  D6 4D  LDAB
 * AEE8  17  TBA
 * AEE9  98 9B  EORA
 * AEEB  D7 9B  STAB
 * AEED  85 01  BITA
 * AEEF  27 05  BEQ
 * AEF1  18 1E 01 04 0A  BRSET
 * AEF6  15 9C 02  BCLR
 * AEF9  C5 01  BITB
 * AEFB  27 03  BEQ
 * AEFD  14 9C 02  BSET
 * AF00  85 80  BITA
 * AF02  27 0D  BEQ
 * AF04  8F  XGDX
 * AF05  B6 5D 2F  LDAA
 * AF08  B7 01 AB  STAA
 * AF0B  8F  XGDX
 * AF0C  18 1E 01 10 0A  BRSET
 * AF11  14 9C 20  BSET
 * AF14  C5 80  BITB
 * AF16  27 03  BEQ
 * AF18  15 9C 20  BCLR
 * AF1B  7D 01 AB  TST
 * AF1E  27 03  BEQ
 * AF20  7A 01 AB  DEC
 * AF23  85 1C  BITA
 * AF25  27 05  BEQ
 * AF27  18 1E 01 02 1D  BRSET
 * AF2C  C4 1C  ANDB
 * AF2E  54  LSRB
 * AF2F  54  LSRB
 * AF30  CE B0 10  LDX
 * AF33  3A  ABX
 * AF34  E6 00  LDAB
 * AF36  96 A1  LDAA
 * AF38  4C  INCA
 * AF39  27 02  BEQ
 * AF3B  97 A1  STAA
 * AF3D  96 A2  LDAA
 * AF3F  97 A3  STAA
 * AF41  11  CBA
 * AF42  27 05  BEQ
 * AF44  7F 00 A1  CLR
 * AF47  D7 A2  STAB
 * AF49  D6 76  LDAB
 * AF4B  17  TBA
 * AF4C  98 77  EORA
 * AF4E  D7 77  STAB
 * AF50  85 80  BITA
 * AF52  27 05  BEQ
 * AF54  18 1E 01 08 0A  BRSET
 * AF59  14 9C 40  BSET
 * AF5C  C5 80  BITB
 * AF5E  27 03  BEQ
 * AF60  15 9C 40  BCLR
 * AF63  CC 00 78  LDD
 * AF66  DE 5F  LDX
 * AF68  03  FDIV
 * AF69  8F  XGDX
 * AF6A  1A 83 00 78  CPD
 * AF6E  22 02  BHI
 * AF70  4F  CLRA
 * AF71  5F  CLRB
 * AF72  DD B7  STD
 * AF74  0F  SEI
 * AF75  CE 30 00  LDX
 * AF78  F6 30 27  LDAB
 * AF7B  1A EE 10  LDY
 * AF7E  F1 30 27  CMPB
 * AF81  27 04  BEQ
 * AF83  1A EE 10  LDY
 * AF86  5C  INCB
 * AF87  CE 00 B9  LDX
 * AF8A  E7 08  STAB
 * AF8C  1A EF 06  STY
 * AF8F  0E  CLI
 * AF90  18 CE 00 B9  LDY
 * AF94  F6 5D 11  LDAB
 * AF97  FE 5D 12  LDX
 * AF9A  BD E5 8C  JSR
 * AF9D  DD BD  STD
 * AF9F  DE BD  LDX
 * AFA1  96 D9  LDAA
 * AFA3  81 03  CMPA
 * AFA5  25 06  BCS
 * AFA7  8F  XGDX
 * AFA8  04  LSRD
 * AFA9  FE 5D 15  LDX
 * AFAC  03  FDIV
 * AFAD  DF C4  STX
 * AFAF  CE 3F E0  LDX
 * AFB2  18 CE 3F C2  LDY
 * AFB6  86 10  LDAA
 * AFB8  B5 5D 02  BITA
 * AFBB  27 07  BEQ
 * AFBD  CE 3F C6  LDX
 * AFC0  18 CE 3F F8  LDY
 * AFC4  0F  SEI
 * AFC5  EC 00  LDD
 * AFC7  BD F3 ED  JSR
 * AFCA  18 3C  PSHY
 * AFCC  18 EE 00  LDY
 * AFCF  BD F3 ED  JSR
 * AFD2  1A A3 00  CPD
 * AFD5  27 0B  BEQ
 * AFD7  BD F3 ED  JSR
 * AFDA  18 38  PULY
 * AFDC  18 EE 00  LDY
 * AFDF  5C  INCB
 * AFE0  20 02  BRA
 * AFE2  31  INS
 * AFE3  31  INS
 * AFE4  CE 00 C8  LDX
 * AFE7  E7 08  STAB
 * AFE9  1A EF 06  STY
 * AFEC  0E  CLI
 * AFED  18 CE 00 C8  LDY
 * AFF1  FE 5D 19  LDX
 * AFF4  F6 5D 18  LDAB
 * AFF7  BD E5 8C  JSR
 * AFFA  13 9C 20 0F  BRCLR
 * AFFE  FE 5D 1C  LDX
 * B001  BD F5 A2  JSR
 * B004  05  ASLD
 * B005  25 03  BCS
 * B007  05  ASLD
 * B008  24 03  BCC
 * B00A  CC FF FF  LDD
 * B00D  DD CC  STD
 * B00F  39  RTS
 */
