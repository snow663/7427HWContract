/* BMHM $31 — 9EEA..9FDB;90 rooted starts.
 * Feature and service gates precede active and inactive qualification. Both context bits in mask 0C must be set to capture either TPS baseline. Timer steps require the phase high nibble to be zero.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_kicker_9EEA() {
L9EEA: A = nzv8(read8(0x4E8F));
L9EED: (void)nzv8(A & 0x04);
L9EEF: if (!Z) goto L9EF3;
L9EF1: goto L9F46;
L9EF3: if ((read8(0x3B) & 0x10) == 0) goto L9F00;
L9EF7: A = nzv8(read8(0x038F));
L9EFA: (void)nzv8(A & 0x40);
L9EFC: if (Z) goto L9F00;
L9EFE: goto L9F46;
L9F00: if ((read8(0x37) & 0x04) == 0x04) goto L9F07;
L9F04: goto L9F89;
L9F07: if ((read8(0x36) & 0x0C) == 0x0C) goto L9F0D;
L9F0B: goto L9F16;
L9F0D: A = nzv8(read8(0x02F6));
L9F10: write8(0x02B1, nzv8(A));
L9F13: write8(0x39, nzv8(read8(0x39) | 0x01));
L9F16: if ((read8(0x37) & 0x08) == 0x08) goto L9F5B;
L9F1A: A = nzv8(read8(0x06));
L9F1C: (void)sub8(A, read8(0x50C7));
L9F1F: if (!C) goto L9F2A;
L9F21: A = nzv8(read8(0x50CC));
L9F24: write8(0x088D, nzv8(A));
L9F27: goto L9FDB;
L9F2A: if ((read8(0x37) & 0x10) == 0x10) goto L9F5B;
L9F2E: A = nzv8(read8(0x02F4));
L9F31: (void)sub8(A, read8(0x50CD));
L9F34: if (!C) goto L9F5B;
L9F36: if ((read8(0x36) & 0x80) == 0) goto L9F46;
L9F3A: A = nzv8(read8(0x02A7));
L9F3D: (void)sub8(A, read8(0x50CF));
L9F40: if (!C) goto L9F46;
L9F42: if ((read8(0x36) & 0x08) == 0x08) goto L9F49;
L9F46: transfer(0x9FDE);
L9F49: A = nzv8(read8(0x50D1));
L9F4C: if ((read8(0x36) & 0x02) == 0x02) goto L9F53;
L9F50: A = nzv8(read8(0x50D2));
L9F53: (void)sub8(A, read8(0x0858));
L9F56: if (C || Z) goto L9F5B;
L9F58: write8(0x37, nzv8(read8(0x37) | 0x10));
L9F5B: if ((read8(0x36) & 0x40) == 0) goto L9F64;
L9F5F: A = nzv8(read8(0x088D));
L9F62: if (!Z) goto L9F7D;
L9F64: A = nzv8(read8(0x01D9));
L9F67: (void)sub8(A, read8(0x50CB));
L9F6A: if (!C && !Z) goto L9FB3;
L9F6C: A = nzv8(read8(0x0284));
L9F6F: (void)sub8(A, read8(0x50CA));
L9F72: if (!C && !Z) goto L9FB3;
L9F74: if ((read8(0x36) & 0x40) == 0x40) goto L9FDB;
L9F78: A = nzv8(read8(0x088D));
L9F7B: if (Z) goto L9FB3;
L9F7D: B = nzv8(read8(0x02));
L9F7F: B = nzv8(B & 0xF0);
L9F81: if (!Z) goto L9FDB;
L9F83: A = dec8(A);
L9F84: write8(0x088D, nzv8(A));
L9F87: goto L9FDB;

    /* Inactive timer captures the off baseline only above 15. */
L9F89: A = nzv8(read8(0x088D));
L9F8C: (void)sub8(A, 0x0F);
L9F8E: if (C || Z) goto L9FA7;
L9F90: if ((read8(0x36) & 0x0C) == 0x0C) goto L9F96;
L9F94: goto L9F9F;
L9F96: A = nzv8(read8(0x02F6));
L9F99: write8(0x02B2, nzv8(A));
L9F9C: write8(0x39, nzv8(read8(0x39) | 0x02));
L9F9F: A = nzv8(read8(0x088D));
L9FA2: (void)sub8(A, read8(0x50D7));
L9FA5: if (Z) goto L9FB3;
L9FA7: B = nzv8(read8(0x02));
L9FA9: B = nzv8(B & 0xF0);
L9FAB: if (!Z) goto L9FC6;
L9FAD: A = inc8(A);
L9FAE: write8(0x088D, nzv8(A));
L9FB1: goto L9FC6;

    /* The BARO and wrapped drive-flow sum jointly qualify the helper call. */
