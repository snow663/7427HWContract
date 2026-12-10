/* BMHM $31 — $899B–$8A1F.
 * Preserve idle readiness, stability, and actual phase byte comparisons.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state afr_idle_899B() {
L899B: A=nzv8(read8(0x0284));
L899E: sub8(A,read8(0x48D9));
L89A1: if (!C && !Z) goto L8A0B;
L89A3: A=nzv8(read8(0x01D9));
L89A6: sub8(A,read8(0x48DA));
L89A9: if (!C && !Z) goto L8A0B;
L89AB: write8(0x0050,nzv8(read8(0x0050) | 0x80));
L89AE: A=nzv8(read8(0x0272));
L89B1: sub8(A,read8(0x024A));
L89B4: if (!C && !Z) goto L8A19;
L89B6: B=nzv8(read8(0x0006));
L89B8: sub8(B,read8(0x48E2));
L89BB: if (C || Z) goto L8A06;
L89BD: B=nzv8(read8(0x48DE));
L89C0: if (Z) goto L89E6;
L89C2: X=nzv16(0x400B);
L89C5: if ((read8(X) & 0x02) == 0x02) goto L89CD;
L89C9: if ((read8(0x0041) & 0x20) == 0x20) goto L8A19;
L89CD: if ((read8(0x0050) & 0x02) == 0) goto L89DE;
L89D1: B=nzv8(read8(0x0271));
L89D4: sub8(B,read8(0x48DF));
L89D7: if (C || Z) goto L89F6;
L89D9: A=nzv8(read8(0x0272));
L89DC: transfer(0x8A22);
L89DE: B=nzv8(read8(0x48DE));
L89E1: sub8(B,read8(0x0271));
L89E4: if (!C) goto L89F6;
L89E6: B=nzv8(0x80);
L89E8: A=nzv8(read8(0x020F));
L89EB: sub8(A,0x80);
L89ED: if (!C) goto L89F0;
L89EF: A=neg8(A);
L89F0: A=add8(A,B);
L89F1: sub8(A,read8(0x48F8));
L89F4: if (C || Z) goto L8A01;
L89F6: B=nzv8(read8(0x0002));
L89F8: sub8(B,0x27);
L89FA: if (!Z) goto L8A1F;
L89FC: write8(0x0271,inc8(read8(0x0271)));
L89FF: goto L8A1F;
L8A01: write8(0x0050,nzv8(read8(0x0050) | 0x02));
L8A04: goto L8A1C;
L8A06: write8(0x0050,nzv8(read8(0x0050) | 0x02));
L8A09: transfer(0x8A22);
L8A0B: D=nzv16(read16(0x00FD));
L8A0D: sub16(D,read16(0x48E0));
L8A11: if (C) goto L8A16;
L8A13: write8(0x003F,nzv8(read8(0x003F) | 0x40));
L8A16: write8(0x0050,nzv8(read8(0x0050) & 0x7F));
L8A19: write8(0x0050,nzv8(read8(0x0050) & 0xFD));
L8A1C: clear_memory8(0x0271);
L8A1F: A=nzv8(read8(0x024A));
    transfer(0x8A22); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 899B  B6 02 84  LDAA
 * 899E  B1 48 D9  CMPA
 * 89A1  22 68  BHI
 * 89A3  B6 01 D9  LDAA
 * 89A6  B1 48 DA  CMPA
 * 89A9  22 60  BHI
 * 89AB  14 50 80  BSET
 * 89AE  B6 02 72  LDAA
 * 89B1  B1 02 4A  CMPA
 * 89B4  22 63  BHI
 * 89B6  D6 06  LDAB
 * 89B8  F1 48 E2  CMPB
 * 89BB  23 49  BLS
 * 89BD  F6 48 DE  LDAB
 * 89C0  27 24  BEQ
 * 89C2  CE 40 0B  LDX
 * 89C5  1E 00 02 04  BRSET
 * 89C9  12 41 20 4C  BRSET
 * 89CD  13 50 02 0D  BRCLR
 * 89D1  F6 02 71  LDAB
 * 89D4  F1 48 DF  CMPB
 * 89D7  23 1D  BLS
 * 89D9  B6 02 72  LDAA
 * 89DC  20 44  BRA
 * 89DE  F6 48 DE  LDAB
 * 89E1  F1 02 71  CMPB
 * 89E4  24 10  BCC
 * 89E6  C6 80  LDAB
 * 89E8  B6 02 0F  LDAA
 * 89EB  81 80  CMPA
 * 89ED  24 01  BCC
 * 89EF  40  NEGA
 * 89F0  1B  ABA
 * 89F1  B1 48 F8  CMPA
 * 89F4  23 0B  BLS
 * 89F6  D6 02  LDAB
 * 89F8  C1 27  CMPB
 * 89FA  26 23  BNE
 * 89FC  7C 02 71  INC
 * 89FF  20 1E  BRA
 * 8A01  14 50 02  BSET
 * 8A04  20 16  BRA
 * 8A06  14 50 02  BSET
 * 8A09  20 17  BRA
 * 8A0B  DC FD  LDD
 * 8A0D  1A B3 48 E0  CPD
 * 8A11  25 03  BCS
 * 8A13  14 3F 40  BSET
 * 8A16  15 50 80  BCLR
 * 8A19  15 50 02  BCLR
 * 8A1C  7F 02 71  CLR
 * 8A1F  B6 02 4A  LDAA
 */
