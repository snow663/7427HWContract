/* BMHM $31 — 9FDE..A12A;137 rooted starts.
 * Cold admission tests only the bound high bytes. An old nonzero delay decrements without decaying either bound. The warm path writes a snapshot for the selected gear and AC context.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_cold_9FDE() {
L9FDE: A = nzv8(read8(0x02A5));
L9FE1: A = nzv8(A | read8(0x02AF));
L9FE4: if (!Z) goto L9FE9;
L9FE6: goto LA0D8;
L9FE9: A = nzv8(read8(0x0875));
L9FEC: if (Z) goto L9FF1;
L9FEE: A = dec8(A);
L9FEF: goto LA069;

    /* Scaling runs park first, then drive. Drop both bytes of a bound whose scaled high byte is zero. */
L9FF1: A = nzv8(read8(0x4EBD));
L9FF4: X = nzv16(0x02A5);
L9FF7: call_resident(0xF550, 0x9FFA);
L9FFA: (void)nzv8(A); C = 0;
L9FFB: if (!Z) goto L9FFF;
L9FFD: A = clear8();
L9FFE: B = clear8();
L9FFF: write16(0x02A5, nzv16(D));
LA002: if (Z) goto LA016;
LA004: A = nzv8(read8(0x4EBE));
LA007: X = nzv16(0x02A3);
LA00A: call_resident(0xF550, 0xA00D);
LA00D: (void)sub16(D, read16(0x02A5));
LA011: if (C || Z) goto LA016;
LA013: D = nzv16(read16(0x02A5));
LA016: write16(0x02A3, nzv16(D));
LA019: A = nzv8(read8(0x4EBD));
LA01C: X = nzv16(0x02AF);
LA01F: call_resident(0xF550, 0xA022);
LA022: (void)nzv8(A); C = 0;
LA023: if (!Z) goto LA027;
LA025: A = clear8();
LA026: B = clear8();
LA027: write16(0x02AF, nzv16(D));
LA02A: if (Z) goto LA03E;
LA02C: A = nzv8(read8(0x4EBF));
LA02F: X = nzv16(0x02AD);
LA032: call_resident(0xF550, 0xA035);
LA035: (void)sub16(D, read16(0x02AF));
LA039: if (C || Z) goto LA03E;
LA03B: D = nzv16(read16(0x02AF));
LA03E: write16(0x02AD, nzv16(D));
LA041: A = nzv8(read8(0x02A5));
LA044: A = nzv8(A | read8(0x02AF));
LA047: if (Z) goto LA069;

    /* Save the first lookup across the second. Overflow in doubling saturates the reload to FF. */
LA049: A = nzv8(read8(0x0283));
LA04C: X = nzv16(0x4EDC);
LA04F: call_resident(0xF4C1, 0xA052);
LA052: push8(A);
LA053: X = nzv16(0x4EE9);
LA056: A = nzv8(read8(0x0232));
LA059: (void)sub8(A, 0x40);
LA05B: if (C || Z) goto LA05F;
LA05D: A = nzv8(0x40);
LA05F: call_resident(0xF4C1, 0xA062);
LA062: B = pull8();
LA063: D = u16(A * B); C = bit(D,7);
LA064: D = asl16(D);
LA065: if (!C) goto LA069;
LA067: A = nzv8(0xFF);
LA069: write8(0x0875, nzv8(A));

    /* Queue an opposite-bank cold word. A zero gain can retain a prior pending bit. */
