/* BMHM $31 — $F86E–$F8E5.
 * Give a pending companion its wire slot only within the payload window. Retain pointer format dispatch and captured word order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_next_F86E() {
LF86E: if ((read8(0x003B) & 0x80) == 0x80) goto LF8D4;
LF872: if ((read8(u16(X+0x03)) & 0x80) == 0x80) goto LF881;
LF876: if ((read8(u16(X+0x03)) & 0x40) == 0x40) goto LF88C;
LF87A: X=nzv16(read16(u16(X+0x05)));
LF87C: X=u16(X+B);
LF87D: A=nzv8(read8(X));
LF87F: transfer(0xF8E6);
LF881: if ((read8(0x0042) & 0x03) == 0) goto LF886;
LF885: B=dec8(B);
LF886: B=asl8(B);
LF887: X=u16(X+B);
LF888: X=nzv16(read16(u16(X+0x09)));
LF88A: goto LF8B8;
LF88C: B=dec8(B);
LF88D: X=nzv16(read16(u16(X+0x05)));
LF88F: push8(B);
LF890: A=nzv8(read8(0x038E));
LF893: B=nzv8(read8(0x0364));
LF896: sub8(B,0xF4);
LF898: if (Z) goto LF8A2;
LF89A: A=nzv8(read8(0x0399));
LF89D: sub8(B,0xF5);
LF89F: if (Z) goto LF8A2;
LF8A1: A=clear8();
LF8A2: B=pull8();
LF8A3: sub8(A,0x02);
LF8A5: if (Z) goto LF8B4;
LF8A7: B=asl8(B);
LF8A8: B=inc8(B);
LF8A9: sub8(A,0x04);
LF8AB: if (!Z) goto LF8AF;
LF8AD: B=add8(B,0x0A);
LF8AF: X=u16(X+B);
LF8B0: X=nzv16(read16(X));
LF8B2: goto LF8B8;
LF8B4: X=inc16_z(X);
LF8B5: X=nzv16(read16(X));
LF8B7: X=u16(X+B);
LF8B8: sub16(X,0x1000);
LF8BB: if (C) goto LF8DC;
LF8BD: sub16(X,0x3FFF);
LF8C0: if (!C && !Z) goto LF8DC;
LF8C2: swap(D,X);
LF8C3: if ((read8(0x0050) & 0x08) == 0x08) goto LF8C9;
LF8C7: A=nzv8(A & 0xCF);
LF8C9: swap(D,X);
LF8CA: D=nzv16(read16(X));
LF8CC: write8(0x0366,nzv8(B));
LF8CF: write8(0x003B,nzv8(read8(0x003B) | 0x80));
LF8D2: transfer(0xF8E6);
LF8D4: write8(0x003B,nzv8(read8(0x003B) & 0x7F));
LF8D7: A=nzv8(read8(0x0366));
LF8DA: transfer(0xF8E6);
LF8DC: A=nzv8(read8(X));
LF8DE: transfer(0xF8E6);
LF8E0: if (!Z) transfer(0xF8F4);
LF8E2: A=nzv8(read8(0x0361));
LF8E5: A=neg8(A);
    transfer(0xF8E6); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F86E  12 3B 80 62  BRSET
 * F872  1E 03 80 0B  BRSET
 * F876  1E 03 40 12  BRSET
 * F87A  EE 05  LDX
 * F87C  3A  ABX
 * F87D  A6 00  LDAA
 * F87F  20 65  BRA
 * F881  13 42 03 01  BRCLR
 * F885  5A  DECB
 * F886  58  ASLB
 * F887  3A  ABX
 * F888  EE 09  LDX
 * F88A  20 2C  BRA
 * F88C  5A  DECB
 * F88D  EE 05  LDX
 * F88F  37  PSHB
 * F890  B6 03 8E  LDAA
 * F893  F6 03 64  LDAB
 * F896  C1 F4  CMPB
 * F898  27 08  BEQ
 * F89A  B6 03 99  LDAA
 * F89D  C1 F5  CMPB
 * F89F  27 01  BEQ
 * F8A1  4F  CLRA
 * F8A2  33  PULB
 * F8A3  81 02  CMPA
 * F8A5  27 0D  BEQ
 * F8A7  58  ASLB
 * F8A8  5C  INCB
 * F8A9  81 04  CMPA
 * F8AB  26 02  BNE
 * F8AD  CB 0A  ADDB
 * F8AF  3A  ABX
 * F8B0  EE 00  LDX
 * F8B2  20 04  BRA
 * F8B4  08  INX
 * F8B5  EE 00  LDX
 * F8B7  3A  ABX
 * F8B8  8C 10 00  CPX
 * F8BB  25 1F  BCS
 * F8BD  8C 3F FF  CPX
 * F8C0  22 1A  BHI
 * F8C2  8F  XGDX
 * F8C3  12 50 08 02  BRSET
 * F8C7  84 CF  ANDA
 * F8C9  8F  XGDX
 * F8CA  EC 00  LDD
 * F8CC  F7 03 66  STAB
 * F8CF  14 3B 80  BSET
 * F8D2  20 12  BRA
 * F8D4  15 3B 80  BCLR
 * F8D7  B6 03 66  LDAA
 * F8DA  20 0A  BRA
 * F8DC  A6 00  LDAA
 * F8DE  20 06  BRA
 * F8E0  26 12  BNE
 * F8E2  B6 03 61  LDAA
 * F8E5  40  NEGA
 */
