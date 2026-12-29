/* BMHM $31 — $B367–$B4B1.
 * Preserve event snapshots, the saturating observation age, ratio accumulation, and completion order through adaptation and long-shift diagnosis.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_observation_B367() {
LB367: B=nzv8(read8(0x00DB));
LB369: B=inc8(B);
LB36A: if (Z) goto LB36E;
LB36C: write8(0x00DB,nzv8(B));
LB36E: if ((read8(0x0083) & 0x11) == 0x11) goto LB378;
LB372: if ((read8(0x0083) & 0x0A) == 0x0A) goto LB378;
LB376: goto LB37E;
LB378: write8(0x0083,nzv8(read8(0x0083) & 0xED));
LB37B: write8(0x0085,nzv8(read8(0x0085) & 0xFD));
LB37E: if ((read8(0x0085) & 0x02) == 0x02) goto LB3D5;
LB382: if ((read8(0x0083) & 0x09) == 0) goto LB3E0;
LB386: write8(0x0085,nzv8(read8(0x0085) | 0x02));
LB389: write8(0x0085,nzv8(read8(0x0085) & 0xEF));
LB38C: write8(0x0085,nzv8(read8(0x0085) & 0x7F));
LB38F: write8(0x0083,nzv8(read8(0x0083) & 0xED));
LB392: if ((read8(0x0083) & 0x01) == 0) goto LB399;
LB396: write8(0x0083,nzv8(read8(0x0083) | 0x02));
LB399: if ((read8(0x0083) & 0x08) == 0) goto LB3A0;
LB39D: write8(0x0083,nzv8(read8(0x0083) | 0x10));
LB3A0: write8(0x008E,nzv8(read8(0x008E) & 0xF7));
LB3A3: A=nzv8(read8(0x00A1));
LB3A5: if (!Z) goto LB3AA;
LB3A7: write8(0x008E,nzv8(read8(0x008E) | 0x08));
LB3AA: A=nzv8(read8(0x00DB));
LB3AC: write8(0x0188,nzv8(A));
LB3AF: A=clear8();
LB3B0: B=clear8();
LB3B1: write8(0x00DA,nzv8(A));
LB3B3: write8(0x00DB,nzv8(A));
LB3B5: write16(0x019A,nzv16(D));
LB3B8: A=nzv8(0x7F);
LB3BA: write8(0x00DF,nzv8(A));
LB3BC: write8(0x00E0,nzv8(A));
LB3BE: A=clear8();
LB3BF: B=nzv8(read8(0x00A0));
LB3C1: B=nzv8(B ^ read8(0x009F));
LB3C3: B=nzv8(B & 0x07);
LB3C5: if (Z) goto LB3C9;
LB3C7: A=nzv8(0x01);
LB3C9: write8(0x0090,nzv8(A));
LB3CB: A=clear8();
LB3CC: write8(0x0091,nzv8(A));
LB3CE: write8(0x0092,nzv8(A));
LB3D0: A=nzv8(read8(0x00B2));
LB3D2: write8(0x0195,nzv8(A));
LB3D5: if ((read8(0x0083) & 0x01) == 0x01) goto LB3E0;
LB3D9: if ((read8(0x0083) & 0x08) == 0x08) goto LB3E0;
LB3DD: write8(0x0085,nzv8(read8(0x0085) & 0xFD));
LB3E0: B=nzv8(read8(0x00D9));
LB3E2: if ((read8(0x0083) & 0x10) == 0x10) goto LB3E7;
LB3E6: B=dec8(B);
LB3E7: if ((read8(0x0085) & 0x80) == 0) goto LB3EE;
LB3EB: goto LB4B1;
LB3EE: A=nzv8(read8(0x00DB));
LB3F0: A=sub8(A,read8(0x00DA));
LB3F2: write8(0x00DC,nzv8(A));
LB3F4: X=nzv16(0x68A9);
LB3F7: X=u16(X+B);
LB3F8: X=u16(X+B);
LB3F9: D=nzv16(read16(0x00F9));
LB3FB: test8(read8(0x00D9));
LB3FE: if (Z) goto LB404;
LB400: if ((read8(0x0083) & 0x10) == 0) goto LB407;
LB404: goto LB49C;
LB407: if ((read8(0x009A) & 0x02) == 0) goto LB417;
LB40B: write8(0x0091,nzv8(read8(0x0091) | 0x10));
LB40E: write8(0x009A,nzv8(read8(0x009A) | 0x10));
LB411: call_resident(0xB4B2,0xB414);
LB414: goto LB454;
LB417: sub16(D,read16(X));
LB41A: if (C) goto LB433;
LB41C: A=clear8();
LB41D: B=clear8();
LB41E: write16(0x019A,nzv16(D));
LB421: write8(0x0085,nzv8(read8(0x0085) & 0xEF));
LB424: A=nzv8(read8(0x00DB));
LB426: write8(0x00DA,nzv8(A));
LB428: X=nzv16(0x0189);
LB42B: B=nzv8(read8(0x00D9));
LB42D: B=dec8(B);
LB42E: X=u16(X+B);
LB42F: write8(X,nzv8(A));
LB431: goto LB44C;
LB433: D=sub16(D,read16(u16(X+0x06)));
LB435: if (C) goto LB454;
LB437: D=nzv16(read16(0x00F9));
LB439: D=lsrd(D);
LB43A: D=lsrd(D);
LB43B: D=lsrd(D);
LB43C: D=lsrd(D);
LB43D: D=lsrd(D);
LB43E: D=add16(D,read16(0x019A));
LB441: if (!C) goto LB446;
LB443: D=nzv16(0xFFFF);
LB446: write16(0x019A,nzv16(D));
LB449: write8(0x0085,nzv8(read8(0x0085) | 0x10));
LB44C: call_resident(0xB4B2,0xB44F);
LB44F: A=nzv8(read8(0x00DB));
LB451: A=inc8(A);
LB452: if (!Z) goto LB4B1;
LB454: B=nzv8(read8(0x00DC));
LB456: A=clear8();
LB457: swap(D,X);
LB458: D=nzv16(read16(0x019A));
LB45B: sub16(D,0xFFFF);
LB45F: if (Z) goto LB478;
LB461: idiv();
LB462: swap(D,X);
LB463: D=asld(D);
LB464: if (C) goto LB472;
LB466: D=asld(D);
LB467: if (C) goto LB472;
LB469: D=asld(D);
LB46A: if (C) goto LB472;
LB46C: D=asld(D);
LB46D: if (C) goto LB472;
LB46F: D=asld(D);
LB470: if (!C) goto LB475;
LB472: D=nzv16(0xFFFF);
LB475: write16(0x019A,nzv16(D));
LB478: X=nzv16(0x019C);
LB47B: B=nzv8(read8(0x00D9));
LB47D: B=dec8(B);
LB47E: X=u16(X+B);
LB47F: write8(X,nzv8(A));
LB481: X=nzv16(0x68CB);
LB484: B=nzv8(read8(0x00D9));
LB486: B=dec8(B);
LB487: X=u16(X+B);
LB488: B=nzv8(read8(0x00DC));
LB48A: sub8(B,read8(X));
LB48C: if (!C) goto LB494;
LB48E: A=nzv8(read8(0x0091));
LB490: A=nzv8(A | 0x40);
LB492: write8(0x0091,nzv8(A));
LB494: call_resident(0xBA65,0xB497);
LB497: call_resident(0xF131,0xB49A);
LB49A: goto LB4A8;
LB49C: A=nzv8(read8(0x00DB));
LB49E: X=nzv16(0x68B5);
LB4A1: B=nzv8(read8(0x00D9));
LB4A3: X=u16(X+B);
LB4A4: sub8(A,read8(X));
LB4A6: if (C) goto LB4B1;
LB4A8: write8(0x0085,nzv8(read8(0x0085) | 0x80));
LB4AB: write8(0x0085,nzv8(read8(0x0085) & 0xFD));
LB4AE: write8(0x0083,nzv8(read8(0x0083) & 0xED));
LB4B1: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B367  D6 DB  LDAB
 * B369  5C  INCB
 * B36A  27 02  BEQ
 * B36C  D7 DB  STAB
 * B36E  12 83 11 06  BRSET
 * B372  12 83 0A 02  BRSET
 * B376  20 06  BRA
 * B378  15 83 12  BCLR
 * B37B  15 85 02  BCLR
 * B37E  12 85 02 53  BRSET
 * B382  13 83 09 5A  BRCLR
 * B386  14 85 02  BSET
 * B389  15 85 10  BCLR
 * B38C  15 85 80  BCLR
 * B38F  15 83 12  BCLR
 * B392  13 83 01 03  BRCLR
 * B396  14 83 02  BSET
 * B399  13 83 08 03  BRCLR
 * B39D  14 83 10  BSET
 * B3A0  15 8E 08  BCLR
 * B3A3  96 A1  LDAA
 * B3A5  26 03  BNE
 * B3A7  14 8E 08  BSET
 * B3AA  96 DB  LDAA
 * B3AC  B7 01 88  STAA
 * B3AF  4F  CLRA
 * B3B0  5F  CLRB
 * B3B1  97 DA  STAA
 * B3B3  97 DB  STAA
 * B3B5  FD 01 9A  STD
 * B3B8  86 7F  LDAA
 * B3BA  97 DF  STAA
 * B3BC  97 E0  STAA
 * B3BE  4F  CLRA
 * B3BF  D6 A0  LDAB
 * B3C1  D8 9F  EORB
 * B3C3  C4 07  ANDB
 * B3C5  27 02  BEQ
 * B3C7  86 01  LDAA
 * B3C9  97 90  STAA
 * B3CB  4F  CLRA
 * B3CC  97 91  STAA
 * B3CE  97 92  STAA
 * B3D0  96 B2  LDAA
 * B3D2  B7 01 95  STAA
 * B3D5  12 83 01 07  BRSET
 * B3D9  12 83 08 03  BRSET
 * B3DD  15 85 02  BCLR
 * B3E0  D6 D9  LDAB
 * B3E2  12 83 10 01  BRSET
 * B3E6  5A  DECB
 * B3E7  13 85 80 03  BRCLR
 * B3EB  7E B4 B1  JMP
 * B3EE  96 DB  LDAA
 * B3F0  90 DA  SUBA
 * B3F2  97 DC  STAA
 * B3F4  CE 68 A9  LDX
 * B3F7  3A  ABX
 * B3F8  3A  ABX
 * B3F9  DC F9  LDD
 * B3FB  7D 00 D9  TST
 * B3FE  27 04  BEQ
 * B400  13 83 10 03  BRCLR
 * B404  7E B4 9C  JMP
 * B407  13 9A 02 0C  BRCLR
 * B40B  14 91 10  BSET
 * B40E  14 9A 10  BSET
 * B411  BD B4 B2  JSR
 * B414  7E B4 54  JMP
 * B417  1A A3 00  CPD
 * B41A  25 17  BCS
 * B41C  4F  CLRA
 * B41D  5F  CLRB
 * B41E  FD 01 9A  STD
 * B421  15 85 10  BCLR
 * B424  96 DB  LDAA
 * B426  97 DA  STAA
 * B428  CE 01 89  LDX
 * B42B  D6 D9  LDAB
 * B42D  5A  DECB
 * B42E  3A  ABX
 * B42F  A7 00  STAA
 * B431  20 19  BRA
 * B433  A3 06  SUBD
 * B435  25 1D  BCS
 * B437  DC F9  LDD
 * B439  04  LSRD
 * B43A  04  LSRD
 * B43B  04  LSRD
 * B43C  04  LSRD
 * B43D  04  LSRD
 * B43E  F3 01 9A  ADDD
 * B441  24 03  BCC
 * B443  CC FF FF  LDD
 * B446  FD 01 9A  STD
 * B449  14 85 10  BSET
 * B44C  BD B4 B2  JSR
 * B44F  96 DB  LDAA
 * B451  4C  INCA
 * B452  26 5D  BNE
 * B454  D6 DC  LDAB
 * B456  4F  CLRA
 * B457  8F  XGDX
 * B458  FC 01 9A  LDD
 * B45B  1A 83 FF FF  CPD
 * B45F  27 17  BEQ
 * B461  02  IDIV
 * B462  8F  XGDX
 * B463  05  ASLD
 * B464  25 0C  BCS
 * B466  05  ASLD
 * B467  25 09  BCS
 * B469  05  ASLD
 * B46A  25 06  BCS
 * B46C  05  ASLD
 * B46D  25 03  BCS
 * B46F  05  ASLD
 * B470  24 03  BCC
 * B472  CC FF FF  LDD
 * B475  FD 01 9A  STD
 * B478  CE 01 9C  LDX
 * B47B  D6 D9  LDAB
 * B47D  5A  DECB
 * B47E  3A  ABX
 * B47F  A7 00  STAA
 * B481  CE 68 CB  LDX
 * B484  D6 D9  LDAB
 * B486  5A  DECB
 * B487  3A  ABX
 * B488  D6 DC  LDAB
 * B48A  E1 00  CMPB
 * B48C  24 06  BCC
 * B48E  96 91  LDAA
 * B490  8A 40  ORAA
 * B492  97 91  STAA
 * B494  BD BA 65  JSR
 * B497  BD F1 31  JSR
 * B49A  20 0C  BRA
 * B49C  96 DB  LDAA
 * B49E  CE 68 B5  LDX
 * B4A1  D6 D9  LDAB
 * B4A3  3A  ABX
 * B4A4  A1 00  CMPA
 * B4A6  25 09  BCS
 * B4A8  14 85 80  BSET
 * B4AB  15 85 02  BCLR
 * B4AE  15 83 12  BCLR
 * B4B1  39  RTS
 */