LA06C: if ((read8(0x36) & 0x02) == 0x02) goto LA0A0;
LA070: A = nzv8(read8(0x02A3));
LA073: if (Z) goto LA0D6;
LA075: B = nzv8(read8(0x4EF0));
LA078: if (Z) goto LA085;
LA07A: D = u16(A * B); C = bit(D,7);
LA07B: A = add8(A, read8(0x02A3), C);
LA07E: if (C) goto LA085;
LA080: (void)sub8(A, read8(0x02AD));
LA083: if (C) goto LA09A;
LA085: A = nzv8(read8(0x02A3));
LA088: B = nzv8(read8(0x4EF1));
LA08B: if (Z) goto LA0D6;
LA08D: D = u16(A * B); C = bit(D,7);
LA08E: A = add8(A, 0x00, C);
LA090: B = nzv8(A);
LA091: A = nzv8(read8(0x02A3));
LA094: A = sub8(A, B);
LA095: (void)sub8(A, read8(0x02AD));
LA098: if (C) goto LA0D3;
LA09A: B = clear8();
LA09B: write16(0x0899, nzv16(D));
LA09E: goto LA0CE;
LA0A0: A = nzv8(read8(0x02AD));
LA0A3: if (Z) goto LA0D6;
LA0A5: B = nzv8(read8(0x4EEE));
LA0A8: if (Z) goto LA0B5;
LA0AA: D = u16(A * B); C = bit(D,7);
LA0AB: A = add8(A, read8(0x02AD), C);
LA0AE: if (C) goto LA0B5;
LA0B0: (void)sub8(A, read8(0x02A3));
LA0B3: if (C) goto LA0CA;
LA0B5: A = nzv8(read8(0x02AD));
LA0B8: B = nzv8(read8(0x4EEF));
LA0BB: if (Z) goto LA0D6;
LA0BD: D = u16(A * B); C = bit(D,7);
LA0BE: A = add8(A, 0x00, C);
LA0C0: B = nzv8(A);
LA0C1: A = nzv8(read8(0x02AD));
LA0C4: A = sub8(A, B);
LA0C5: (void)sub8(A, read8(0x02A3));
LA0C8: if (C) goto LA0D3;
LA0CA: B = clear8();
LA0CB: write16(0x0893, nzv16(D));
LA0CE: write8(0x38, nzv8(read8(0x38) | 0x10));
LA0D1: transfer(0xA12D);
LA0D3: write8(0x38, nzv8(read8(0x38) & 0xEF));
LA0D6: transfer(0xA12D);

    /* Warm learning requires both context bits, inclusive coolant bounds and both error ceilings. */
