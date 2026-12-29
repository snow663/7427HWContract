/* BMHM $31 — $7DF1–$7E4C.
 * TPS snapshots before normalization and fault substitution. Oxygen gain and
 * the ordered lower/upper window precede the lag. Governor output, when
 * enabled, precedes the fresh MAP read and the density store.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state fuel_input_prefix_7DF1() {
L7DF1: A=nzv8(read8(0x01D9));
L7DF4: write8(0x01DA,nzv8(A));
L7DF7: call_resident(0xB1CF,0x7DFA);
L7DFA: if (read8(0x0098) & 0x01) goto L7E03;
L7DFE: write8(0x01D9,nzv8(A));
L7E01: goto L7E09;
L7E03: A=nzv8(read8(0x5B23));
L7E06: write8(0x01D9,nzv8(A));
L7E09: B=nzv8(read8(0x48BD));
L7E0C: if (read8(0x0050) & 0x80) goto L7E1A;
L7E10: A=nzv8(read8(0x027B));
L7E13: X=nzv16(0x4D05);
L7E16: call_resident(0xF4C1,0x7E19);
L7E19: B=nzv8(A);
L7E1A: A=nzv8(read8(0x48BB));
L7E1D: sub8(A,read8(0x01D5));
L7E20: if (!C && !Z) goto L7E2D;
L7E22: A=nzv8(read8(0x48BC));
L7E25: sub8(A,read8(0x01D5));
L7E28: if (C) goto L7E2D;
L7E2A: A=nzv8(read8(0x01D5));
L7E2D: X=nzv16(read16(0x01D2));
L7E30: call_resident(0xF459,0x7E33);
L7E33: write16(0x01D2,nzv16(D));
L7E36: A=nzv8(read8(0x400F));
L7E39: A=nzv8(A & 0x01);
L7E3B: if (Z) goto L7E40;
L7E3D: call_resident(0x90D3,0x7E40);
L7E40: B=nzv8(read8(0x01C6));
L7E43: A=clear8();
L7E44: X=nzv16(0x02B6);
L7E47: fdiv();
L7E48: swap(D,X);
L7E49: D=add16(D,0x0A59);
L7E4C: write16(0x0257,nzv16(D));
    transfer(0x7E4F); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7DF1  B6 01 D9  LDAA
 * 7DF4  B7 01 DA  STAA
 * 7DF7  BD B1 CF  JSR
 * 7DFA  12 98 01 05  BRSET
 * 7DFE  B7 01 D9  STAA
 * 7E01  20 06  BRA
 * 7E03  B6 5B 23  LDAA
 * 7E06  B7 01 D9  STAA
 * 7E09  F6 48 BD  LDAB
 * 7E0C  12 50 80 0A  BRSET
 * 7E10  B6 02 7B  LDAA
 * 7E13  CE 4D 05  LDX
 * 7E16  BD F4 C1  JSR
 * 7E19  16  TAB
 * 7E1A  B6 48 BB  LDAA
 * 7E1D  B1 01 D5  CMPA
 * 7E20  22 0B  BHI
 * 7E22  B6 48 BC  LDAA
 * 7E25  B1 01 D5  CMPA
 * 7E28  25 03  BCS
 * 7E2A  B6 01 D5  LDAA
 * 7E2D  FE 01 D2  LDX
 * 7E30  BD F4 59  JSR
 * 7E33  FD 01 D2  STD
 * 7E36  B6 40 0F  LDAA
 * 7E39  84 01  ANDA
 * 7E3B  27 03  BEQ
 * 7E3D  BD 90 D3  JSR
 * 7E40  F6 01 C6  LDAB
 * 7E43  4F  CLRA
 * 7E44  CE 02 B6  LDX
 * 7E47  03  FDIV
 * 7E48  8F  XGDX
 * 7E49  C3 0A 59  ADDD
 * 7E4C  FD 02 57  STD
 */
