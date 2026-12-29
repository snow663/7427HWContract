/* BMHM $31 — $83B1–$8472.
 * CPI reloads the pulse after CLI on the qualified path. TBI async clears
 * the output word before its actual delay call and the period sample.
 * IDIV returns quotient in X and remainder in D. A zero divisor sets C,
 * returns X=FFFF and leaves the remainder unspecified. V clears and Z
 * reflects the quotient.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state delivery_route_83B1() {
L83B1: if ((read8(0x0044) & 0x10) == 0) goto L83BD;
L83B5: A=clear8();
L83B6: B=clear8();
L83B7: write16(0x024E,nzv16(D));
L83BA: transfer(0x84BC);
L83BD: X=nzv16(0x400B);
L83C0: if ((read8(X) & 0x01) == 0) goto L83FB;
L83C4: if ((read8(0x0051) & 0x01) == 0) goto L83CA;
L83C8: goto L83F0;
L83CA: I=1;
L83CB: A=nzv8(read8(0x082A));
L83CE: A=inc8(A);
L83CF: if (Z) goto L83D4;
L83D1: write8(0x082A,nzv8(A));
L83D4: cli_with_admission_rule();
L83D5: Y=nzv16(read16(0x0254));
L83D9: sub16(Y,read16(0x492C));
L83DD: if (!C && !Z) goto L83F9;
L83DF: A=nzv8(read8(0x082A));
L83E2: sub8(A,read8(0x4974));
L83E5: if (C) goto L83F9;
L83E7: write8(0x0051,nzv8(read8(0x0051) | 0x01));
L83EA: write8(0x003F,nzv8(read8(0x003F) | 0x10));
L83ED: D=nzv16(read16(0x024E));
L83F0: D=asld(D);
L83F1: if (!C) goto L83F6;
L83F3: D=nzv16(0xFFFF);
L83F6: write16(0x024E,nzv16(D));
L83F9: goto L8472;
L83FB: X=nzv16(0x400B);
L83FE: if ((read8(X) & 0x04) == 0) goto L8406;
L8402: if ((read8(0x0050) & 0x80) == 0x80) goto L8469;
L8406: X=nzv16(0x492A);
L8409: if ((read8(0x003E) & 0x10) == 0x10) goto L840F;
L840D: X=inc16_z(X);
L840E: X=inc16_z(X);
L840F: write8(0x003E,nzv8(read8(0x003E) | 0x10));
L8412: D=nzv16(read16(u16(X+0x04)));
L8414: X=nzv16(read16(X));
L8416: sub16(X,read16(0x024E));
L8419: if (!C) goto L8424;
L841B: sub8(A,read8(0x01C0));
L841E: if (!C) goto L8469;
L8420: sub8(B,read8(0x0062));
L8422: if (!C) goto L8469;
L8424: A=clear8();
L8425: B=clear8();
L8426: write16(0x3FCE,nzv16(D));
L8429: call_resident(0xF3ED,0x842C);
L842C: D=nzv16(read16(0x3FC0));
L842F: D=asld(D);
L8430: if (!C) goto L8435;
L8432: D=nzv16(0xFFFF);
L8435: swap(D,X);
L8436: D=nzv16(read16(0x024E));
L8439: fdiv();
L843A: D=nzv16(0x0050);
L843D: swap(D,X);
L843E: idiv();
L843F: push16(X);
L8440: X=nzv16(0x0050);
L8443: fdiv();
L8444: swap(D,X);
L8445: X=pull16();
L8446: D=add16(D,0x0080);
L8449: write8(0x025E,nzv8(A));
L844C: swap(D,X);
L844D: if (!C) goto L8452;
L844F: D=add16(D,0x0001);
L8452: write16(0x025C,nzv16(D));
L8455: D=nzv16(read16(0x025A));
L8458: D=add16(D,read16(0x025D));
L845B: write16(0x025A,nzv16(D));
L845E: A=nzv8(read8(0x0259));
L8461: A=add8(A,read8(0x025C),C);
L8464: write8(0x0259,nzv8(A));
L8467: transfer(0x8476);
L8469: write8(0x003E,nzv8(read8(0x003E) & 0xEF));
L846C: X=nzv16(0x0000);
L846F: write16(0x0259,nzv16(X));
L8472: if ((read8(0x003D) & 0x80) == 0) transfer(0x84BC);
    transfer(0x8476); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 83B1  13 44 10 08  BRCLR
 * 83B5  4F  CLRA
 * 83B6  5F  CLRB
 * 83B7  FD 02 4E  STD
 * 83BA  7E 84 BC  JMP
 * 83BD  CE 40 0B  LDX
 * 83C0  1F 00 01 37  BRCLR
 * 83C4  13 51 01 02  BRCLR
 * 83C8  20 26  BRA
 * 83CA  0F  SEI
 * 83CB  B6 08 2A  LDAA
 * 83CE  4C  INCA
 * 83CF  27 03  BEQ
 * 83D1  B7 08 2A  STAA
 * 83D4  0E  CLI
 * 83D5  18 FE 02 54  LDY
 * 83D9  18 BC 49 2C  CPY
 * 83DD  22 1A  BHI
 * 83DF  B6 08 2A  LDAA
 * 83E2  B1 49 74  CMPA
 * 83E5  25 12  BCS
 * 83E7  14 51 01  BSET
 * 83EA  14 3F 10  BSET
 * 83ED  FC 02 4E  LDD
 * 83F0  05  ASLD
 * 83F1  24 03  BCC
 * 83F3  CC FF FF  LDD
 * 83F6  FD 02 4E  STD
 * 83F9  20 77  BRA
 * 83FB  CE 40 0B  LDX
 * 83FE  1F 00 04 04  BRCLR
 * 8402  12 50 80 63  BRSET
 * 8406  CE 49 2A  LDX
 * 8409  12 3E 10 02  BRSET
 * 840D  08  INX
 * 840E  08  INX
 * 840F  14 3E 10  BSET
 * 8412  EC 04  LDD
 * 8414  EE 00  LDX
 * 8416  BC 02 4E  CPX
 * 8419  24 09  BCC
 * 841B  B1 01 C0  CMPA
 * 841E  24 49  BCC
 * 8420  D1 62  CMPB
 * 8422  24 45  BCC
 * 8424  4F  CLRA
 * 8425  5F  CLRB
 * 8426  FD 3F CE  STD
 * 8429  BD F3 ED  JSR
 * 842C  FC 3F C0  LDD
 * 842F  05  ASLD
 * 8430  24 03  BCC
 * 8432  CC FF FF  LDD
 * 8435  8F  XGDX
 * 8436  FC 02 4E  LDD
 * 8439  03  FDIV
 * 843A  CC 00 50  LDD
 * 843D  8F  XGDX
 * 843E  02  IDIV
 * 843F  3C  PSHX
 * 8440  CE 00 50  LDX
 * 8443  03  FDIV
 * 8444  8F  XGDX
 * 8445  38  PULX
 * 8446  C3 00 80  ADDD
 * 8449  B7 02 5E  STAA
 * 844C  8F  XGDX
 * 844D  24 03  BCC
 * 844F  C3 00 01  ADDD
 * 8452  FD 02 5C  STD
 * 8455  FC 02 5A  LDD
 * 8458  F3 02 5D  ADDD
 * 845B  FD 02 5A  STD
 * 845E  B6 02 59  LDAA
 * 8461  B9 02 5C  ADCA
 * 8464  B7 02 59  STAA
 * 8467  20 0D  BRA
 * 8469  15 3E 10  BCLR
 * 846C  CE 00 00  LDX
 * 846F  FF 02 59  STX
 * 8472  13 3D 80 46  BRCLR
 */