LA0D8: if ((read8(0x36) & 0x0C) == 0x0C) goto LA0DE;
LA0DC: transfer(0xA12D);
LA0DE: A = nzv8(read8(0x06));
LA0E0: (void)sub8(A, read8(0x4FBF));
LA0E3: if (C) transfer(0xA12D);
LA0E5: (void)sub8(A, read8(0x4FC0));
LA0E8: if (!C && !Z) transfer(0xA12D);
LA0EA: A = nzv8(read8(0x0858));
LA0ED: (void)sub8(A, read8(0x4FBE));
LA0F0: if (!C && !Z) transfer(0xA12D);
LA0F2: A = nzv8(read8(0x0859));
LA0F5: (void)sub8(A, read8(0x4FBE));
LA0F8: if (!C && !Z) transfer(0xA12D);
LA0FA: write8(0x18, nzv8(read8(0x18) & 0xF7));
LA0FD: if ((read8(0x36) & 0x02) == 0x02) goto LA115;
LA101: if ((read8(0x36) & 0x01) == 0x01) goto LA10D;
LA105: A = nzv8(read8(0x029D));
LA108: write8(0x029F, nzv8(A));
LA10B: transfer(0xA12D);
LA10D: A = nzv8(read8(0x02A0));
LA110: write8(0x02A2, nzv8(A));
LA113: transfer(0xA12D);
LA115: if ((read8(0x36) & 0x01) == 0x01) goto LA124;
LA119: A = nzv8(read8(0x02A7));
LA11C: write8(0x02A9, nzv8(A));
LA11F: write8(0x09, nzv8(read8(0x09) | 0x10));
LA122: transfer(0xA12D);
LA124: A = nzv8(read8(0x02AA));
LA127: write8(0x02AC, nzv8(A));
LA12A: write8(0x09, nzv8(read8(0x09) | 0x20));
    transfer(0xA12D); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * 9FDE  B6 02 A5  LDAA
 * 9FE1  BA 02 AF  ORAA
 * 9FE4  26 03  BNE
 * 9FE6  7E A0 D8  JMP
 * 9FE9  B6 08 75  LDAA
 * 9FEC  27 03  BEQ
 * 9FEE  4A  DECA
 * 9FEF  20 78  BRA
 * 9FF1  B6 4E BD  LDAA
 * 9FF4  CE 02 A5  LDX
 * 9FF7  BD F5 50  JSR
 * 9FFA  4D  TSTA
 * 9FFB  26 02  BNE
 * 9FFD  4F  CLRA
 * 9FFE  5F  CLRB
 * 9FFF  FD 02 A5  STD
 * A002  27 12  BEQ
 * A004  B6 4E BE  LDAA
 * A007  CE 02 A3  LDX
 * A00A  BD F5 50  JSR
 * A00D  1A B3 02 A5  CPD
 * A011  23 03  BLS
 * A013  FC 02 A5  LDD
 * A016  FD 02 A3  STD
 * A019  B6 4E BD  LDAA
 * A01C  CE 02 AF  LDX
 * A01F  BD F5 50  JSR
 * A022  4D  TSTA
 * A023  26 02  BNE
 * A025  4F  CLRA
 * A026  5F  CLRB
 * A027  FD 02 AF  STD
 * A02A  27 12  BEQ
 * A02C  B6 4E BF  LDAA
 * A02F  CE 02 AD  LDX
 * A032  BD F5 50  JSR
 * A035  1A B3 02 AF  CPD
 * A039  23 03  BLS
 * A03B  FC 02 AF  LDD
 * A03E  FD 02 AD  STD
 * A041  B6 02 A5  LDAA
 * A044  BA 02 AF  ORAA
 * A047  27 20  BEQ
 * A049  B6 02 83  LDAA
 * A04C  CE 4E DC  LDX
 * A04F  BD F4 C1  JSR
 * A052  36  PSHA
 * A053  CE 4E E9  LDX
 * A056  B6 02 32  LDAA
 * A059  81 40  CMPA
 * A05B  23 02  BLS
 * A05D  86 40  LDAA
 * A05F  BD F4 C1  JSR
 * A062  33  PULB
 * A063  3D  MUL
 * A064  05  ASLD
 * A065  24 02  BCC
 * A067  86 FF  LDAA
 * A069  B7 08 75  STAA
 * A06C  12 36 02 30  BRSET
 * A070  B6 02 A3  LDAA
 * A073  27 61  BEQ
 * A075  F6 4E F0  LDAB
 * A078  27 0B  BEQ
 * A07A  3D  MUL
 * A07B  B9 02 A3  ADCA
 * A07E  25 05  BCS
 * A080  B1 02 AD  CMPA
 * A083  25 15  BCS
 * A085  B6 02 A3  LDAA
 * A088  F6 4E F1  LDAB
 * A08B  27 49  BEQ
 * A08D  3D  MUL
 * A08E  89 00  ADCA
 * A090  16  TAB
 * A091  B6 02 A3  LDAA
 * A094  10  SBA
 * A095  B1 02 AD  CMPA
 * A098  25 39  BCS
 * A09A  5F  CLRB
 * A09B  FD 08 99  STD
 * A09E  20 2E  BRA
 * A0A0  B6 02 AD  LDAA
 * A0A3  27 31  BEQ
 * A0A5  F6 4E EE  LDAB
 * A0A8  27 0B  BEQ
 * A0AA  3D  MUL
 * A0AB  B9 02 AD  ADCA
 * A0AE  25 05  BCS
 * A0B0  B1 02 A3  CMPA
 * A0B3  25 15  BCS
 * A0B5  B6 02 AD  LDAA
 * A0B8  F6 4E EF  LDAB
 * A0BB  27 19  BEQ
 * A0BD  3D  MUL
 * A0BE  89 00  ADCA
 * A0C0  16  TAB
 * A0C1  B6 02 AD  LDAA
 * A0C4  10  SBA
 * A0C5  B1 02 A3  CMPA
 * A0C8  25 09  BCS
 * A0CA  5F  CLRB
 * A0CB  FD 08 93  STD
 * A0CE  14 38 10  BSET
 * A0D1  20 5A  BRA
 * A0D3  15 38 10  BCLR
 * A0D6  20 55  BRA
 * A0D8  12 36 0C 02  BRSET
 * A0DC  20 4F  BRA
 * A0DE  96 06  LDAA
 * A0E0  B1 4F BF  CMPA
 * A0E3  25 48  BCS
 * A0E5  B1 4F C0  CMPA
 * A0E8  22 43  BHI
 * A0EA  B6 08 58  LDAA
 * A0ED  B1 4F BE  CMPA
 * A0F0  22 3B  BHI
 * A0F2  B6 08 59  LDAA
 * A0F5  B1 4F BE  CMPA
 * A0F8  22 33  BHI
 * A0FA  15 18 08  BCLR
 * A0FD  12 36 02 14  BRSET
 * A101  12 36 01 08  BRSET
 * A105  B6 02 9D  LDAA
 * A108  B7 02 9F  STAA
 * A10B  20 20  BRA
 * A10D  B6 02 A0  LDAA
 * A110  B7 02 A2  STAA
 * A113  20 18  BRA
 * A115  12 36 01 0B  BRSET
 * A119  B6 02 A7  LDAA
 * A11C  B7 02 A9  STAA
 * A11F  14 09 10  BSET
 * A122  20 09  BRA
 * A124  B6 02 AA  LDAA
 * A127  B7 02 AC  STAA
 * A12A  14 09 20  BSET
 */
