/* BMHM $31 — $8A92–$8C35.
 * Use the retained vehicle-speed magnitude before the later BLM task can refresh it.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state power_enrichment_8A92() {
L8A92: A=nzv8(read8(0x0284));
L8A95: sub8(A,read8(0x4921));
L8A98: if (!C) goto L8AAA;
L8A9A: A=nzv8(read8(0x01D9));
L8A9D: sub8(A,read8(0x4922));
L8AA0: if (!C && !Z) goto L8AAA;
L8AA2: write8(0x003D,nzv8(read8(0x003D) | 0x01));
L8AA5: clear_memory8(0x0263);
L8AA8: goto L8AB9;
L8AAA: A=nzv8(read8(0x0263));
L8AAD: sub8(A,read8(0x4923));
L8AB0: if (!C) goto L8AB9;
L8AB2: A=inc8(A);
L8AB3: write8(0x0263,nzv8(A));
L8AB6: write8(0x003D,nzv8(read8(0x003D) | 0x01));
L8AB9: B=nzv8(0x20);
L8ABB: X=nzv16(0x4C5A);
L8ABE: A=nzv8(read8(0x0062));
L8AC0: call_resident(0xF49A,0x8AC3);
L8AC3: write8(0x01E0,nzv8(A));
L8AC6: X=nzv16(0x4C7F);
L8AC9: A=nzv8(read8(0x0062));
L8ACB: call_resident(0xF49A,0x8ACE);
L8ACE: write8(0x01E1,nzv8(A));
L8AD1: X=nzv16(0x4C64);
L8AD4: A=nzv8(read8(0x0062));
L8AD6: call_resident(0xF49A,0x8AD9);
L8AD9: write8(0x01E2,nzv8(A));
L8ADC: B=nzv8(A);
L8ADD: if ((read8(0x003D) & 0x20) == 0) goto L8AE7;
L8AE1: B=sub8(B,read8(0x4917));
L8AE4: if (!C) goto L8AE7;
L8AE6: B=clear8();
L8AE7: sub8(B,read8(0x01D9));
L8AEA: if (C) goto L8AEF;
L8AEC: goto L8BFC;
L8AEF: if ((read8(0x003F) & 0x20) == 0x20) goto L8B51;
L8AF3: A=nzv8(read8(0x0063));
L8AF5: A=sub8(A,read8(0x0065));
L8AF7: if (!C) goto L8AFA;
L8AF9: A=clear8();
L8AFA: sub8(A,read8(0x4914));
L8AFD: if (C || Z) goto L8B05;
L8AFF: write8(0x003F,nzv8(read8(0x003F) | 0x20));
L8B02: goto L8B51;
L8B05: B=nzv8(read8(0x0006));
L8B07: sub8(B,read8(0x4916));
L8B0A: if (!C && !Z) goto L8B51;
L8B0C: sub8(B,read8(0x4915));
L8B0F: if (C || Z) goto L8B51;
L8B11: B=nzv8(read8(0x4918));
L8B14: sub8(B,read8(0x0062));
L8B16: if (C || Z) goto L8B51;
L8B18: A=nzv8(read8(0x01E3));
L8B1B: B=nzv8(read8(0x01D9));
L8B1E: B=sub8(B,read8(0x01DB));
L8B21: if (C) goto L8B26;
L8B23: sub8(A,B);
L8B24: if (C || Z) goto L8B4E;
L8B26: A=nzv8(read8(0x01CD));
L8B29: sub8(A,read8(0x0062));
L8B2B: if (C || Z) goto L8B34;
L8B2D: if ((read8(0x003D) & 0x20) == 0x20) goto L8B34;
L8B31: goto L8BFC;
L8B34: if ((read8(0x003D) & 0x01) == 0x01) goto L8B3B;
L8B38: goto L8BF3;
L8B3B: B=nzv8(read8(0x0277));
L8B3E: sub8(B,read8(0x491A));
L8B41: B=inc8(B);
L8B42: if (C) goto L8B57;
L8B44: B=nzv8(read8(0x0278));
L8B47: B=add8(B,read8(0x491B));
L8B4A: if (!C) goto L8B53;
L8B4C: goto L8B51;
L8B4E: write8(0x003F,nzv8(read8(0x003F) | 0x20));
L8B51: B=nzv8(0xFF);
L8B53: write8(0x0278,nzv8(B));
L8B56: B=clear8();
L8B57: write8(0x0277,nzv8(B));
L8B5A: write8(0x003D,nzv8(read8(0x003D) | 0x20));
L8B5D: X=nzv16(0x4C6E);
L8B60: A=nzv8(read8(0x0062));
L8B62: call_resident(0xF4C1,0x8B65);
L8B65: B=nzv8(A);
L8B66: A=nzv8(read8(0x0269));
L8B69: sub8(A,read8(0x491D));
L8B6C: if (!C && !Z) goto L8BC1;
L8B6E: A=nzv8(read8(0x0002));
L8B70: sub8(A,0x07);
L8B72: if (!Z) goto L8B77;
L8B74: write8(0x0269,inc8(read8(0x0269)));
L8B77: A=nzv8(read8(0x0062));
L8B79: sub8(A,read8(0x4918));
L8B7C: if (!C) goto L8BC1;
L8B7E: A=nzv8(read8(0x0006));
L8B80: sub8(A,read8(0x491E));
L8B83: if (!C && !Z) goto L8BC1;
L8B85: sub8(A,read8(0x4915));
L8B88: if (C || Z) goto L8BC1;
L8B8A: A=nzv8(read8(0x01D9));
L8B8D: sub8(A,read8(0x01E0));
L8B90: if (!C && !Z) goto L8BC1;
L8B92: A=sub8(A,read8(0x01E2));
L8B95: if (!C) goto L8B99;
L8B97: A=nzv8(0x00);
L8B99: push8(B);
L8B9A: push8(A);
L8B9B: A=nzv8(read8(0x01E0));
L8B9E: A=sub8(A,read8(0x01E2));
L8BA1: if (!C) goto L8BA5;
L8BA3: A=nzv8(0x00);
L8BA5: B=clear8();
L8BA6: swap(D,X);
L8BA7: A=pull8();
L8BA8: B=clear8();
L8BA9: fdiv();
L8BAA: swap(D,X);
L8BAB: B=nzv8(read8(0x4925));
L8BAE: D=u16(A*B); C=bit(D,7);
L8BAF: A=add8(A,0x00,C);
L8BB1: B=nzv8(A);
L8BB2: A=nzv8(read8(0x4925));
L8BB5: A=sub8(A,B);
L8BB6: if (!C) goto L8BBA;
L8BB8: A=nzv8(0x00);
L8BBA: B=pull8();
L8BBB: A=add8(A,B);
L8BBC: if (!C) goto L8BC0;
L8BBE: A=nzv8(0xFF);
L8BC0: B=nzv8(A);
L8BC1: A=nzv8(read8(0x0006));
L8BC3: sub8(A,read8(0x491C));
L8BC6: if (!C && !Z) goto L8BDD;
L8BC8: A=nzv8(read8(0x0062));
L8BCA: sub8(A,read8(0x491F));
L8BCD: if (!C) goto L8BDD;
L8BCF: A=nzv8(read8(0x0284));
L8BD2: sub8(A,read8(0x4920));
L8BD5: if (!C) goto L8BDD;
L8BD7: B=sub8(B,read8(0x4924));
L8BDA: if (!C) goto L8BDD;
L8BDC: B=clear8();
L8BDD: A=nzv8(read8(0x024A));
L8BE0: A=sub8(A,B);
L8BE1: if (C || Z) transfer(0x8C38);
L8BE3: B=nzv8(read8(0x0278));
L8BE6: D=u16(A*B); C=bit(D,7);
L8BE7: A=add8(A,0x00,C);
L8BE9: B=nzv8(A);
L8BEA: A=nzv8(read8(0x024A));
L8BED: A=sub8(A,B);
L8BEE: write8(0x024A,nzv8(A));
L8BF1: transfer(0x8C38);
L8BF3: D=nzv16(read16(0x0818));
L8BF6: sub16(D,read16(0x4926));
L8BFA: if (!C) goto L8C0D;
L8BFC: B=nzv8(read8(0x0276));
L8BFF: sub8(B,read8(0x4919));
L8C02: B=inc8(B);
L8C03: if (C) goto L8C29;
L8C05: clear_memory8(0x0278);
L8C08: clear_memory8(0x0269);
L8C0B: goto L8C32;
L8C0D: B=nzv8(read8(0x0276));
L8C10: if (!Z) goto L8C18;
L8C12: write8(0x003D,nzv8(read8(0x003D) | 0x01));
L8C15: goto L8B56;
L8C18: A=nzv8(read8(0x01D9));
L8C1B: sub8(A,read8(0x01E0));
L8C1E: if (C || Z) goto L8C28;
L8C20: B=sub8(B,read8(0x01E1));
L8C23: if (!C) goto L8C29;
L8C25: B=clear8();
L8C26: goto L8C29;
L8C28: B=dec8(B);
L8C29: A=nzv8(read8(0x0002));
L8C2B: sub8(A,0x17);
L8C2D: if (!Z) goto L8C32;
L8C2F: write8(0x0276,nzv8(B));
L8C32: write8(0x003D,nzv8(read8(0x003D) & 0xDE));
L8C35: write8(0x003F,nzv8(read8(0x003F) & 0xDF));
    transfer(0x8C38); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8A92  B6 02 84  LDAA
 * 8A95  B1 49 21  CMPA
 * 8A98  24 10  BCC
 * 8A9A  B6 01 D9  LDAA
 * 8A9D  B1 49 22  CMPA
 * 8AA0  22 08  BHI
 * 8AA2  14 3D 01  BSET
 * 8AA5  7F 02 63  CLR
 * 8AA8  20 0F  BRA
 * 8AAA  B6 02 63  LDAA
 * 8AAD  B1 49 23  CMPA
 * 8AB0  24 07  BCC
 * 8AB2  4C  INCA
 * 8AB3  B7 02 63  STAA
 * 8AB6  14 3D 01  BSET
 * 8AB9  C6 20  LDAB
 * 8ABB  CE 4C 5A  LDX
 * 8ABE  96 62  LDAA
 * 8AC0  BD F4 9A  JSR
 * 8AC3  B7 01 E0  STAA
 * 8AC6  CE 4C 7F  LDX
 * 8AC9  96 62  LDAA
 * 8ACB  BD F4 9A  JSR
 * 8ACE  B7 01 E1  STAA
 * 8AD1  CE 4C 64  LDX
 * 8AD4  96 62  LDAA
 * 8AD6  BD F4 9A  JSR
 * 8AD9  B7 01 E2  STAA
 * 8ADC  16  TAB
 * 8ADD  13 3D 20 06  BRCLR
 * 8AE1  F0 49 17  SUBB
 * 8AE4  24 01  BCC
 * 8AE6  5F  CLRB
 * 8AE7  F1 01 D9  CMPB
 * 8AEA  25 03  BCS
 * 8AEC  7E 8B FC  JMP
 * 8AEF  12 3F 20 5E  BRSET
 * 8AF3  96 63  LDAA
 * 8AF5  90 65  SUBA
 * 8AF7  24 01  BCC
 * 8AF9  4F  CLRA
 * 8AFA  B1 49 14  CMPA
 * 8AFD  23 06  BLS
 * 8AFF  14 3F 20  BSET
 * 8B02  7E 8B 51  JMP
 * 8B05  D6 06  LDAB
 * 8B07  F1 49 16  CMPB
 * 8B0A  22 45  BHI
 * 8B0C  F1 49 15  CMPB
 * 8B0F  23 40  BLS
 * 8B11  F6 49 18  LDAB
 * 8B14  D1 62  CMPB
 * 8B16  23 39  BLS
 * 8B18  B6 01 E3  LDAA
 * 8B1B  F6 01 D9  LDAB
 * 8B1E  F0 01 DB  SUBB
 * 8B21  25 03  BCS
 * 8B23  11  CBA
 * 8B24  23 28  BLS
 * 8B26  B6 01 CD  LDAA
 * 8B29  91 62  CMPA
 * 8B2B  23 07  BLS
 * 8B2D  12 3D 20 03  BRSET
 * 8B31  7E 8B FC  JMP
 * 8B34  12 3D 01 03  BRSET
 * 8B38  7E 8B F3  JMP
 * 8B3B  F6 02 77  LDAB
 * 8B3E  F1 49 1A  CMPB
 * 8B41  5C  INCB
 * 8B42  25 13  BCS
 * 8B44  F6 02 78  LDAB
 * 8B47  FB 49 1B  ADDB
 * 8B4A  24 07  BCC
 * 8B4C  20 03  BRA
 * 8B4E  14 3F 20  BSET
 * 8B51  C6 FF  LDAB
 * 8B53  F7 02 78  STAB
 * 8B56  5F  CLRB
 * 8B57  F7 02 77  STAB
 * 8B5A  14 3D 20  BSET
 * 8B5D  CE 4C 6E  LDX
 * 8B60  96 62  LDAA
 * 8B62  BD F4 C1  JSR
 * 8B65  16  TAB
 * 8B66  B6 02 69  LDAA
 * 8B69  B1 49 1D  CMPA
 * 8B6C  22 53  BHI
 * 8B6E  96 02  LDAA
 * 8B70  81 07  CMPA
 * 8B72  26 03  BNE
 * 8B74  7C 02 69  INC
 * 8B77  96 62  LDAA
 * 8B79  B1 49 18  CMPA
 * 8B7C  24 43  BCC
 * 8B7E  96 06  LDAA
 * 8B80  B1 49 1E  CMPA
 * 8B83  22 3C  BHI
 * 8B85  B1 49 15  CMPA
 * 8B88  23 37  BLS
 * 8B8A  B6 01 D9  LDAA
 * 8B8D  B1 01 E0  CMPA
 * 8B90  22 2F  BHI
 * 8B92  B0 01 E2  SUBA
 * 8B95  24 02  BCC
 * 8B97  86 00  LDAA
 * 8B99  37  PSHB
 * 8B9A  36  PSHA
 * 8B9B  B6 01 E0  LDAA
 * 8B9E  B0 01 E2  SUBA
 * 8BA1  24 02  BCC
 * 8BA3  86 00  LDAA
 * 8BA5  5F  CLRB
 * 8BA6  8F  XGDX
 * 8BA7  32  PULA
 * 8BA8  5F  CLRB
 * 8BA9  03  FDIV
 * 8BAA  8F  XGDX
 * 8BAB  F6 49 25  LDAB
 * 8BAE  3D  MUL
 * 8BAF  89 00  ADCA
 * 8BB1  16  TAB
 * 8BB2  B6 49 25  LDAA
 * 8BB5  10  SBA
 * 8BB6  24 02  BCC
 * 8BB8  86 00  LDAA
 * 8BBA  33  PULB
 * 8BBB  1B  ABA
 * 8BBC  24 02  BCC
 * 8BBE  86 FF  LDAA
 * 8BC0  16  TAB
 * 8BC1  96 06  LDAA
 * 8BC3  B1 49 1C  CMPA
 * 8BC6  22 15  BHI
 * 8BC8  96 62  LDAA
 * 8BCA  B1 49 1F  CMPA
 * 8BCD  24 0E  BCC
 * 8BCF  B6 02 84  LDAA
 * 8BD2  B1 49 20  CMPA
 * 8BD5  24 06  BCC
 * 8BD7  F0 49 24  SUBB
 * 8BDA  24 01  BCC
 * 8BDC  5F  CLRB
 * 8BDD  B6 02 4A  LDAA
 * 8BE0  10  SBA
 * 8BE1  23 55  BLS
 * 8BE3  F6 02 78  LDAB
 * 8BE6  3D  MUL
 * 8BE7  89 00  ADCA
 * 8BE9  16  TAB
 * 8BEA  B6 02 4A  LDAA
 * 8BED  10  SBA
 * 8BEE  B7 02 4A  STAA
 * 8BF1  20 45  BRA
 * 8BF3  FC 08 18  LDD
 * 8BF6  1A B3 49 26  CPD
 * 8BFA  24 11  BCC
 * 8BFC  F6 02 76  LDAB
 * 8BFF  F1 49 19  CMPB
 * 8C02  5C  INCB
 * 8C03  25 24  BCS
 * 8C05  7F 02 78  CLR
 * 8C08  7F 02 69  CLR
 * 8C0B  20 25  BRA
 * 8C0D  F6 02 76  LDAB
 * 8C10  26 06  BNE
 * 8C12  14 3D 01  BSET
 * 8C15  7E 8B 56  JMP
 * 8C18  B6 01 D9  LDAA
 * 8C1B  B1 01 E0  CMPA
 * 8C1E  23 08  BLS
 * 8C20  F0 01 E1  SUBB
 * 8C23  24 04  BCC
 * 8C25  5F  CLRB
 * 8C26  20 01  BRA
 * 8C28  5A  DECB
 * 8C29  96 02  LDAA
 * 8C2B  81 17  CMPA
 * 8C2D  26 03  BNE
 * 8C2F  F7 02 76  STAB
 * 8C32  15 3D 21  BCLR
 * 8C35  15 3F 20  BCLR
 */
