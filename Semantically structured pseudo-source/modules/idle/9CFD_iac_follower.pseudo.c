/* BMHM $31 — $9CFD–$9E98.
 * Preserve throttle and hot-start follower state, flow filtering and optional kicker contributions.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_follower_9CFD() {
L9CFD: A=nzv8(read8(0x01D9));
L9D00: A=asl8(A);
L9D01: if (C) goto L9D06;
L9D03: A=asl8(A);
L9D04: if (!C) goto L9D08;
L9D06: A=nzv8(0xFF);
L9D08: sub8(A,read8(0x0882));
L9D0B: if (C || Z) goto L9D33;
L9D0D: B=nzv8(read8(0x506E));
L9D10: if ((read8(0x0036) & 0x02) == 0) goto L9D2C;
L9D14: push8(A);
L9D15: A=nzv8(read8(0x0284));
L9D18: sub8(A,0x50);
L9D1A: if (C || Z) goto L9D1E;
L9D1C: A=nzv8(0x50);
L9D1E: A=asl8(A);
L9D1F: X=nzv16(0x5071);
L9D22: call_resident(0xF4C1,0x9D25);
L9D25: write8(0x0884,nzv8(A));
L9D28: A=pull8();
L9D29: B=nzv8(read8(0x506F));
L9D2C: sub8(A,B);
L9D2D: if (C || Z) goto L9D30;
L9D2F: A=nzv8(B);
L9D30: B=clear8();
L9D31: goto L9D6E;
L9D33: B=nzv8(read8(0x0884));
L9D36: if (Z) goto L9D3D;
L9D38: D=nzv16(read16(0x0882));
L9D3B: goto L9D6E;
L9D3D: push8(A);
L9D3E: if ((read8(0x0036) & 0x02) == 0x02) goto L9D47;
L9D42: A=nzv8(read8(0x5070));
L9D45: goto L9D57;
L9D47: A=nzv8(read8(0x0284));
L9D4A: sub8(A,0x50);
L9D4C: if (C || Z) goto L9D50;
L9D4E: A=nzv8(0x50);
L9D50: A=asl8(A);
L9D51: X=nzv16(0x507C);
L9D54: call_resident(0xF4C1,0x9D57);
L9D57: B=nzv8(read8(0x01C0));
L9D5A: sub8(B,read8(0x5088));
L9D5D: if (!C) goto L9D63;
L9D5F: B=nzv8(read8(0x5089));
L9D62: D=u16(A*B); C=bit(D,7);
L9D63: B=nzv8(A);
L9D64: if (!Z) goto L9D67;
L9D66: B=inc8(B);
L9D67: A=pull8();
L9D68: X=nzv16(read16(0x0882));
L9D6B: call_resident(0xF459,0x9D6E);
L9D6E: push8(B);
L9D6F: push8(A);
L9D70: if ((read8(0x0037) & 0x01) == 0x01) goto L9D8D;
L9D74: B=nzv8(read8(0x0282));
L9D77: sub8(B,read8(0x509A));
L9D7A: if (C) goto L9D8A;
L9D7C: sub8(B,read8(0x509B));
L9D7F: if (!C) goto L9D8A;
L9D81: X=nzv16(read16(0x00FD));
L9D83: sub16(X,read16(0x509C));
L9D86: if (!C && !Z) goto L9D8A;
L9D88: goto L9D8D;
L9D8A: write8(0x0037,nzv8(read8(0x0037) | 0x01));
L9D8D: if ((read8(0x0039) & 0x80) == 0x80) goto L9DCF;
L9D91: test8(read8(0x0884));
L9D94: if (!Z) goto L9DCF;
L9D96: if ((read8(0x0036) & 0x04) == 0x04) goto L9DCF;
L9D9A: if ((read8(0x0046) & 0x08) == 0) goto L9DAA;
L9D9E: B=nzv8(read8(0x4E8F));
L9DA1: nzv8(B & 0x02);
L9DA3: if (!Z) goto L9DAA;
L9DA5: write8(0x0039,nzv8(read8(0x0039) | 0x40));
L9DA8: goto L9DEC;
L9DAA: A=nzv8(read8(0x0283));
L9DAD: X=nzv16(0x508A);
L9DB0: call_resident(0xF4C1,0x9DB3);
L9DB3: B=clear8();
L9DB4: if ((read8(0x0037) & 0x01) == 0x01) goto L9DC5;
L9DB8: B=nzv8(read8(0x50A0));
L9DBB: D=u16(A*B); C=bit(D,7);
L9DBC: D=asld(D);
L9DBD: if (C) goto L9DC2;
L9DBF: D=asld(D);
L9DC0: if (!C) goto L9DC5;
L9DC2: D=nzv16(0xFFFF);
L9DC5: X=u16(SP+1);
L9DC6: sub16(D,read16(X));
L9DC9: if (C || Z) goto L9DDB;
L9DCB: write16(X,nzv16(D));
L9DCD: goto L9DDB;
L9DCF: B=nzv8(0xFF);
L9DD1: if ((read8(0x0036) & 0x04) == 0x04) goto L9DE9;
L9DD5: B=clear8();
L9DD6: write8(0x0037,nzv8(read8(0x0037) & 0xFD));
L9DD9: goto L9DE9;
L9DDB: B=nzv8(read8(0x0886));
L9DDE: sub8(B,read8(0x5097));
L9DE1: if (C) goto L9DE8;
L9DE3: write8(0x0037,nzv8(read8(0x0037) | 0x02));
L9DE6: goto L9DEC;
L9DE8: B=inc8(B);
L9DE9: write8(0x0886,nzv8(B));
L9DEC: A=pull8();
L9DED: B=pull8();
L9DEE: write8(0x0882,nzv8(A));
L9DF1: if (!Z) goto L9DF8;
L9DF3: sub8(B,0x28);
L9DF5: if (!C) goto L9DF8;
L9DF7: B=clear8();
L9DF8: write8(0x0883,nzv8(B));
L9DFB: A=sub8(A,read8(0x0885));
L9DFE: if (!C) goto L9E06;
L9E00: D=nzv16(0x0000);
L9E03: goto L9E95;
L9E06: if ((read8(0x0037) & 0x02) == 0) goto L9E1B;
L9E0A: push8(B);
L9E0B: push8(A);
L9E0C: X=u16(SP+1);
L9E0D: A=nzv8(read8(0x509E));
L9E10: if ((read8(0x0037) & 0x01) == 0) goto L9E17;
L9E14: A=nzv8(read8(0x509F));
L9E17: call_resident(0xF550,0x9E1A);
L9E1A: X=pull16();
L9E1B: push8(B);
L9E1C: push8(A);
L9E1D: A=nzv8(read8(0x0063));
L9E1F: X=nzv16(0x5064);
L9E22: call_resident(0xF4B6,0x9E25);
L9E25: X=u16(SP+1);
L9E26: call_resident(0xF550,0x9E29);
L9E29: X=pull16();
L9E2A: D=asld(D);
L9E2B: if (C) goto L9E30;
L9E2D: D=asld(D);
L9E2E: if (!C) goto L9E35;
L9E30: D=nzv16(0xFFFF);
L9E33: goto L9E4E;
L9E35: push8(B);
L9E36: push8(A);
L9E37: X=nzv16(0x5057);
L9E3A: A=nzv8(read8(0x0283));
L9E3D: call_resident(0xF4C1,0x9E40);
L9E40: X=u16(SP+1);
L9E41: call_resident(0xF550,0x9E44);
L9E44: X=pull16();
L9E45: D=asld(D);
L9E46: if (C) goto L9E4B;
L9E48: D=asld(D);
L9E49: if (!C) goto L9E4E;
L9E4B: D=nzv16(0xFFFF);
L9E4E: if ((read8(0x0037) & 0x01) == 0x01) goto L9E65;
L9E52: push8(B);
L9E53: push8(A);
L9E54: X=u16(SP+1);
L9E55: A=nzv8(read8(0x50A1));
L9E58: call_resident(0xF550,0x9E5B);
L9E5B: X=pull16();
L9E5C: D=asld(D);
L9E5D: if (C) goto L9E62;
L9E5F: D=asld(D);
L9E60: if (!C) goto L9E65;
L9E62: D=nzv16(0xFFFF);
L9E65: if ((read8(0x0039) & 0x80) == 0) goto L9E7D;
L9E69: push8(B);
L9E6A: push8(A);
L9E6B: X=pull16();
L9E6C: D=sub16(D,read16(0x0880));
L9E6F: if (!C) goto L9E75;
L9E71: B=neg8(B);
L9E72: A=add8(A,0x00,C);
L9E74: A=neg8(A);
L9E75: sub8(A,read8(0x5087));
L9E78: if (C) goto L9E98;
L9E7A: swap(D,X);
L9E7B: goto L9E95;
L9E7D: if ((read8(0x0046) & 0x08) == 0x08) goto L9E8A;
L9E81: if ((read8(0x0039) & 0x40) == 0) goto L9E8A;
L9E85: write8(0x0039,nzv8(read8(0x0039) & 0xBF));
L9E88: goto L9E95;
L9E8A: X=nzv16(read16(0x0880));
L9E8D: if (Z) goto L9E95;
L9E8F: sub16(D,read16(0x0880));
L9E93: if (!C) goto L9E98;
L9E95: write16(0x0880,nzv16(D));
L9E98: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9CFD  B6 01 D9  LDAA
 * 9D00  48  ASLA
 * 9D01  25 03  BCS
 * 9D03  48  ASLA
 * 9D04  24 02  BCC
 * 9D06  86 FF  LDAA
 * 9D08  B1 08 82  CMPA
 * 9D0B  23 26  BLS
 * 9D0D  F6 50 6E  LDAB
 * 9D10  13 36 02 18  BRCLR
 * 9D14  36  PSHA
 * 9D15  B6 02 84  LDAA
 * 9D18  81 50  CMPA
 * 9D1A  23 02  BLS
 * 9D1C  86 50  LDAA
 * 9D1E  48  ASLA
 * 9D1F  CE 50 71  LDX
 * 9D22  BD F4 C1  JSR
 * 9D25  B7 08 84  STAA
 * 9D28  32  PULA
 * 9D29  F6 50 6F  LDAB
 * 9D2C  11  CBA
 * 9D2D  23 01  BLS
 * 9D2F  17  TBA
 * 9D30  5F  CLRB
 * 9D31  20 3B  BRA
 * 9D33  F6 08 84  LDAB
 * 9D36  27 05  BEQ
 * 9D38  FC 08 82  LDD
 * 9D3B  20 31  BRA
 * 9D3D  36  PSHA
 * 9D3E  12 36 02 05  BRSET
 * 9D42  B6 50 70  LDAA
 * 9D45  20 10  BRA
 * 9D47  B6 02 84  LDAA
 * 9D4A  81 50  CMPA
 * 9D4C  23 02  BLS
 * 9D4E  86 50  LDAA
 * 9D50  48  ASLA
 * 9D51  CE 50 7C  LDX
 * 9D54  BD F4 C1  JSR
 * 9D57  F6 01 C0  LDAB
 * 9D5A  F1 50 88  CMPB
 * 9D5D  24 04  BCC
 * 9D5F  F6 50 89  LDAB
 * 9D62  3D  MUL
 * 9D63  16  TAB
 * 9D64  26 01  BNE
 * 9D66  5C  INCB
 * 9D67  32  PULA
 * 9D68  FE 08 82  LDX
 * 9D6B  BD F4 59  JSR
 * 9D6E  37  PSHB
 * 9D6F  36  PSHA
 * 9D70  12 37 01 19  BRSET
 * 9D74  F6 02 82  LDAB
 * 9D77  F1 50 9A  CMPB
 * 9D7A  25 0E  BCS
 * 9D7C  F1 50 9B  CMPB
 * 9D7F  24 09  BCC
 * 9D81  DE FD  LDX
 * 9D83  BC 50 9C  CPX
 * 9D86  22 02  BHI
 * 9D88  20 03  BRA
 * 9D8A  14 37 01  BSET
 * 9D8D  12 39 80 3E  BRSET
 * 9D91  7D 08 84  TST
 * 9D94  26 39  BNE
 * 9D96  12 36 04 35  BRSET
 * 9D9A  13 46 08 0C  BRCLR
 * 9D9E  F6 4E 8F  LDAB
 * 9DA1  C5 02  BITB
 * 9DA3  26 05  BNE
 * 9DA5  14 39 40  BSET
 * 9DA8  20 42  BRA
 * 9DAA  B6 02 83  LDAA
 * 9DAD  CE 50 8A  LDX
 * 9DB0  BD F4 C1  JSR
 * 9DB3  5F  CLRB
 * 9DB4  12 37 01 0D  BRSET
 * 9DB8  F6 50 A0  LDAB
 * 9DBB  3D  MUL
 * 9DBC  05  ASLD
 * 9DBD  25 03  BCS
 * 9DBF  05  ASLD
 * 9DC0  24 03  BCC
 * 9DC2  CC FF FF  LDD
 * 9DC5  30  TSX
 * 9DC6  1A A3 00  CPD
 * 9DC9  23 10  BLS
 * 9DCB  ED 00  STD
 * 9DCD  20 0C  BRA
 * 9DCF  C6 FF  LDAB
 * 9DD1  12 36 04 14  BRSET
 * 9DD5  5F  CLRB
 * 9DD6  15 37 02  BCLR
 * 9DD9  20 0E  BRA
 * 9DDB  F6 08 86  LDAB
 * 9DDE  F1 50 97  CMPB
 * 9DE1  25 05  BCS
 * 9DE3  14 37 02  BSET
 * 9DE6  20 04  BRA
 * 9DE8  5C  INCB
 * 9DE9  F7 08 86  STAB
 * 9DEC  32  PULA
 * 9DED  33  PULB
 * 9DEE  B7 08 82  STAA
 * 9DF1  26 05  BNE
 * 9DF3  C1 28  CMPB
 * 9DF5  24 01  BCC
 * 9DF7  5F  CLRB
 * 9DF8  F7 08 83  STAB
 * 9DFB  B0 08 85  SUBA
 * 9DFE  24 06  BCC
 * 9E00  CC 00 00  LDD
 * 9E03  7E 9E 95  JMP
 * 9E06  13 37 02 11  BRCLR
 * 9E0A  37  PSHB
 * 9E0B  36  PSHA
 * 9E0C  30  TSX
 * 9E0D  B6 50 9E  LDAA
 * 9E10  13 37 01 03  BRCLR
 * 9E14  B6 50 9F  LDAA
 * 9E17  BD F5 50  JSR
 * 9E1A  38  PULX
 * 9E1B  37  PSHB
 * 9E1C  36  PSHA
 * 9E1D  96 63  LDAA
 * 9E1F  CE 50 64  LDX
 * 9E22  BD F4 B6  JSR
 * 9E25  30  TSX
 * 9E26  BD F5 50  JSR
 * 9E29  38  PULX
 * 9E2A  05  ASLD
 * 9E2B  25 03  BCS
 * 9E2D  05  ASLD
 * 9E2E  24 05  BCC
 * 9E30  CC FF FF  LDD
 * 9E33  20 19  BRA
 * 9E35  37  PSHB
 * 9E36  36  PSHA
 * 9E37  CE 50 57  LDX
 * 9E3A  B6 02 83  LDAA
 * 9E3D  BD F4 C1  JSR
 * 9E40  30  TSX
 * 9E41  BD F5 50  JSR
 * 9E44  38  PULX
 * 9E45  05  ASLD
 * 9E46  25 03  BCS
 * 9E48  05  ASLD
 * 9E49  24 03  BCC
 * 9E4B  CC FF FF  LDD
 * 9E4E  12 37 01 13  BRSET
 * 9E52  37  PSHB
 * 9E53  36  PSHA
 * 9E54  30  TSX
 * 9E55  B6 50 A1  LDAA
 * 9E58  BD F5 50  JSR
 * 9E5B  38  PULX
 * 9E5C  05  ASLD
 * 9E5D  25 03  BCS
 * 9E5F  05  ASLD
 * 9E60  24 03  BCC
 * 9E62  CC FF FF  LDD
 * 9E65  13 39 80 14  BRCLR
 * 9E69  37  PSHB
 * 9E6A  36  PSHA
 * 9E6B  38  PULX
 * 9E6C  B3 08 80  SUBD
 * 9E6F  24 04  BCC
 * 9E71  50  NEGB
 * 9E72  89 00  ADCA
 * 9E74  40  NEGA
 * 9E75  B1 50 87  CMPA
 * 9E78  25 1E  BCS
 * 9E7A  8F  XGDX
 * 9E7B  20 18  BRA
 * 9E7D  12 46 08 09  BRSET
 * 9E81  13 39 40 05  BRCLR
 * 9E85  15 39 40  BCLR
 * 9E88  20 0B  BRA
 * 9E8A  FE 08 80  LDX
 * 9E8D  27 06  BEQ
 * 9E8F  1A B3 08 80  CPD
 * 9E93  24 03  BCC
 * 9E95  FD 08 80  STD
 * 9E98  39  RTS
 */
