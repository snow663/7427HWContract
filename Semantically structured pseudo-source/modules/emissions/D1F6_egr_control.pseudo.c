/* BMHM $31 — $D1F6–$D2B1.
 * Preserve response-test priority, direct-duty retention, linear error and direction publication, bounded PI history and duty.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state egr_control_D1F6() {
LD1F6: if ((read8(0x0070) & 0x04) == 0x04) goto LD233;
LD1FA: X=nzv16(0x400D);
LD1FD: if ((read8(X) & 0x02) == 0x02) goto LD207;
LD201: A=nzv8(read8(0x01AE));
LD204: goto LD2AE;
LD207: if ((read8(0x003B) & 0x10) == 0) goto LD212;
LD20B: A=nzv8(read8(0x0393));
LD20E: nzv8(A & 0x02);
LD210: if (!Z) goto LD21A;
LD212: if ((read8(0x0070) & 0x01) == 0x01) goto LD233;
LD216: if ((read8(0x0072) & 0x20) == 0x20) goto LD233;
LD21A: A=nzv8(read8(0x01AE));
LD21D: write8(0x006D,nzv8(read8(0x006D) & 0xF7));
LD220: A=sub8(A,read8(0x01B9));
LD223: if (!C) goto LD229;
LD225: A=neg8(A);
LD226: write8(0x006D,nzv8(read8(0x006D) | 0x08));
LD229: write8(0x01BA,nzv8(A));
LD22C: test8(read8(0x01AE));
LD22F: if (!Z) goto LD239;
LD231: goto LD2A6;
LD233: A=clear8();
LD234: write8(0x01BA,nzv8(A));
LD237: goto LD2A7;
LD239: D=nzv16(read16(0x01BC));
LD23C: if (!Z) goto LD24B;
LD23E: A=nzv8(read8(0x01AE));
LD241: X=nzv16(0x48A9);
LD244: call_resident(0xF4B6,0xD247);
LD247: B=clear8();
LD248: write16(0x01BC,nzv16(D));
LD24B: A=nzv8(read8(0x01BA));
LD24E: X=nzv16(0x48AF);
LD251: call_resident(0xF4B6,0xD254);
LD254: B=nzv8(read8(0x01BA));
LD257: D=u16(A*B); C=bit(D,7);
LD258: write16(0x084F,nzv16(D));
LD25B: D=nzv16(read16(0x01BC));
LD25E: if ((read8(0x006D) & 0x08) == 0x08) goto LD26C;
LD262: D=add16(D,read16(0x084F));
LD265: if (!C) goto LD26A;
LD267: D=nzv16(0xFFFF);
LD26A: goto LD273;
LD26C: D=sub16(D,read16(0x084F));
LD26F: if (!C) goto LD273;
LD271: A=clear8();
LD272: B=clear8();
LD273: write16(0x01BC,nzv16(D));
LD276: A=nzv8(read8(0x01BA));
LD279: X=nzv16(0x48B5);
LD27C: call_resident(0xF4B6,0xD27F);
LD27F: B=nzv8(read8(0x01BA));
LD282: D=u16(A*B); C=bit(D,7);
LD283: D=asld(D);
LD284: if (!C) goto LD289;
LD286: A=nzv8(0xFF);
LD288: B=clear8();
LD289: write16(0x01BE,nzv16(D));
LD28C: D=nzv16(read16(0x01BC));
LD28F: if ((read8(0x006D) & 0x08) == 0x08) goto LD29D;
LD293: D=add16(D,read16(0x01BE));
LD296: if (!C) goto LD29B;
LD298: D=nzv16(0xFFFF);
LD29B: goto LD2AE;
LD29D: D=sub16(D,read16(0x01BE));
LD2A0: if (!C) goto LD2AE;
LD2A2: A=clear8();
LD2A3: B=clear8();
LD2A4: goto LD2AE;
LD2A6: A=clear8();
LD2A7: B=clear8();
LD2A8: write16(0x01BC,nzv16(D));
LD2AB: write16(0x01BE,nzv16(D));
LD2AE: write8(0x01AF,nzv8(A));
LD2B1: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D1F6  12 70 04 39  BRSET
 * D1FA  CE 40 0D  LDX
 * D1FD  1E 00 02 06  BRSET
 * D201  B6 01 AE  LDAA
 * D204  7E D2 AE  JMP
 * D207  13 3B 10 07  BRCLR
 * D20B  B6 03 93  LDAA
 * D20E  85 02  BITA
 * D210  26 08  BNE
 * D212  12 70 01 1D  BRSET
 * D216  12 72 20 19  BRSET
 * D21A  B6 01 AE  LDAA
 * D21D  15 6D 08  BCLR
 * D220  B0 01 B9  SUBA
 * D223  24 04  BCC
 * D225  40  NEGA
 * D226  14 6D 08  BSET
 * D229  B7 01 BA  STAA
 * D22C  7D 01 AE  TST
 * D22F  26 08  BNE
 * D231  20 73  BRA
 * D233  4F  CLRA
 * D234  B7 01 BA  STAA
 * D237  20 6E  BRA
 * D239  FC 01 BC  LDD
 * D23C  26 0D  BNE
 * D23E  B6 01 AE  LDAA
 * D241  CE 48 A9  LDX
 * D244  BD F4 B6  JSR
 * D247  5F  CLRB
 * D248  FD 01 BC  STD
 * D24B  B6 01 BA  LDAA
 * D24E  CE 48 AF  LDX
 * D251  BD F4 B6  JSR
 * D254  F6 01 BA  LDAB
 * D257  3D  MUL
 * D258  FD 08 4F  STD
 * D25B  FC 01 BC  LDD
 * D25E  12 6D 08 0A  BRSET
 * D262  F3 08 4F  ADDD
 * D265  24 03  BCC
 * D267  CC FF FF  LDD
 * D26A  20 07  BRA
 * D26C  B3 08 4F  SUBD
 * D26F  24 02  BCC
 * D271  4F  CLRA
 * D272  5F  CLRB
 * D273  FD 01 BC  STD
 * D276  B6 01 BA  LDAA
 * D279  CE 48 B5  LDX
 * D27C  BD F4 B6  JSR
 * D27F  F6 01 BA  LDAB
 * D282  3D  MUL
 * D283  05  ASLD
 * D284  24 03  BCC
 * D286  86 FF  LDAA
 * D288  5F  CLRB
 * D289  FD 01 BE  STD
 * D28C  FC 01 BC  LDD
 * D28F  12 6D 08 0A  BRSET
 * D293  F3 01 BE  ADDD
 * D296  24 03  BCC
 * D298  CC FF FF  LDD
 * D29B  20 11  BRA
 * D29D  B3 01 BE  SUBD
 * D2A0  24 0C  BCC
 * D2A2  4F  CLRA
 * D2A3  5F  CLRB
 * D2A4  20 08  BRA
 * D2A6  4F  CLRA
 * D2A7  5F  CLRB
 * D2A8  FD 01 BC  STD
 * D2AB  FD 01 BE  STD
 * D2AE  B7 01 AF  STAA
 * D2B1  39  RTS
 */
