/* BMHM $31 — $99C5–$9C1F.
 * Keep the native six-byte local frame, delayed admission, cold allocation, retained cells and count-only reconciliation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_integral_99C5() {
L99C5: X=nzv16(0x02A7);
L99C8: if ((read8(0x0036) & 0x02) == 0x02) goto L99CF;
L99CC: X=nzv16(0x029D);
L99CF: D=nzv16(read16(u16(X+0x03)));
L99D1: if ((read8(0x0036) & 0x01) == 0x01) goto L99D7;
L99D5: D=nzv16(read16(X));
L99D7: push8(B);
L99D8: push8(A);
L99D9: D=nzv16(read16(u16(X+0x06)));
L99DB: push8(B);
L99DC: push8(A);
L99DD: B=clear8();
L99DE: push8(B);
L99DF: push8(B);
L99E0: Y=u16(SP+1);
L99E2: A=nzv8(read8(0x01D9));
L99E5: sub8(A,read8(0x4EF2));
L99E8: if (C) goto L99EF;
L99EA: write8(0x0039,nzv8(read8(0x0039) | 0x80));
L99ED: goto L99FA;
L99EF: write8(0x0039,nzv8(read8(0x0039) & 0x7F));
L99F2: A=nzv8(read8(0x0284));
L99F5: sub8(A,read8(0x4EF3));
L99F8: if (C) goto L9A05;
L99FA: B=nzv8(read8(0x4EF4));
L99FD: write8(0x0864,nzv8(B));
L9A00: write8(0x0036,nzv8(read8(0x0036) & 0xFB));
L9A03: goto L9A2D;
L9A05: write8(0x0036,nzv8(read8(0x0036) | 0x04));
L9A08: A=nzv8(read8(0x0882));
L9A0B: sub8(A,read8(0x0885));
L9A0E: if (!C && !Z) goto L9A2D;
L9A10: A=nzv8(read8(0x0864));
L9A13: if (Z) goto L9A1B;
L9A15: A=dec8(A);
L9A16: write8(0x0864,nzv8(A));
L9A19: goto L9A2D;
L9A1B: if ((read8(0x0036) & 0x80) == 0x80) goto L9A26;
L9A1F: A=nzv8(read8(0x0866));
L9A22: if (Z) goto L9A47;
L9A24: goto L9A58;
L9A26: A=nzv8(read8(0x0867));
L9A29: if (Z) goto L9A47;
L9A2B: goto L9A58;
L9A2D: if ((read8(0x0036) & 0x80) == 0x80) goto L9A58;
L9A31: A=nzv8(read8(0x0866));
L9A34: A=nzv8(A | read8(0x087A));
L9A37: A=nzv8(A | read8(0x0877));
L9A3A: if (!Z) goto L9A58;
L9A3C: if ((read8(0x0036) & 0x04) == 0x04) goto L9A47;
L9A40: A=nzv8(read8(0x4E8F));
L9A43: nzv8(A & 0x01);
L9A45: if (!Z) goto L9A58;
L9A47: if ((read8(0x003E) & 0x04) == 0x04) goto L9A58;
L9A4B: if ((read8(0x0037) & 0x04) == 0) goto L9A5E;
L9A4F: D=nzv16(read16(0x088B));
L9A52: if (!Z) goto L9A5E;
L9A54: if ((read8(0x0036) & 0x80) == 0) goto L9A5E;
L9A58: write8(0x0036,nzv8(read8(0x0036) & 0xF7));
L9A5B: goto L9C06;
L9A5E: write8(0x0036,nzv8(read8(0x0036) | 0x08));
L9A61: if ((read8(0x0036) & 0x10) == 0) goto L9A6D;
L9A65: if ((read8(0x0036) & 0x80) == 0) goto L9A9F;
L9A69: A=clear8();
L9A6A: B=clear8();
L9A6B: goto L9A8D;
L9A6D: A=nzv8(read8(0x0868));
L9A70: sub8(A,read8(0x0063));
L9A72: if (C || Z) goto L9A9F;
L9A74: write8(0x0036,nzv8(read8(0x0036) | 0x10));
L9A77: push16(X);
L9A78: X=nzv16(0x5051);
L9A7B: B=nzv8(0x03);
L9A7D: B=nzv8(B & read8(0x0036));
L9A7F: X=u16(X+B);
L9A80: A=nzv8(read8(X));
L9A82: X=pull16();
L9A83: B=nzv8(read8(0x5055));
L9A86: if ((read8(0x0036) & 0x02) == 0) goto L9A8D;
L9A8A: B=nzv8(read8(0x5056));
L9A8D: write8(0x0869,nzv8(B));
L9A90: B=clear8();
L9A91: D=add16(D,read16(u16(Y+0x04)));
L9A94: if (!C) goto L9A99;
L9A96: D=nzv16(0xFFFF);
L9A99: write16(u16(Y+0x04),nzv16(D));
L9A9C: goto L9BDA;
L9A9F: A=nzv8(read8(0x0858));
L9AA2: sub8(A,0x28);
L9AA4: if (C || Z) goto L9AAA;
L9AA6: A=nzv8(0xA0);
L9AA8: goto L9ABE;
L9AAA: A=asl8(A);
L9AAB: sub8(A,0x20);
L9AAD: if (C || Z) goto L9AB3;
L9AAF: A=add8(A,0x50);
L9AB1: goto L9ABE;
L9AB3: A=asl8(A);
L9AB4: sub8(A,0x10);
L9AB6: if (C || Z) goto L9ABC;
L9AB8: A=add8(A,0x30);
L9ABA: goto L9ABE;
L9ABC: A=asl8(A);
L9ABD: A=asl8(A);
L9ABE: push16(X);
L9ABF: if ((read8(0x0036) & 0x80) == 0x80) goto L9ACF;
L9AC3: X=nzv16(0x4FA8);
L9AC6: if ((read8(0x0036) & 0x02) == 0x02) goto L9AD9;
L9ACA: X=nzv16(0x4F92);
L9ACD: goto L9AD9;
L9ACF: X=nzv16(0x4FB3);
L9AD2: if ((read8(0x0036) & 0x02) == 0x02) goto L9AD9;
L9AD6: X=nzv16(0x4F9D);
L9AD9: call_resident(0xF4C1,0x9ADC);
L9ADC: X=pull16();
L9ADD: B=nzv8(read8(0x0858));
L9AE0: D=u16(A*B); C=bit(D,7);
L9AE1: write16(Y,nzv16(D));
L9AE4: if ((read8(0x0036) & 0x80) == 0x80) goto L9B4E;
L9AE8: A=nzv8(read8(0x0006));
L9AEA: sub8(A,read8(0x50C2));
L9AED: if (C || Z) goto L9B16;
L9AEF: A=nzv8(read8(0x50C3));
L9AF2: if ((read8(0x0036) & 0x01) == 0) goto L9AF9;
L9AF6: A=nzv8(read8(0x50C4));
L9AF9: sub8(A,read8(u16(Y+0x04)));
L9AFC: if (!C) goto L9B16;
L9AFE: if ((read8(0x003B) & 0x10) == 0x10) goto L9B16;
L9B02: if ((read8(0x0050) & 0x10) == 0x10) goto L9B16;
L9B06: write8(0x0009,nzv8(read8(0x0009) & 0xFB));
L9B09: A=nzv8(read8(0x0002));
L9B0B: sub8(A,read8(0x50C6));
L9B0E: if (!C) goto L9B13;
L9B10: write8(0x0007,dec8(read8(0x0007)));
L9B13: goto L9C06;
L9B16: D=nzv16(read16(0x088B));
L9B19: sub16(D,0xFFFF);
L9B1D: if (Z) goto L9B7C;
L9B1F: A=nzv8(read8(u16(X+0x02)));
L9B21: if ((read8(0x0036) & 0x01) == 0) goto L9B27;
L9B25: A=nzv8(read8(u16(X+0x05)));
L9B27: sub8(A,read8(u16(Y+0x04)));
L9B2A: if (!C && !Z) goto L9B40;
L9B2C: D=nzv16(read16(u16(X+0x06)));
L9B2E: sub16(D,read16(u16(X+0x08)));
L9B31: if (!C) goto L9B40;
L9B33: D=add16(D,read16(Y));
L9B36: if (!C) goto L9B3B;
L9B38: D=nzv16(0xFFFF);
L9B3B: write16(u16(Y+0x02),nzv16(D));
L9B3E: goto L9B7C;
L9B40: D=nzv16(read16(u16(Y+0x04)));
L9B43: D=add16(D,read16(Y));
L9B46: if (!C) goto L9B4B;
L9B48: D=nzv16(0xFFFF);
L9B4B: goto L9BDA;
L9B4E: A=nzv8(read8(0x087B));
L9B51: if (Z) goto L9B66;
L9B53: A=sub8(A,read8(Y));
L9B56: if (!C) goto L9B5B;
L9B58: A=clear8();
L9B59: goto L9B61;
L9B5B: sub8(A,read8(0x087B));
L9B5E: if (!Z) goto L9B61;
L9B60: A=dec8(A);
L9B61: write8(0x087B,nzv8(A));
L9B64: goto L9B7C;
L9B66: A=nzv8(read8(0x086B));
L9B69: if (Z) goto L9B7F;
L9B6B: A=sub8(A,read8(Y));
L9B6E: if (!C) goto L9B73;
L9B70: A=clear8();
L9B71: goto L9B79;
L9B73: sub8(A,read8(0x086B));
L9B76: if (!Z) goto L9B79;
L9B78: A=dec8(A);
L9B79: write8(0x086B,nzv8(A));
L9B7C: goto L9C06;
L9B7F: D=nzv16(read16(u16(Y+0x04)));
L9B82: D=sub16(D,read16(Y));
L9B85: if (!C) goto L9B8A;
L9B87: D=nzv16(0x0000);
L9B8A: if ((read8(0x0016) & 0x10) == 0x10) goto L9BB1;
L9B8E: push16(X);
L9B8F: X=nzv16(read16(u16(Y+0x02)));
L9B92: X=pull16();
L9B93: if (Z) goto L9BB1;
L9B95: push8(B);
L9B96: B=nzv8(read8(u16(X+0x05)));
L9B98: if ((read8(0x0036) & 0x01) == 0x01) goto L9B9E;
L9B9C: B=nzv8(read8(u16(X+0x02)));
L9B9E: sub8(A,B);
L9B9F: B=pull8();
L9BA0: if (!C) goto L9BDA;
L9BA2: D=nzv16(read16(u16(Y+0x02)));
L9BA5: D=sub16(D,read16(Y));
L9BA8: if (!C) goto L9BAC;
L9BAA: A=clear8();
L9BAB: B=clear8();
L9BAC: write16(u16(Y+0x02),nzv16(D));
L9BAF: goto L9C06;
L9BB1: sub16(D,0x0000);
L9BB5: if (!Z) goto L9BDA;
L9BB7: if ((read8(0x0009) & 0x40) == 0x40) goto L9BDA;
L9BBB: push8(A);
L9BBC: A=nzv8(read8(0x0858));
L9BBF: sub8(A,read8(0x50C5));
L9BC2: if (C || Z) goto L9BD9;
L9BC4: if ((read8(0x003B) & 0x10) == 0x10) goto L9BD9;
L9BC8: if ((read8(0x0050) & 0x10) == 0x10) goto L9BD9;
L9BCC: write8(0x0009,nzv8(read8(0x0009) & 0xFB));
L9BCF: A=nzv8(read8(0x0002));
L9BD1: sub8(A,read8(0x50C6));
L9BD4: if (!C) goto L9BD9;
L9BD6: write8(0x0007,inc8(read8(0x0007)));
L9BD9: A=pull8();
L9BDA: if ((read8(0x0016) & 0x10) == 0) goto L9BF9;
L9BDE: push8(B);
L9BDF: B=nzv8(read8(0x4EB2));
L9BE2: if ((read8(0x0036) & 0x02) == 0x02) goto L9BE9;
L9BE6: B=nzv8(read8(0x4EB1));
L9BE9: if ((read8(0x0036) & 0x01) == 0) goto L9BF0;
L9BED: B=add8(B,read8(0x4EB3));
L9BF0: sub8(A,B);
L9BF1: if (C) goto L9BF6;
L9BF3: B=pull8();
L9BF4: goto L9BF9;
L9BF6: A=nzv8(B);
L9BF7: B=pull8();
L9BF8: B=clear8();
L9BF9: write16(u16(Y+0x04),nzv16(D));
L9BFC: if ((read8(0x0036) & 0x01) == 0) goto L9C04;
L9C00: write16(u16(X+0x03),nzv16(D));
L9C02: goto L9C06;
L9C04: write16(X,nzv16(D));
L9C06: D=nzv16(read16(u16(Y+0x02)));
L9C09: write16(u16(X+0x06),nzv16(D));
L9C0B: write16(0x0871,nzv16(D));
L9C0E: D=nzv16(read16(u16(X+0x08)));
L9C10: write16(0x0873,nzv16(D));
L9C13: D=nzv16(read16(u16(Y+0x04)));
L9C16: write16(0x0862,nzv16(D));
L9C19: B=nzv8(0x06);
L9C1B: Y=u16(Y+B);
L9C1D: SP=u16(Y-1);
L9C1F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 99C5  CE 02 A7  LDX
 * 99C8  12 36 02 03  BRSET
 * 99CC  CE 02 9D  LDX
 * 99CF  EC 03  LDD
 * 99D1  12 36 01 02  BRSET
 * 99D5  EC 00  LDD
 * 99D7  37  PSHB
 * 99D8  36  PSHA
 * 99D9  EC 06  LDD
 * 99DB  37  PSHB
 * 99DC  36  PSHA
 * 99DD  5F  CLRB
 * 99DE  37  PSHB
 * 99DF  37  PSHB
 * 99E0  18 30  TSY
 * 99E2  B6 01 D9  LDAA
 * 99E5  B1 4E F2  CMPA
 * 99E8  25 05  BCS
 * 99EA  14 39 80  BSET
 * 99ED  20 0B  BRA
 * 99EF  15 39 80  BCLR
 * 99F2  B6 02 84  LDAA
 * 99F5  B1 4E F3  CMPA
 * 99F8  25 0B  BCS
 * 99FA  F6 4E F4  LDAB
 * 99FD  F7 08 64  STAB
 * 9A00  15 36 04  BCLR
 * 9A03  20 28  BRA
 * 9A05  14 36 04  BSET
 * 9A08  B6 08 82  LDAA
 * 9A0B  B1 08 85  CMPA
 * 9A0E  22 1D  BHI
 * 9A10  B6 08 64  LDAA
 * 9A13  27 06  BEQ
 * 9A15  4A  DECA
 * 9A16  B7 08 64  STAA
 * 9A19  20 12  BRA
 * 9A1B  12 36 80 07  BRSET
 * 9A1F  B6 08 66  LDAA
 * 9A22  27 23  BEQ
 * 9A24  20 32  BRA
 * 9A26  B6 08 67  LDAA
 * 9A29  27 1C  BEQ
 * 9A2B  20 2B  BRA
 * 9A2D  12 36 80 27  BRSET
 * 9A31  B6 08 66  LDAA
 * 9A34  BA 08 7A  ORAA
 * 9A37  BA 08 77  ORAA
 * 9A3A  26 1C  BNE
 * 9A3C  12 36 04 07  BRSET
 * 9A40  B6 4E 8F  LDAA
 * 9A43  85 01  BITA
 * 9A45  26 11  BNE
 * 9A47  12 3E 04 0D  BRSET
 * 9A4B  13 37 04 0F  BRCLR
 * 9A4F  FC 08 8B  LDD
 * 9A52  26 0A  BNE
 * 9A54  13 36 80 06  BRCLR
 * 9A58  15 36 08  BCLR
 * 9A5B  7E 9C 06  JMP
 * 9A5E  14 36 08  BSET
 * 9A61  13 36 10 08  BRCLR
 * 9A65  13 36 80 36  BRCLR
 * 9A69  4F  CLRA
 * 9A6A  5F  CLRB
 * 9A6B  20 20  BRA
 * 9A6D  B6 08 68  LDAA
 * 9A70  91 63  CMPA
 * 9A72  23 2B  BLS
 * 9A74  14 36 10  BSET
 * 9A77  3C  PSHX
 * 9A78  CE 50 51  LDX
 * 9A7B  C6 03  LDAB
 * 9A7D  D4 36  ANDB
 * 9A7F  3A  ABX
 * 9A80  A6 00  LDAA
 * 9A82  38  PULX
 * 9A83  F6 50 55  LDAB
 * 9A86  13 36 02 03  BRCLR
 * 9A8A  F6 50 56  LDAB
 * 9A8D  F7 08 69  STAB
 * 9A90  5F  CLRB
 * 9A91  18 E3 04  ADDD
 * 9A94  24 03  BCC
 * 9A96  CC FF FF  LDD
 * 9A99  18 ED 04  STD
 * 9A9C  7E 9B DA  JMP
 * 9A9F  B6 08 58  LDAA
 * 9AA2  81 28  CMPA
 * 9AA4  23 04  BLS
 * 9AA6  86 A0  LDAA
 * 9AA8  20 14  BRA
 * 9AAA  48  ASLA
 * 9AAB  81 20  CMPA
 * 9AAD  23 04  BLS
 * 9AAF  8B 50  ADDA
 * 9AB1  20 0B  BRA
 * 9AB3  48  ASLA
 * 9AB4  81 10  CMPA
 * 9AB6  23 04  BLS
 * 9AB8  8B 30  ADDA
 * 9ABA  20 02  BRA
 * 9ABC  48  ASLA
 * 9ABD  48  ASLA
 * 9ABE  3C  PSHX
 * 9ABF  12 36 80 0C  BRSET
 * 9AC3  CE 4F A8  LDX
 * 9AC6  12 36 02 0F  BRSET
 * 9ACA  CE 4F 92  LDX
 * 9ACD  20 0A  BRA
 * 9ACF  CE 4F B3  LDX
 * 9AD2  12 36 02 03  BRSET
 * 9AD6  CE 4F 9D  LDX
 * 9AD9  BD F4 C1  JSR
 * 9ADC  38  PULX
 * 9ADD  F6 08 58  LDAB
 * 9AE0  3D  MUL
 * 9AE1  18 ED 00  STD
 * 9AE4  12 36 80 66  BRSET
 * 9AE8  96 06  LDAA
 * 9AEA  B1 50 C2  CMPA
 * 9AED  23 27  BLS
 * 9AEF  B6 50 C3  LDAA
 * 9AF2  13 36 01 03  BRCLR
 * 9AF6  B6 50 C4  LDAA
 * 9AF9  18 A1 04  CMPA
 * 9AFC  24 18  BCC
 * 9AFE  12 3B 10 14  BRSET
 * 9B02  12 50 10 10  BRSET
 * 9B06  15 09 04  BCLR
 * 9B09  96 02  LDAA
 * 9B0B  B1 50 C6  CMPA
 * 9B0E  24 03  BCC
 * 9B10  7A 00 07  DEC
 * 9B13  7E 9C 06  JMP
 * 9B16  FC 08 8B  LDD
 * 9B19  1A 83 FF FF  CPD
 * 9B1D  27 5D  BEQ
 * 9B1F  A6 02  LDAA
 * 9B21  13 36 01 02  BRCLR
 * 9B25  A6 05  LDAA
 * 9B27  18 A1 04  CMPA
 * 9B2A  22 14  BHI
 * 9B2C  EC 06  LDD
 * 9B2E  1A A3 08  CPD
 * 9B31  24 0D  BCC
 * 9B33  18 E3 00  ADDD
 * 9B36  24 03  BCC
 * 9B38  CC FF FF  LDD
 * 9B3B  18 ED 02  STD
 * 9B3E  20 3C  BRA
 * 9B40  18 EC 04  LDD
 * 9B43  18 E3 00  ADDD
 * 9B46  24 03  BCC
 * 9B48  CC FF FF  LDD
 * 9B4B  7E 9B DA  JMP
 * 9B4E  B6 08 7B  LDAA
 * 9B51  27 13  BEQ
 * 9B53  18 A0 00  SUBA
 * 9B56  24 03  BCC
 * 9B58  4F  CLRA
 * 9B59  20 06  BRA
 * 9B5B  B1 08 7B  CMPA
 * 9B5E  26 01  BNE
 * 9B60  4A  DECA
 * 9B61  B7 08 7B  STAA
 * 9B64  20 16  BRA
 * 9B66  B6 08 6B  LDAA
 * 9B69  27 14  BEQ
 * 9B6B  18 A0 00  SUBA
 * 9B6E  24 03  BCC
 * 9B70  4F  CLRA
 * 9B71  20 06  BRA
 * 9B73  B1 08 6B  CMPA
 * 9B76  26 01  BNE
 * 9B78  4A  DECA
 * 9B79  B7 08 6B  STAA
 * 9B7C  7E 9C 06  JMP
 * 9B7F  18 EC 04  LDD
 * 9B82  18 A3 00  SUBD
 * 9B85  24 03  BCC
 * 9B87  CC 00 00  LDD
 * 9B8A  12 16 10 23  BRSET
 * 9B8E  3C  PSHX
 * 9B8F  CD EE 02  LDX
 * 9B92  38  PULX
 * 9B93  27 1C  BEQ
 * 9B95  37  PSHB
 * 9B96  E6 05  LDAB
 * 9B98  12 36 01 02  BRSET
 * 9B9C  E6 02  LDAB
 * 9B9E  11  CBA
 * 9B9F  33  PULB
 * 9BA0  24 38  BCC
 * 9BA2  18 EC 02  LDD
 * 9BA5  18 A3 00  SUBD
 * 9BA8  24 02  BCC
 * 9BAA  4F  CLRA
 * 9BAB  5F  CLRB
 * 9BAC  18 ED 02  STD
 * 9BAF  20 55  BRA
 * 9BB1  1A 83 00 00  CPD
 * 9BB5  26 23  BNE
 * 9BB7  12 09 40 1F  BRSET
 * 9BBB  36  PSHA
 * 9BBC  B6 08 58  LDAA
 * 9BBF  B1 50 C5  CMPA
 * 9BC2  23 15  BLS
 * 9BC4  12 3B 10 11  BRSET
 * 9BC8  12 50 10 0D  BRSET
 * 9BCC  15 09 04  BCLR
 * 9BCF  96 02  LDAA
 * 9BD1  B1 50 C6  CMPA
 * 9BD4  24 03  BCC
 * 9BD6  7C 00 07  INC
 * 9BD9  32  PULA
 * 9BDA  13 16 10 1B  BRCLR
 * 9BDE  37  PSHB
 * 9BDF  F6 4E B2  LDAB
 * 9BE2  12 36 02 03  BRSET
 * 9BE6  F6 4E B1  LDAB
 * 9BE9  13 36 01 03  BRCLR
 * 9BED  FB 4E B3  ADDB
 * 9BF0  11  CBA
 * 9BF1  25 03  BCS
 * 9BF3  33  PULB
 * 9BF4  20 03  BRA
 * 9BF6  17  TBA
 * 9BF7  33  PULB
 * 9BF8  5F  CLRB
 * 9BF9  18 ED 04  STD
 * 9BFC  13 36 01 04  BRCLR
 * 9C00  ED 03  STD
 * 9C02  20 02  BRA
 * 9C04  ED 00  STD
 * 9C06  18 EC 02  LDD
 * 9C09  ED 06  STD
 * 9C0B  FD 08 71  STD
 * 9C0E  EC 08  LDD
 * 9C10  FD 08 73  STD
 * 9C13  18 EC 04  LDD
 * 9C16  FD 08 62  STD
 * 9C19  C6 06  LDAB
 * 9C1B  18 3A  ABY
 * 9C1D  18 35  TYS
 * 9C1F  39  RTS
 */
