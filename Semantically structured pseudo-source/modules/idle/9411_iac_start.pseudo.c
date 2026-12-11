/* BMHM $31 — $9411–$9534.
 * Seed nonrunning airflow and timers, preserve low filter bytes, and select a direct park target or the common conversion tail.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_start_9411() {
L9411: A=nzv8(read8(0x0283));
L9414: X=nzv16(0x4EF5);
L9417: call_resident(0xF4C1,0x941A);
L941A: write8(0x0866,nzv8(A));
L941D: A=nzv8(read8(0x0283));
L9420: X=nzv16(0x4F02);
L9423: call_resident(0xF4C1,0x9426);
L9426: write8(0x0867,nzv8(A));
L9429: A=nzv8(read8(0x4EB8));
L942C: write8(0x086B,nzv8(A));
L942F: A=nzv8(read8(0x4EB9));
L9432: write8(0x086C,nzv8(A));
L9435: A=nzv8(read8(0x0283));
L9438: sub8(A,0xA0);
L943A: if (C || Z) goto L9441;
L943C: A=sub8(A,0xA0);
L943E: A=asl8(A);
L943F: A=add8(A,0xA0);
L9441: push8(A);
L9442: X=nzv16(0x4F32);
L9445: B=nzv8(read8(0x4E8F));
L9448: nzv8(B & 0x01);
L944A: if (Z) goto L944F;
L944C: X=nzv16(0x4F50);
L944F: call_resident(0xF4C1,0x9452);
L9452: B=pull8();
L9453: push8(A);
L9454: A=nzv8(B);
L9455: X=nzv16(0x4F6E);
L9458: call_resident(0xF4C1,0x945B);
L945B: write8(0x085C,nzv8(A));
L945E: B=nzv8(read8(0x4E8F));
L9461: nzv8(B & 0x01);
L9463: if (!Z) goto L946E;
L9465: B=nzv8(read8(0x4EBC));
L9468: D=u16(A*B); C=bit(D,7);
L9469: D=asld(D);
L946A: if (!C) goto L946E;
L946C: A=nzv8(0xFF);
L946E: B=pull8();
L946F: A=add8(A,B);
L9470: write8(0x0857,nzv8(A));
L9473: A=nzv8(read8(0x4EBB));
L9476: write8(0x085D,nzv8(A));
L9479: A=nzv8(read8(0x4EBA));
L947C: write8(0x085E,nzv8(A));
L947F: A=clear8();
L9480: write8(0x086D,nzv8(A));
L9483: write8(0x0879,nzv8(A));
L9486: write8(0x087A,nzv8(A));
L9489: write8(0x0876,nzv8(A));
L948C: write8(0x0877,nzv8(A));
L948F: write8(0x0887,nzv8(A));
L9492: write8(0x087B,nzv8(A));
L9495: write8(0x0864,nzv8(A));
L9498: A=nzv8(0x80);
L949A: write8(0x086E,nzv8(A));
L949D: write8(0x0036,nzv8(read8(0x0036) & 0x42));
L94A0: write8(0x0037,nzv8(read8(0x0037) & 0x64));
L94A3: write8(0x0038,nzv8(read8(0x0038) & 0xF0));
L94A6: write8(0x0038,nzv8(read8(0x0038) & 0x8F));
L94A9: write8(0x0039,nzv8(read8(0x0039) & 0x38));
L94AC: A=nzv8(read8(0x4FBE));
L94AF: write8(0x0859,nzv8(A));
L94B2: write8(0x0009,nzv8(read8(0x0009) & 0xFD));
L94B5: A=nzv8(read8(0x0283));
L94B8: X=nzv16(0x4ECF);
L94BB: call_resident(0xF4C1,0x94BE);
L94BE: B=clear8();
L94BF: write16(0x02AD,nzv16(D));
L94C2: write16(0x02AF,nzv16(D));
L94C5: A=nzv8(read8(0x0283));
L94C8: X=nzv16(0x4EC2);
L94CB: call_resident(0xF4C1,0x94CE);
L94CE: B=clear8();
L94CF: write16(0x02A3,nzv16(D));
L94D2: write16(0x02A5,nzv16(D));
L94D5: A=nzv8(read8(0x0283));
L94D8: X=nzv16(0x4EDC);
L94DB: call_resident(0xF4C1,0x94DE);
L94DE: write8(0x0875,nzv8(A));
L94E1: A=nzv8(read8(0x4E8F));
L94E4: nzv8(A & 0x20);
L94E6: if (Z) goto L94F7;
L94E8: B=clear8();
L94E9: nzv8(A & 0x01);
L94EB: if (!Z) goto L94F2;
L94ED: A=nzv8(read8(0x4EB1));
L94F0: goto L9508;
L94F2: A=nzv8(read8(0x4EB2));
L94F5: goto L9503;
L94F7: nzv8(A & 0x01);
L94F9: if (!Z) goto L9500;
L94FB: D=nzv16(read16(0x029D));
L94FE: goto L9508;
L9500: D=nzv16(read16(0x02A7));
L9503: X=nzv16(read16(0x02AD));
L9506: goto L950B;
L9508: X=nzv16(read16(0x02A3));
L950B: write16(0x0862,nzv16(D));
L950E: write16(0x0871,nzv16(X));
L9511: X=nzv16(0xFFFF);
L9514: write16(0x087D,nzv16(X));
L9517: A=nzv8(read8(0x0006));
L9519: sub8(A,read8(0x4E91));
L951C: if (C) goto L9531;
L951E: D=nzv16(read16(0x0862));
L9521: A=add8(A,read8(0x086B));
L9524: if (C) goto L952B;
L9526: D=add16(D,read16(0x0871));
L9529: if (!C) goto L952E;
L952B: D=nzv16(0xFFFF);
L952E: transfer(0x983D);
L9531: A=nzv8(read8(0x4EB0));
L9534: transfer(0x9899);
}

/* Exact reviewed PC/byte anchors:
 * 9411  B6 02 83  LDAA
 * 9414  CE 4E F5  LDX
 * 9417  BD F4 C1  JSR
 * 941A  B7 08 66  STAA
 * 941D  B6 02 83  LDAA
 * 9420  CE 4F 02  LDX
 * 9423  BD F4 C1  JSR
 * 9426  B7 08 67  STAA
 * 9429  B6 4E B8  LDAA
 * 942C  B7 08 6B  STAA
 * 942F  B6 4E B9  LDAA
 * 9432  B7 08 6C  STAA
 * 9435  B6 02 83  LDAA
 * 9438  81 A0  CMPA
 * 943A  23 05  BLS
 * 943C  80 A0  SUBA
 * 943E  48  ASLA
 * 943F  8B A0  ADDA
 * 9441  36  PSHA
 * 9442  CE 4F 32  LDX
 * 9445  F6 4E 8F  LDAB
 * 9448  C5 01  BITB
 * 944A  27 03  BEQ
 * 944C  CE 4F 50  LDX
 * 944F  BD F4 C1  JSR
 * 9452  33  PULB
 * 9453  36  PSHA
 * 9454  17  TBA
 * 9455  CE 4F 6E  LDX
 * 9458  BD F4 C1  JSR
 * 945B  B7 08 5C  STAA
 * 945E  F6 4E 8F  LDAB
 * 9461  C5 01  BITB
 * 9463  26 09  BNE
 * 9465  F6 4E BC  LDAB
 * 9468  3D  MUL
 * 9469  05  ASLD
 * 946A  24 02  BCC
 * 946C  86 FF  LDAA
 * 946E  33  PULB
 * 946F  1B  ABA
 * 9470  B7 08 57  STAA
 * 9473  B6 4E BB  LDAA
 * 9476  B7 08 5D  STAA
 * 9479  B6 4E BA  LDAA
 * 947C  B7 08 5E  STAA
 * 947F  4F  CLRA
 * 9480  B7 08 6D  STAA
 * 9483  B7 08 79  STAA
 * 9486  B7 08 7A  STAA
 * 9489  B7 08 76  STAA
 * 948C  B7 08 77  STAA
 * 948F  B7 08 87  STAA
 * 9492  B7 08 7B  STAA
 * 9495  B7 08 64  STAA
 * 9498  86 80  LDAA
 * 949A  B7 08 6E  STAA
 * 949D  15 36 BD  BCLR
 * 94A0  15 37 9B  BCLR
 * 94A3  15 38 0F  BCLR
 * 94A6  15 38 70  BCLR
 * 94A9  15 39 C7  BCLR
 * 94AC  B6 4F BE  LDAA
 * 94AF  B7 08 59  STAA
 * 94B2  15 09 02  BCLR
 * 94B5  B6 02 83  LDAA
 * 94B8  CE 4E CF  LDX
 * 94BB  BD F4 C1  JSR
 * 94BE  5F  CLRB
 * 94BF  FD 02 AD  STD
 * 94C2  FD 02 AF  STD
 * 94C5  B6 02 83  LDAA
 * 94C8  CE 4E C2  LDX
 * 94CB  BD F4 C1  JSR
 * 94CE  5F  CLRB
 * 94CF  FD 02 A3  STD
 * 94D2  FD 02 A5  STD
 * 94D5  B6 02 83  LDAA
 * 94D8  CE 4E DC  LDX
 * 94DB  BD F4 C1  JSR
 * 94DE  B7 08 75  STAA
 * 94E1  B6 4E 8F  LDAA
 * 94E4  85 20  BITA
 * 94E6  27 0F  BEQ
 * 94E8  5F  CLRB
 * 94E9  85 01  BITA
 * 94EB  26 05  BNE
 * 94ED  B6 4E B1  LDAA
 * 94F0  20 16  BRA
 * 94F2  B6 4E B2  LDAA
 * 94F5  20 0C  BRA
 * 94F7  85 01  BITA
 * 94F9  26 05  BNE
 * 94FB  FC 02 9D  LDD
 * 94FE  20 08  BRA
 * 9500  FC 02 A7  LDD
 * 9503  FE 02 AD  LDX
 * 9506  20 03  BRA
 * 9508  FE 02 A3  LDX
 * 950B  FD 08 62  STD
 * 950E  FF 08 71  STX
 * 9511  CE FF FF  LDX
 * 9514  FF 08 7D  STX
 * 9517  96 06  LDAA
 * 9519  B1 4E 91  CMPA
 * 951C  25 13  BCS
 * 951E  FC 08 62  LDD
 * 9521  BB 08 6B  ADDA
 * 9524  25 05  BCS
 * 9526  F3 08 71  ADDD
 * 9529  24 03  BCC
 * 952B  CC FF FF  LDD
 * 952E  7E 98 3D  JMP
 * 9531  B6 4E B0  LDAA
 * 9534  7E 98 99  JMP
 */
