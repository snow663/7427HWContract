/* BMHM $31 — B0E4..B1AB;73 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/transmission/transmission_throttle.c;pseudo-source/src/math/lag16.c;pseudo-source/src/math/lag8.c
 * Finding: Legacy ordered transactions largely agree. Diagnostic path selects default, existing filter state, or 01AA target; normal path admits downward TPS-zero filter including equality with different gain 5B25. Speed-delta learning can skip snapshot at B14A; increment wraps before cap and affects only high byte. Two overlapping word copies must occur in order. Signed publication clamps by V and live C, then re-biases. Kickdown threshold selection reads 5D22 first, then conditionally 5D21; clears flag before requalification.
 * Open scope: F436/F459 exact nested ABI, diagnostic and TPS/speed alias ownership, asynchronous read changes and scheduler/IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state transmission_throttle_B0E4()
{
    X=nzv16(0x5B00); // B0E4
    if(read8(0x0098)&1) goto L_B114; // B0E7
    if(read8(u16(X+0x2B))&1) { // B0EB
        if(!(read8(u16(X+0x34))&1)) { // B0EF
            A=nzv8(read8(0x0162));
            if(!Z) goto L_B105; // B0F3/B0F6
        }
    }
    if(!(read8(u16(X+0x2C))&0x80)) goto L_B116; // B0F8
    if(read8(u16(X+0x35))&0x80) goto L_B116; // B0FC
    A=nzv8(read8(0x0163)); if(Z) goto L_B116; // B100/B103
L_B105:
    X=nzv16(0x5D02);
    if(!(read8(X)&1)) goto L_B111; // B108
    A=nzv8(read8(0x01AA)); goto L_B178; // B10C/B10F
L_B111:
    goto L_B182; // JMP
L_B114:
    goto L_B172; // BRA
L_B116:
    A=nzv8(read8(0x00A6)); compare8(A,read8(0x02F6));
    if(C||Z) { // B11B
        B=nzv8(0x80); X=nzv16(read16(0x02F6)); Y=nzv16(0x5B25);
        call_resident(0xF436,0xB129); write16(0x02F6,nzv16(D)); // B11D..B129
    }
    A=nzv8(read8(0x00F7)); A=sub8(A,read8(0x00D7)); // B12C/B12E
    if(C) { // B130
        write8(0x009A,nzv8(read8(0x009A)&0xFB)); goto L_B160; // B132/B135
    }
    if(read8(0x009A)&4) goto L_B160; // B137
    if(read8(0x0018)&2) goto L_B160; // B13B
    if(read8(0x0018)&1) goto L_B160; // B13F
    if(!(read8(0x009C)&1)) goto L_B160; // B143
    compare8(A,read8(0x5B2A)); if(C||Z) goto L_B164; // B147/B14A
    A=nzv8(read8(0x02F6)); A=add8(A,read8(0x5B29),0); // B14C/B14F
    compare8(A,read8(0x5B24)); if(!(C||Z)) A=nzv8(read8(0x5B24)); // B152..B157
    store8_nzv(0x02F6,A); write8(0x009A,nzv8(read8(0x009A)|4)); // B15A/B15D
L_B160:
    A=nzv8(read8(0x00D7)); store8_nzv(0x00F7,A); // B160/B162
L_B164:
    D=nzv16(read16(0x01A8)); write16(0x01A9,nzv16(D));
    D=nzv16(read16(0x01A6)); write16(0x01A7,nzv16(D)); // B164..B16D
    goto L_B178; // B170
L_B172:
    A=nzv8(read8(0x5B22)); B=clear8(); goto L_B180; // B172..B176
L_B178:
    X=nzv16(read16(0x00B0)); B=nzv8(read8(0x5B28));
    call_resident(0xF459,0xB180); // B178..B17D
L_B180:
    write16(0x00B0,nzv16(D));
L_B182:
    A=nzv8(read8(0x00B0)); A=sub8(A,0x80);
    A=add8(A,read8(0x0101),0); // B182..B186
    if(V) { A=nzv8(0x7F); A=add8(A,0,C); } // B189..B18D
    A=add8(A,0x80,0); store8_nzv(0x00B2,A); // B18F/B191
    B=nzv8(read8(0x5D22)); // B193
    if(!(read8(0x009C)&0x10)) B=nzv8(read8(0x5D21)); // B196/B19A
    write8(0x009C,nzv8(read8(0x009C)&0xEF)); // B19D
    compare8(B,read8(0x00B0)); // B1A0
    if(C) { // B1A2
        if(!(read8(0x009F)&4)) write8(0x009C,nzv8(read8(0x009C)|0x10)); // B1A4/B1A8
    }
    PC=pull16(); transfer(PC); // B1AB
}

/* Exact reviewed PC/byte anchors:
 * B0E4  CE 5B 00  LDX
 * B0E7  12 98 01 29  BRSET
 * B0EB  1F 2B 01 09  BRCLR
 * B0EF  1E 34 01 05  BRSET
 * B0F3  B6 01 62  LDAA
 * B0F6  26 0D  BNE
 * B0F8  1F 2C 80 1A  BRCLR
 * B0FC  1E 35 80 16  BRSET
 * B100  B6 01 63  LDAA
 * B103  27 11  BEQ
 * B105  CE 5D 02  LDX
 * B108  1F 00 01 05  BRCLR
 * B10C  B6 01 AA  LDAA
 * B10F  20 67  BRA
 * B111  7E B1 82  JMP
 * B114  20 5C  BRA
 * B116  96 A6  LDAA
 * B118  B1 02 F6  CMPA
 * B11B  22 0F  BHI
 * B11D  C6 80  LDAB
 * B11F  FE 02 F6  LDX
 * B122  18 CE 5B 25  LDY
 * B126  BD F4 36  JSR
 * B129  FD 02 F6  STD
 * B12C  96 F7  LDAA
 * B12E  90 D7  SUBA
 * B130  24 05  BCC
 * B132  15 9A 04  BCLR
 * B135  20 29  BRA
 * B137  12 9A 04 25  BRSET
 * B13B  12 18 02 21  BRSET
 * B13F  12 18 01 1D  BRSET
 * B143  13 9C 01 19  BRCLR
 * B147  B1 5B 2A  CMPA
 * B14A  23 18  BLS
 * B14C  B6 02 F6  LDAA
 * B14F  BB 5B 29  ADDA
 * B152  B1 5B 24  CMPA
 * B155  23 03  BLS
 * B157  B6 5B 24  LDAA
 * B15A  B7 02 F6  STAA
 * B15D  14 9A 04  BSET
 * B160  96 D7  LDAA
 * B162  97 F7  STAA
 * B164  FC 01 A8  LDD
 * B167  FD 01 A9  STD
 * B16A  FC 01 A6  LDD
 * B16D  FD 01 A7  STD
 * B170  20 06  BRA
 * B172  B6 5B 22  LDAA
 * B175  5F  CLRB
 * B176  20 08  BRA
 * B178  DE B0  LDX
 * B17A  F6 5B 28  LDAB
 * B17D  BD F4 59  JSR
 * B180  DD B0  STD
 * B182  96 B0  LDAA
 * B184  80 80  SUBA
 * B186  BB 01 01  ADDA
 * B189  28 04  BVC
 * B18B  86 7F  LDAA
 * B18D  89 00  ADCA
 * B18F  8B 80  ADDA
 * B191  97 B2  STAA
 * B193  F6 5D 22  LDAB
 * B196  12 9C 10 03  BRSET
 * B19A  F6 5D 21  LDAB
 * B19D  15 9C 10  BCLR
 * B1A0  D1 B0  CMPB
 * B1A2  24 07  BCC
 * B1A4  12 9F 04 03  BRSET
 * B1A8  14 9C 10  BSET
 * B1AB  39  RTS
 */
