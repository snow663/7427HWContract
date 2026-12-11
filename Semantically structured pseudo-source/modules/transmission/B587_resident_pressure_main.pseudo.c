/* BMHM $31 — $B587–$B5FD.
 * Handle absolute service then select the base surface from pattern and speed carry. Apply the shift and adaptive offsets before the temperature lookup.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_pressure_main_B587() {
LB587: A=nzv8(read8(0x0111));
LB58A: if (Z) goto LB58F;
LB58C: transfer(0xB88A);
LB58F: B=nzv8(read8(0x009F));
LB591: B=nzv8(B & 0x06);
LB593: X=nzv16(0xB961);
LB596: A=clear8();
LB597: if ((read8(0x00A2) & 0x20) == 0x20) goto LB59D;
LB59B: A=nzv8(read8(0x00D7));
LB59D: A=asl8(A);
LB59E: if (!C) goto LB5A3;
LB5A0: X=nzv16(0xB967);
LB5A3: X=u16(X+B);
LB5A4: X=nzv16(read16(X));
LB5A6: B=nzv8(A);
LB5A7: A=nzv8(read8(0x00B2));
LB5A9: call_resident(0xF4DE,0xB5AC);
LB5AC: B=nzv8(read8(0x00D9));
LB5AE: B=dec8(B);
LB5AF: if ((read8(0x0083) & 0x10) == 0) goto LB5B4;
LB5B3: B=inc8(B);
LB5B4: if (N) goto LB5E3;
LB5B6: push8(A);
LB5B7: X=nzv16(0x0115);
LB5BA: X=u16(X+B);
LB5BB: A=nzv8(read8(X));
LB5BD: if (!Z) goto LB5DB;
LB5BF: if ((read8(0x009F) & 0x06) == 0) goto LB5CB;
LB5C3: B=add8(B,0x03);
LB5C5: if ((read8(0x009F) & 0x02) == 0x02) goto LB5CB;
LB5C9: B=add8(B,0x03);
LB5CB: X=nzv16(0xB96D);
LB5CE: B=asl8(B);
LB5CF: X=u16(X+B);
LB5D0: X=nzv16(read16(X));
LB5D2: if (Z) goto LB5DB;
LB5D4: A=nzv8(read8(0x00B2));
LB5D6: call_resident(0xF4C1,0xB5D9);
LB5D9: A=sub8(A,0x80);
LB5DB: B=pull8();
LB5DC: A=add8(A,B);
LB5DD: if (!V) goto LB5E3;
LB5DF: A=nzv8(0x7F);
LB5E1: A=add8(A,0x00,C);
LB5E3: push8(A);
LB5E4: call_resident(0xB91D,0xB5E7);
LB5E7: B=pull8();
LB5E8: A=asr8(A);
LB5E9: A=asr8(A);
LB5EA: A=asr8(A);
LB5EB: A=add8(A,B);
LB5EC: if (!V) goto LB5F2;
LB5EE: A=nzv8(0x7F);
LB5F0: A=add8(A,0x00,C);
LB5F2: X=nzv16(0xB991);
LB5F5: B=nzv8(read8(0x00D9));
LB5F7: B=asl8(B);
LB5F8: X=u16(X+B);
LB5F9: X=nzv16(read16(X));
LB5FB: if (!Z) transfer(0xB600);
LB5FD: transfer(0xB680);
}

/* Exact reviewed PC/byte anchors:
 * B587  B6 01 11  LDAA
 * B58A  27 03  BEQ
 * B58C  7E B8 8A  JMP
 * B58F  D6 9F  LDAB
 * B591  C4 06  ANDB
 * B593  CE B9 61  LDX
 * B596  4F  CLRA
 * B597  12 A2 20 02  BRSET
 * B59B  96 D7  LDAA
 * B59D  48  ASLA
 * B59E  24 03  BCC
 * B5A0  CE B9 67  LDX
 * B5A3  3A  ABX
 * B5A4  EE 00  LDX
 * B5A6  16  TAB
 * B5A7  96 B2  LDAA
 * B5A9  BD F4 DE  JSR
 * B5AC  D6 D9  LDAB
 * B5AE  5A  DECB
 * B5AF  13 83 10 01  BRCLR
 * B5B3  5C  INCB
 * B5B4  2B 2D  BMI
 * B5B6  36  PSHA
 * B5B7  CE 01 15  LDX
 * B5BA  3A  ABX
 * B5BB  A6 00  LDAA
 * B5BD  26 1C  BNE
 * B5BF  13 9F 06 08  BRCLR
 * B5C3  CB 03  ADDB
 * B5C5  12 9F 02 02  BRSET
 * B5C9  CB 03  ADDB
 * B5CB  CE B9 6D  LDX
 * B5CE  58  ASLB
 * B5CF  3A  ABX
 * B5D0  EE 00  LDX
 * B5D2  27 07  BEQ
 * B5D4  96 B2  LDAA
 * B5D6  BD F4 C1  JSR
 * B5D9  80 80  SUBA
 * B5DB  33  PULB
 * B5DC  1B  ABA
 * B5DD  28 04  BVC
 * B5DF  86 7F  LDAA
 * B5E1  89 00  ADCA
 * B5E3  36  PSHA
 * B5E4  BD B9 1D  JSR
 * B5E7  33  PULB
 * B5E8  47  ASRA
 * B5E9  47  ASRA
 * B5EA  47  ASRA
 * B5EB  1B  ABA
 * B5EC  28 04  BVC
 * B5EE  86 7F  LDAA
 * B5F0  89 00  ADCA
 * B5F2  CE B9 91  LDX
 * B5F5  D6 D9  LDAB
 * B5F7  58  ASLB
 * B5F8  3A  ABX
 * B5F9  EE 00  LDX
 * B5FB  26 03  BNE
 * B5FD  7E B6 80  JMP
 */