L9FB3: A = nzv8(read8(0x02F4));
L9FB6: (void)sub8(A, read8(0x50CE));
L9FB9: if (C || Z) goto L9FCB;
L9FBB: D = nzv16(read16(0x02A7));
L9FBE: D = add16(D, read16(0x02AD));
L9FC1: (void)sub8(A, read8(0x50D0));
L9FC4: if (!C && !Z) goto L9FCB;
L9FC6: call_resident(0x920E, 0x9FC9);
L9FC9: transfer(0x9FDE);
L9FCB: A = nzv8(read8(0x01D9));
L9FCE: (void)sub8(A, read8(0x50CB));
L9FD1: if (!C && !Z) goto L9FDB;
L9FD3: A = nzv8(read8(0x0284));
L9FD6: (void)sub8(A, read8(0x50CA));
L9FD9: if (C || Z) transfer(0x9FDE);
L9FDB: call_resident(0x9226, 0x9FDE);
    transfer(0x9FDE); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * 9EEA  B6 4E 8F  LDAA
 * 9EED  85 04  BITA
 * 9EEF  26 02  BNE
 * 9EF1  20 53  BRA
 * 9EF3  13 3B 10 09  BRCLR
 * 9EF7  B6 03 8F  LDAA
 * 9EFA  85 40  BITA
 * 9EFC  27 02  BEQ
 * 9EFE  20 46  BRA
 * 9F00  12 37 04 03  BRSET
 * 9F04  7E 9F 89  JMP
 * 9F07  12 36 0C 02  BRSET
 * 9F0B  20 09  BRA
 * 9F0D  B6 02 F6  LDAA
 * 9F10  B7 02 B1  STAA
 * 9F13  14 39 01  BSET
 * 9F16  12 37 08 41  BRSET
 * 9F1A  96 06  LDAA
 * 9F1C  B1 50 C7  CMPA
 * 9F1F  24 09  BCC
 * 9F21  B6 50 CC  LDAA
 * 9F24  B7 08 8D  STAA
 * 9F27  7E 9F DB  JMP
 * 9F2A  12 37 10 2D  BRSET
 * 9F2E  B6 02 F4  LDAA
 * 9F31  B1 50 CD  CMPA
 * 9F34  24 25  BCC
 * 9F36  13 36 80 0C  BRCLR
 * 9F3A  B6 02 A7  LDAA
 * 9F3D  B1 50 CF  CMPA
 * 9F40  24 04  BCC
 * 9F42  12 36 08 03  BRSET
 * 9F46  7E 9F DE  JMP
 * 9F49  B6 50 D1  LDAA
 * 9F4C  12 36 02 03  BRSET
 * 9F50  B6 50 D2  LDAA
 * 9F53  B1 08 58  CMPA
 * 9F56  23 03  BLS
 * 9F58  14 37 10  BSET
 * 9F5B  13 36 40 05  BRCLR
 * 9F5F  B6 08 8D  LDAA
 * 9F62  26 19  BNE
 * 9F64  B6 01 D9  LDAA
 * 9F67  B1 50 CB  CMPA
 * 9F6A  22 47  BHI
 * 9F6C  B6 02 84  LDAA
 * 9F6F  B1 50 CA  CMPA
 * 9F72  22 3F  BHI
 * 9F74  12 36 40 63  BRSET
 * 9F78  B6 08 8D  LDAA
 * 9F7B  27 36  BEQ
 * 9F7D  D6 02  LDAB
 * 9F7F  C4 F0  ANDB
 * 9F81  26 58  BNE
 * 9F83  4A  DECA
 * 9F84  B7 08 8D  STAA
 * 9F87  20 52  BRA
 * 9F89  B6 08 8D  LDAA
 * 9F8C  81 0F  CMPA
 * 9F8E  23 17  BLS
 * 9F90  12 36 0C 02  BRSET
 * 9F94  20 09  BRA
 * 9F96  B6 02 F6  LDAA
 * 9F99  B7 02 B2  STAA
 * 9F9C  14 39 02  BSET
 * 9F9F  B6 08 8D  LDAA
 * 9FA2  B1 50 D7  CMPA
 * 9FA5  27 0C  BEQ
 * 9FA7  D6 02  LDAB
 * 9FA9  C4 F0  ANDB
 * 9FAB  26 19  BNE
 * 9FAD  4C  INCA
 * 9FAE  B7 08 8D  STAA
 * 9FB1  20 13  BRA
 * 9FB3  B6 02 F4  LDAA
 * 9FB6  B1 50 CE  CMPA
 * 9FB9  23 10  BLS
 * 9FBB  FC 02 A7  LDD
 * 9FBE  F3 02 AD  ADDD
 * 9FC1  B1 50 D0  CMPA
 * 9FC4  22 05  BHI
 * 9FC6  BD 92 0E  JSR
 * 9FC9  20 13  BRA
 * 9FCB  B6 01 D9  LDAA
 * 9FCE  B1 50 CB  CMPA
 * 9FD1  22 08  BHI
 * 9FD3  B6 02 84  LDAA
 * 9FD6  B1 50 CA  CMPA
 * 9FD9  23 03  BLS
 * 9FDB  BD 92 26  JSR
 */
