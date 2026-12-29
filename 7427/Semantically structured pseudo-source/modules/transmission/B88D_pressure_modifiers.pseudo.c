/* BMHM $31 — $B88D–$B91C.
 * Preserve coolant/kickdown addition, enrichment and knock gates, and MAT floor/cap order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_modifiers_B88D() {
LB88D: if ((read8(0x0083) & 0x02) == 0) goto LB89A;
LB891: if ((read8(0x0084) & 0x02) == 0) goto LB89A;
LB895: write8(0x0085,nzv8(read8(0x0085) | 0x40));
LB898: goto LB8A1;
LB89A: if ((read8(0x0083) & 0x02) == 0x02) goto LB8A1;
LB89E: write8(0x0085,nzv8(read8(0x0085) & 0xBF));
LB8A1: if ((read8(0x0083) & 0x02) == 0) goto LB8BF;
LB8A5: if ((read8(0x0085) & 0x40) == 0) goto LB8BF;
LB8A9: if ((read8(0x0087) & 0x04) == 0) goto LB8BF;
LB8AD: B=nzv8(read8(0x00D9));
LB8AF: B=dec8(B);
LB8B0: if (N) goto LB8BF;
LB8B2: X=nzv16(0x5F16);
LB8B5: X=u16(X+B);
LB8B6: B=nzv8(read8(X));
LB8B8: A=add8(A,B);
LB8B9: if (!V) goto LB8BF;
LB8BB: A=nzv8(0x7F);
LB8BD: A=add8(A,0x00,C);
LB8BF: if ((read8(0x009C) & 0x04) == 0) goto LB8D6;
LB8C3: B=nzv8(A);
LB8C4: A=nzv8(read8(0x01AC));
LB8C7: X=nzv16(0x5F30);
LB8CA: call_resident(0xF4C1,0xB8CD);
LB8CD: A=sub8(A,0x80);
LB8CF: A=add8(A,B);
LB8D0: if (!V) goto LB8D6;
LB8D2: A=nzv8(0x7F);
LB8D4: A=add8(A,0x00,C);
LB8D6: test8(A);
LB8D7: if (!N) goto LB8DA;
LB8D9: A=clear8();
LB8DA: B=nzv8(read8(0x00D9));
LB8DC: sub8(B,0x03);
LB8DE: if (Z) goto LB8F8;
LB8E0: push8(A);
LB8E1: A=clear8();
LB8E2: B=nzv8(read8(0x0844));
LB8E5: swap(D,X);
LB8E6: A=clear8();
LB8E7: B=nzv8(read8(0x5F0C));
LB8EA: fdiv();
LB8EB: swap(D,X);
LB8EC: B=nzv8(read8(0x020C));
LB8EF: D=u16(A*B); C=bit(D,7);
LB8F0: A=add8(A,0x00,C);
LB8F2: B=nzv8(A);
LB8F3: A=pull8();
LB8F4: A=sub8(A,B);
LB8F5: if (!C) goto LB8F8;
LB8F7: A=clear8();
LB8F8: B=nzv8(A);
LB8F9: A=nzv8(read8(0x022F));
LB8FC: A=sub8(A,0x30);
LB8FE: if (C) goto LB907;
LB900: A=asl8(A);
LB901: if (!C) goto LB908;
LB903: A=nzv8(0xFF);
LB905: goto LB908;
LB907: A=clear8();
LB908: X=nzv16(0x5F41);
LB90B: call_resident(0xF4C1,0xB90E);
LB90E: A=sub8(A,0x80);
LB910: A=add8(A,B);
LB911: if (V) goto LB917;
LB913: if (N) goto LB91B;
LB915: goto LB91C;
LB917: A=nzv8(0x7F);
LB919: goto LB91C;
LB91B: A=clear8();
LB91C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B88D  13 83 02 09  BRCLR
 * B891  13 84 02 05  BRCLR
 * B895  14 85 40  BSET
 * B898  20 07  BRA
 * B89A  12 83 02 03  BRSET
 * B89E  15 85 40  BCLR
 * B8A1  13 83 02 1A  BRCLR
 * B8A5  13 85 40 16  BRCLR
 * B8A9  13 87 04 12  BRCLR
 * B8AD  D6 D9  LDAB
 * B8AF  5A  DECB
 * B8B0  2B 0D  BMI
 * B8B2  CE 5F 16  LDX
 * B8B5  3A  ABX
 * B8B6  E6 00  LDAB
 * B8B8  1B  ABA
 * B8B9  28 04  BVC
 * B8BB  86 7F  LDAA
 * B8BD  89 00  ADCA
 * B8BF  13 9C 04 13  BRCLR
 * B8C3  16  TAB
 * B8C4  B6 01 AC  LDAA
 * B8C7  CE 5F 30  LDX
 * B8CA  BD F4 C1  JSR
 * B8CD  80 80  SUBA
 * B8CF  1B  ABA
 * B8D0  28 04  BVC
 * B8D2  86 7F  LDAA
 * B8D4  89 00  ADCA
 * B8D6  4D  TSTA
 * B8D7  2A 01  BPL
 * B8D9  4F  CLRA
 * B8DA  D6 D9  LDAB
 * B8DC  C1 03  CMPB
 * B8DE  27 18  BEQ
 * B8E0  36  PSHA
 * B8E1  4F  CLRA
 * B8E2  F6 08 44  LDAB
 * B8E5  8F  XGDX
 * B8E6  4F  CLRA
 * B8E7  F6 5F 0C  LDAB
 * B8EA  03  FDIV
 * B8EB  8F  XGDX
 * B8EC  F6 02 0C  LDAB
 * B8EF  3D  MUL
 * B8F0  89 00  ADCA
 * B8F2  16  TAB
 * B8F3  32  PULA
 * B8F4  10  SBA
 * B8F5  24 01  BCC
 * B8F7  4F  CLRA
 * B8F8  16  TAB
 * B8F9  B6 02 2F  LDAA
 * B8FC  80 30  SUBA
 * B8FE  25 07  BCS
 * B900  48  ASLA
 * B901  24 05  BCC
 * B903  86 FF  LDAA
 * B905  20 01  BRA
 * B907  4F  CLRA
 * B908  CE 5F 41  LDX
 * B90B  BD F4 C1  JSR
 * B90E  80 80  SUBA
 * B910  1B  ABA
 * B911  29 04  BVS
 * B913  2B 06  BMI
 * B915  20 05  BRA
 * B917  86 7F  LDAA
 * B919  20 01  BRA
 * B91B  4F  CLRA
 * B91C  39  RTS
 */
