/* BMHM $31 — $8C73–$8D9B.
 * Select or hold a BLM cell, validate retained contents and preserve table reset.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state blm_selection_8C73() {
L8C73: A=nzv8(read8(0x0002));
L8C75: sub8(A,0x9F);
L8C77: if (!Z) goto L8C8E;
L8C79: D=nzv16(read16(0x0284));
L8C7C: D=sub16(D,read16(0x081A));
L8C7F: if (!C) goto L8C85;
L8C81: A=neg8(A);
L8C82: B=neg8(B);
L8C83: A=sub8_with_borrow(A,0x00,C);
L8C85: write16(0x0818,nzv16(D));
L8C88: D=nzv16(read16(0x0284));
L8C8B: write16(0x081A,nzv16(D));
L8C8E: write8(0x003D,nzv8(read8(0x003D) & 0xFB));
L8C91: A=nzv8(read8(0x48F6));
L8C94: nzv8(A & 0x01);
L8C96: if (Z) goto L8CCB;
L8C98: B=nzv8(read8(0x01D9));
L8C9B: sub8(B,read8(0x48DA));
L8C9E: if (!C) goto L8CCB;
L8CA0: B=nzv8(read8(0x0284));
L8CA3: sub8(B,read8(0x48D9));
L8CA6: if (!C) goto L8CCB;
L8CA8: B=nzv8(0x10);
L8CAA: nzv8(A & 0x02);
L8CAC: if (Z) goto L8CB3;
L8CAE: if ((read8(0x0041) & 0x10) == 0) goto L8CB3;
L8CB2: B=inc8(B);
L8CB3: nzv8(A & 0x04);
L8CB5: if (Z) goto L8CBD;
L8CB7: if ((read8(0x0041) & 0x20) == 0) goto L8CBD;
L8CBB: B=add8(B,0x02);
L8CBD: if ((read8(0x0051) & 0x01) == 0) goto L8CC3;
L8CC1: B=nzv8(0x14);
L8CC3: sub8(B,read8(0x0247));
L8CC6: if (Z) goto L8D3A;
L8CC8: goto L8D73;
L8CCB: B=nzv8(read8(0x0247));
L8CCE: sub8(B,0x10);
L8CD0: if (!C) goto L8D3C;
L8CD2: B=nzv8(B & 0x03);
L8CD4: X=nzv16(0x48EE);
L8CD7: X=u16(X+B);
L8CD8: X=dec16_z(X);
L8CD9: test8(B);
L8CDA: if (Z) goto L8CEB;
L8CDC: A=nzv8(read8(X));
L8CDE: A=sub8(A,read8(0x48F4));
L8CE1: if (C) goto L8CE7;
L8CE3: sub8(A,read8(0x0062));
L8CE5: if (!C && !Z) goto L8D3C;
L8CE7: sub8(B,0x03);
L8CE9: if (Z) goto L8CF6;
L8CEB: A=nzv8(read8(u16(X+0x01)));
L8CED: A=add8(A,read8(0x48F4));
L8CF0: if (C) goto L8CF6;
L8CF2: sub8(A,read8(0x0062));
L8CF4: if (C) goto L8D3C;
L8CF6: B=nzv8(read8(0x0247));
L8CF9: B=nzv8(B & 0x0C);
L8CFB: B=lsr8(B);
L8CFC: B=lsr8(B);
L8CFD: X=nzv16(0x48F1);
L8D00: X=u16(X+B);
L8D01: X=dec16_z(X);
L8D02: test8(B);
L8D03: if (Z) goto L8D21;
L8D05: A=nzv8(read8(X));
L8D07: A=sub8(A,read8(0x48F5));
L8D0A: if (C) goto L8D1D;
L8D0C: Y=nzv16(0x400E);
L8D10: sub8(A,read8(0x01CF));
L8D13: if ((read8(Y) & 0x01) == 0x01) goto L8D1B;
L8D18: sub8(A,read8(0x01C0));
L8D1B: if (!C && !Z) goto L8D3C;
L8D1D: sub8(B,0x03);
L8D1F: if (Z) goto L8D37;
L8D21: A=nzv8(read8(u16(X+0x01)));
L8D23: A=add8(A,read8(0x48F5));
L8D26: if (C) goto L8D37;
L8D28: sub8(A,read8(0x01CF));
L8D2B: X=nzv16(0x400E);
L8D2E: if ((read8(X) & 0x01) == 0x01) goto L8D35;
L8D32: sub8(A,read8(0x01C0));
L8D35: if (C) goto L8D3C;
L8D37: B=nzv8(read8(0x0247));
L8D3A: goto L8D79;
L8D3C: B=clear8();
L8D3D: A=nzv8(read8(0x0062));
L8D3F: sub8(A,read8(0x48EE));
L8D42: if (C) goto L8D51;
L8D44: B=inc8(B);
L8D45: sub8(A,read8(0x48EF));
L8D48: if (C) goto L8D51;
L8D4A: B=inc8(B);
L8D4B: sub8(A,read8(0x48F0));
L8D4E: if (C) goto L8D51;
L8D50: B=inc8(B);
L8D51: A=nzv8(read8(0x01CF));
L8D54: X=nzv16(0x400E);
L8D57: if ((read8(X) & 0x01) == 0x01) goto L8D5E;
L8D5B: A=nzv8(read8(0x01C0));
L8D5E: sub8(A,read8(0x48F1));
L8D61: if (C) goto L8D73;
L8D63: B=add8(B,0x04);
L8D65: sub8(A,read8(0x48F2));
L8D68: if (C) goto L8D73;
L8D6A: B=add8(B,0x04);
L8D6C: sub8(A,read8(0x48F3));
L8D6F: if (C) goto L8D73;
L8D71: B=add8(B,0x04);
L8D73: write8(0x003D,nzv8(read8(0x003D) | 0x0C));
L8D76: write8(0x006E,nzv8(read8(0x006E) | 0x01));
L8D79: X=nzv16(0x02B3);
L8D7C: X=u16(X+B);
L8D7D: A=nzv8(read8(X));
L8D7F: sub8(A,read8(0x48FC));
L8D82: if (!C && !Z) goto L8D92;
L8D84: sub8(B,0x10);
L8D86: if (C) goto L8D8D;
L8D88: sub8(A,read8(0x48FA));
L8D8B: goto L8D90;
L8D8D: sub8(A,read8(0x48F9));
L8D90: if (!C) goto L8D98;
L8D92: write8(0x0046,nzv8(read8(0x0046) | 0x40));
L8D95: call_resident(0xF280,0x8D98);
L8D98: write8(0x0248,nzv8(A));
L8D9B: write8(0x0247,nzv8(B));
    transfer(0x8D9E); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8C73  96 02  LDAA
 * 8C75  81 9F  CMPA
 * 8C77  26 15  BNE
 * 8C79  FC 02 84  LDD
 * 8C7C  B3 08 1A  SUBD
 * 8C7F  24 04  BCC
 * 8C81  40  NEGA
 * 8C82  50  NEGB
 * 8C83  82 00  SBCA
 * 8C85  FD 08 18  STD
 * 8C88  FC 02 84  LDD
 * 8C8B  FD 08 1A  STD
 * 8C8E  15 3D 04  BCLR
 * 8C91  B6 48 F6  LDAA
 * 8C94  85 01  BITA
 * 8C96  27 33  BEQ
 * 8C98  F6 01 D9  LDAB
 * 8C9B  F1 48 DA  CMPB
 * 8C9E  24 2B  BCC
 * 8CA0  F6 02 84  LDAB
 * 8CA3  F1 48 D9  CMPB
 * 8CA6  24 23  BCC
 * 8CA8  C6 10  LDAB
 * 8CAA  85 02  BITA
 * 8CAC  27 05  BEQ
 * 8CAE  13 41 10 01  BRCLR
 * 8CB2  5C  INCB
 * 8CB3  85 04  BITA
 * 8CB5  27 06  BEQ
 * 8CB7  13 41 20 02  BRCLR
 * 8CBB  CB 02  ADDB
 * 8CBD  13 51 01 02  BRCLR
 * 8CC1  C6 14  LDAB
 * 8CC3  F1 02 47  CMPB
 * 8CC6  27 72  BEQ
 * 8CC8  7E 8D 73  JMP
 * 8CCB  F6 02 47  LDAB
 * 8CCE  C1 10  CMPB
 * 8CD0  24 6A  BCC
 * 8CD2  C4 03  ANDB
 * 8CD4  CE 48 EE  LDX
 * 8CD7  3A  ABX
 * 8CD8  09  DEX
 * 8CD9  5D  TSTB
 * 8CDA  27 0F  BEQ
 * 8CDC  A6 00  LDAA
 * 8CDE  B0 48 F4  SUBA
 * 8CE1  25 04  BCS
 * 8CE3  91 62  CMPA
 * 8CE5  22 55  BHI
 * 8CE7  C1 03  CMPB
 * 8CE9  27 0B  BEQ
 * 8CEB  A6 01  LDAA
 * 8CED  BB 48 F4  ADDA
 * 8CF0  25 04  BCS
 * 8CF2  91 62  CMPA
 * 8CF4  25 46  BCS
 * 8CF6  F6 02 47  LDAB
 * 8CF9  C4 0C  ANDB
 * 8CFB  54  LSRB
 * 8CFC  54  LSRB
 * 8CFD  CE 48 F1  LDX
 * 8D00  3A  ABX
 * 8D01  09  DEX
 * 8D02  5D  TSTB
 * 8D03  27 1C  BEQ
 * 8D05  A6 00  LDAA
 * 8D07  B0 48 F5  SUBA
 * 8D0A  25 11  BCS
 * 8D0C  18 CE 40 0E  LDY
 * 8D10  B1 01 CF  CMPA
 * 8D13  18 1E 00 01 03  BRSET
 * 8D18  B1 01 C0  CMPA
 * 8D1B  22 1F  BHI
 * 8D1D  C1 03  CMPB
 * 8D1F  27 16  BEQ
 * 8D21  A6 01  LDAA
 * 8D23  BB 48 F5  ADDA
 * 8D26  25 0F  BCS
 * 8D28  B1 01 CF  CMPA
 * 8D2B  CE 40 0E  LDX
 * 8D2E  1E 00 01 03  BRSET
 * 8D32  B1 01 C0  CMPA
 * 8D35  25 05  BCS
 * 8D37  F6 02 47  LDAB
 * 8D3A  20 3D  BRA
 * 8D3C  5F  CLRB
 * 8D3D  96 62  LDAA
 * 8D3F  B1 48 EE  CMPA
 * 8D42  25 0D  BCS
 * 8D44  5C  INCB
 * 8D45  B1 48 EF  CMPA
 * 8D48  25 07  BCS
 * 8D4A  5C  INCB
 * 8D4B  B1 48 F0  CMPA
 * 8D4E  25 01  BCS
 * 8D50  5C  INCB
 * 8D51  B6 01 CF  LDAA
 * 8D54  CE 40 0E  LDX
 * 8D57  1E 00 01 03  BRSET
 * 8D5B  B6 01 C0  LDAA
 * 8D5E  B1 48 F1  CMPA
 * 8D61  25 10  BCS
 * 8D63  CB 04  ADDB
 * 8D65  B1 48 F2  CMPA
 * 8D68  25 09  BCS
 * 8D6A  CB 04  ADDB
 * 8D6C  B1 48 F3  CMPA
 * 8D6F  25 02  BCS
 * 8D71  CB 04  ADDB
 * 8D73  14 3D 0C  BSET
 * 8D76  14 6E 01  BSET
 * 8D79  CE 02 B3  LDX
 * 8D7C  3A  ABX
 * 8D7D  A6 00  LDAA
 * 8D7F  B1 48 FC  CMPA
 * 8D82  22 0E  BHI
 * 8D84  C1 10  CMPB
 * 8D86  25 05  BCS
 * 8D88  B1 48 FA  CMPA
 * 8D8B  20 03  BRA
 * 8D8D  B1 48 F9  CMPA
 * 8D90  24 06  BCC
 * 8D92  14 46 40  BSET
 * 8D95  BD F2 80  JSR
 * 8D98  B7 02 48  STAA
 * 8D9B  F7 02 47  STAB
 */
