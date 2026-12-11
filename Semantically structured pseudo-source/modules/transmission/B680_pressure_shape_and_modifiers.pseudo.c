/* BMHM $31 — $B680–$B6E6.
 * Add shift shape, apply timed reduction and conditional downshift correction, then environmental and barometric modifiers.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_shape_and_modifiers_B680() {
LB680: push8(A);
LB681: call_resident(0xBCC6,0xB684);
LB684: B=pull8();
LB685: A=add8(A,B);
LB686: if (!V) goto LB68C;
LB688: A=nzv8(0x7F);
LB68A: A=add8(A,0x00,C);
LB68C: call_resident(0xBC77,0xB68F);
LB68F: if ((read8(0x0083) & 0x10) == 0) goto LB6B9;
LB693: B=nzv8(read8(0x00D9));
LB695: if ((read8(0x009F) & 0x06) == 0) goto LB6A1;
LB699: B=add8(B,0x03);
LB69B: if ((read8(0x009F) & 0x02) == 0x02) goto LB6A1;
LB69F: B=add8(B,0x03);
LB6A1: X=nzv16(0xB97F);
LB6A4: B=asl8(B);
LB6A5: X=u16(X+B);
LB6A6: X=nzv16(read16(X));
LB6A8: if (Z) goto LB6B9;
LB6AA: B=nzv8(A);
LB6AB: A=nzv8(read8(0x00D7));
LB6AD: call_resident(0xF4A4,0xB6B0);
LB6B0: A=sub8(A,0x80);
LB6B2: A=add8(A,B);
LB6B3: if (!V) goto LB6B9;
LB6B5: A=nzv8(0x7F);
LB6B7: A=add8(A,0x00,C);
LB6B9: call_resident(0xB88D,0xB6BC);
LB6BC: push8(A);
LB6BD: B=nzv8(read8(0x00D9));
LB6BF: if ((read8(0x0083) & 0x10) == 0) goto LB6C4;
LB6C3: B=inc8(B);
LB6C4: A=clear8();
LB6C5: B=dec8(B);
LB6C6: if (N) goto LB6D6;
LB6C8: B=asl8(B);
LB6C9: X=nzv16(0xB999);
LB6CC: X=u16(X+B);
LB6CD: X=nzv16(read16(X));
LB6CF: if (Z) goto LB6D6;
LB6D1: A=nzv8(read8(0x00B2));
LB6D3: call_resident(0xF4C1,0xB6D6);
LB6D6: push8(A);
LB6D7: X=u16(SP+1);
LB6D8: call_resident(0xD969,0xB6DB);
LB6DB: SP=u16(SP+1);
LB6DC: D=add16(D,0x0080);
LB6DF: B=pull8();
LB6E0: D=u16(A*B); C=bit(D,7);
LB6E1: D=asld(D);
LB6E2: if (V) goto LB6E6;
LB6E4: if (!N) transfer(0xB6E8);
LB6E6: A=nzv8(0x7F);
    transfer(0xB6E8); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * B680  36  PSHA
 * B681  BD BC C6  JSR
 * B684  33  PULB
 * B685  1B  ABA
 * B686  28 04  BVC
 * B688  86 7F  LDAA
 * B68A  89 00  ADCA
 * B68C  BD BC 77  JSR
 * B68F  13 83 10 26  BRCLR
 * B693  D6 D9  LDAB
 * B695  13 9F 06 08  BRCLR
 * B699  CB 03  ADDB
 * B69B  12 9F 02 02  BRSET
 * B69F  CB 03  ADDB
 * B6A1  CE B9 7F  LDX
 * B6A4  58  ASLB
 * B6A5  3A  ABX
 * B6A6  EE 00  LDX
 * B6A8  27 0F  BEQ
 * B6AA  16  TAB
 * B6AB  96 D7  LDAA
 * B6AD  BD F4 A4  JSR
 * B6B0  80 80  SUBA
 * B6B2  1B  ABA
 * B6B3  28 04  BVC
 * B6B5  86 7F  LDAA
 * B6B7  89 00  ADCA
 * B6B9  BD B8 8D  JSR
 * B6BC  36  PSHA
 * B6BD  D6 D9  LDAB
 * B6BF  13 83 10 01  BRCLR
 * B6C3  5C  INCB
 * B6C4  4F  CLRA
 * B6C5  5A  DECB
 * B6C6  2B 0E  BMI
 * B6C8  58  ASLB
 * B6C9  CE B9 99  LDX
 * B6CC  3A  ABX
 * B6CD  EE 00  LDX
 * B6CF  27 05  BEQ
 * B6D1  96 B2  LDAA
 * B6D3  BD F4 C1  JSR
 * B6D6  36  PSHA
 * B6D7  30  TSX
 * B6D8  BD D9 69  JSR
 * B6DB  31  INS
 * B6DC  C3 00 80  ADDD
 * B6DF  33  PULB
 * B6E0  3D  MUL
 * B6E1  05  ASLD
 * B6E2  29 02  BVS
 * B6E4  2A 02  BPL
 * B6E6  86 7F  LDAA
 */
