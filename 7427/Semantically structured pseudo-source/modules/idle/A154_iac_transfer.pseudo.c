/* BMHM $31 — A154..A285;122 rooted starts.
 * Gear proposals compare integral high bytes. AC proposals use the full word difference before testing its high byte against bounds. Both routes queue opposite-context work with separate pending bits.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_transfer_A154() {
LA154: B = nzv8(read8(0x36));
LA156: (void)nzv8(B & 0x08);
LA158: if (Z) goto LA162;
LA15A: (void)nzv8(B & 0x10);
LA15C: if (!Z) goto LA162;
LA15E: if ((read8(0x3E) & 0x04) == 0) goto LA165;
LA162: transfer(0xA288);
LA165: B = clear8();
LA166: if ((read8(0x36) & 0x01) == 0x01) goto LA173;
LA16A: X = nzv16(0x029D);
LA16D: Y = nzv16(0x088F);
LA171: goto LA17A;
LA173: X = nzv16(0x02A0);
LA176: Y = nzv16(0x0891);
LA17A: A = nzv8(read8(u16(X + 0x00)));
LA17C: A = sub8(A, read8(u16(X + 0x0A)));
LA17E: if (C) goto LA19D;
LA180: (void)sub8(A, read8(0x4FC6));
LA183: if (C || Z) goto LA1BB;
LA185: if ((read8(0x36) & 0x02) == 0x02) goto LA193;
LA189: A = nzv8(read8(u16(X + 0x00)));
LA18B: A = sub8(A, read8(0x4FC6));
LA18E: write16(u16(Y + 0x06), nzv16(D));
LA191: goto LA1DB;
LA193: A = nzv8(read8(u16(X + 0x0A)));
LA195: A = add8(A, read8(0x4FC6), 0);
LA198: write16(u16(Y + 0x00), nzv16(D));
LA19B: goto LA1DB;
LA19D: A = neg8(A);
LA19E: (void)sub8(A, read8(0x4FC5));
LA1A1: if (C || Z) goto LA1BB;
LA1A3: if ((read8(0x36) & 0x02) == 0x02) goto LA1B1;
LA1A7: A = nzv8(read8(u16(X + 0x00)));
LA1A9: A = add8(A, read8(0x4FC5), 0);
LA1AC: write16(u16(Y + 0x06), nzv16(D));
LA1AF: goto LA1DB;
LA1B1: A = nzv8(read8(u16(X + 0x0A)));
LA1B3: A = sub8(A, read8(0x4FC5));
LA1B6: write16(u16(Y + 0x00), nzv16(D));
LA1B9: goto LA1DB;
LA1BB: if ((read8(0x36) & 0x02) == 0x02) goto LA1CD;
LA1BF: if ((read8(0x36) & 0x01) == 0x01) goto LA1C8;
LA1C3: write8(0x38, nzv8(read8(0x38) & 0xFB));
LA1C6: goto LA1F9;
LA1C8: write8(0x38, nzv8(read8(0x38) & 0xF7));
LA1CB: goto LA1F9;
LA1CD: if ((read8(0x36) & 0x01) == 0x01) goto LA1D6;
LA1D1: write8(0x38, nzv8(read8(0x38) & 0xFE));
LA1D4: goto LA1F9;
LA1D6: write8(0x38, nzv8(read8(0x38) & 0xFD));
LA1D9: goto LA1F9;

    /* Mark the opposite gear with AC unchanged. */
LA1DB: if ((read8(0x36) & 0x02) == 0x02) goto LA1ED;
LA1DF: if ((read8(0x36) & 0x01) == 0x01) goto LA1E8;
LA1E3: write8(0x38, nzv8(read8(0x38) | 0x04));
LA1E6: goto LA1F9;
LA1E8: write8(0x38, nzv8(read8(0x38) | 0x08));
LA1EB: goto LA1F9;
LA1ED: if ((read8(0x36) & 0x01) == 0x01) goto LA1F6;
LA1F1: write8(0x38, nzv8(read8(0x38) | 0x01));
LA1F4: goto LA1F9;
LA1F6: write8(0x38, nzv8(read8(0x38) | 0x02));

    /* Save the proposal base on the stack. SUBD compares the whole AC and no-AC words. PULB restores the lower bound without changing C or Z. */
LA1F9: if ((read8(0x36) & 0x02) == 0x02) goto LA20A;
LA1FD: X = nzv16(0x088F);
LA200: push16(X);
LA201: X = nzv16(0x029D);
LA204: Y = nzv16(0x4FC1);
LA208: goto LA215;
LA20A: X = nzv16(0x0895);
LA20D: push16(X);
LA20E: X = nzv16(0x02A7);
LA211: Y = nzv16(0x4FC3);
LA215: B = nzv8(read8(u16(Y + 0x00)));
LA218: push8(B);
LA219: D = nzv16(read16(u16(X + 0x03)));
LA21B: D = sub16(D, read16(u16(X + 0x00)));
LA21D: B = pull8();
LA21E: if (C || Z) goto LA229;
LA220: (void)sub8(A, B);
LA221: if (C) goto LA229;
LA223: B = nzv8(read8(u16(Y + 0x01)));
LA226: (void)sub8(A, B);
LA227: if (C || Z) goto LA249;

    /* Use the bound live in B. Addition overflow queues FFFF; subtraction underflow queues zero. */
LA229: if ((read8(0x36) & 0x01) == 0x01) goto LA23D;
LA22D: A = nzv8(read8(u16(X + 0x00)));
LA22F: A = add8(A, B, 0);
LA230: if (!C) goto LA237;
LA232: D = nzv16(0xFFFF);
LA235: goto LA238;
LA237: B = clear8();
LA238: X = pull16();
LA239: write16(u16(X + 0x02), nzv16(D));
LA23B: goto LA26A;
LA23D: A = nzv8(read8(u16(X + 0x03)));
LA23F: A = sub8(A, B);
LA240: if (!C) goto LA243;
LA242: A = clear8();
LA243: B = clear8();
LA244: X = pull16();
LA245: write16(u16(X + 0x00), nzv16(D));
LA247: goto LA26A;
LA249: X = pull16();
LA24A: if ((read8(0x36) & 0x02) == 0x02) goto LA25C;
LA24E: if ((read8(0x36) & 0x01) == 0x01) goto LA257;
LA252: write8(0x38, nzv8(read8(0x38) & 0xFD));
LA255: transfer(0xA288);
LA257: write8(0x38, nzv8(read8(0x38) & 0xFE));
LA25A: transfer(0xA288);
LA25C: if ((read8(0x36) & 0x01) == 0x01) goto LA265;
LA260: write8(0x38, nzv8(read8(0x38) & 0xF7));
LA263: transfer(0xA288);
LA265: write8(0x38, nzv8(read8(0x38) & 0xFB));
LA268: transfer(0xA288);

    /* Mark the same gear with AC inverted. */
LA26A: if ((read8(0x36) & 0x02) == 0x02) goto LA27C;
LA26E: if ((read8(0x36) & 0x01) == 0x01) goto LA277;
LA272: write8(0x38, nzv8(read8(0x38) | 0x02));
LA275: transfer(0xA288);
LA277: write8(0x38, nzv8(read8(0x38) | 0x01));
LA27A: transfer(0xA288);
LA27C: if ((read8(0x36) & 0x01) == 0x01) goto LA285;
LA280: write8(0x38, nzv8(read8(0x38) | 0x08));
LA283: transfer(0xA288);
LA285: write8(0x38, nzv8(read8(0x38) | 0x04));
    transfer(0xA288); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * A154  D6 36  LDAB
 * A156  C5 08  BITB
 * A158  27 08  BEQ
 * A15A  C5 10  BITB
 * A15C  26 04  BNE
 * A15E  13 3E 04 03  BRCLR
 * A162  7E A2 88  JMP
 * A165  5F  CLRB
 * A166  12 36 01 09  BRSET
 * A16A  CE 02 9D  LDX
 * A16D  18 CE 08 8F  LDY
 * A171  20 07  BRA
 * A173  CE 02 A0  LDX
 * A176  18 CE 08 91  LDY
 * A17A  A6 00  LDAA
 * A17C  A0 0A  SUBA
 * A17E  25 1D  BCS
 * A180  B1 4F C6  CMPA
 * A183  23 36  BLS
 * A185  12 36 02 0A  BRSET
 * A189  A6 00  LDAA
 * A18B  B0 4F C6  SUBA
 * A18E  18 ED 06  STD
 * A191  20 48  BRA
 * A193  A6 0A  LDAA
 * A195  BB 4F C6  ADDA
 * A198  18 ED 00  STD
 * A19B  20 3E  BRA
 * A19D  40  NEGA
 * A19E  B1 4F C5  CMPA
 * A1A1  23 18  BLS
 * A1A3  12 36 02 0A  BRSET
 * A1A7  A6 00  LDAA
 * A1A9  BB 4F C5  ADDA
 * A1AC  18 ED 06  STD
 * A1AF  20 2A  BRA
 * A1B1  A6 0A  LDAA
 * A1B3  B0 4F C5  SUBA
 * A1B6  18 ED 00  STD
 * A1B9  20 20  BRA
 * A1BB  12 36 02 0E  BRSET
 * A1BF  12 36 01 05  BRSET
 * A1C3  15 38 04  BCLR
 * A1C6  20 31  BRA
 * A1C8  15 38 08  BCLR
 * A1CB  20 2C  BRA
 * A1CD  12 36 01 05  BRSET
 * A1D1  15 38 01  BCLR
 * A1D4  20 23  BRA
 * A1D6  15 38 02  BCLR
 * A1D9  20 1E  BRA
 * A1DB  12 36 02 0E  BRSET
 * A1DF  12 36 01 05  BRSET
 * A1E3  14 38 04  BSET
 * A1E6  20 11  BRA
 * A1E8  14 38 08  BSET
 * A1EB  20 0C  BRA
 * A1ED  12 36 01 05  BRSET
 * A1F1  14 38 01  BSET
 * A1F4  20 03  BRA
 * A1F6  14 38 02  BSET
 * A1F9  12 36 02 0D  BRSET
 * A1FD  CE 08 8F  LDX
 * A200  3C  PSHX
 * A201  CE 02 9D  LDX
 * A204  18 CE 4F C1  LDY
 * A208  20 0B  BRA
 * A20A  CE 08 95  LDX
 * A20D  3C  PSHX
 * A20E  CE 02 A7  LDX
 * A211  18 CE 4F C3  LDY
 * A215  18 E6 00  LDAB
 * A218  37  PSHB
 * A219  EC 03  LDD
 * A21B  A3 00  SUBD
 * A21D  33  PULB
 * A21E  23 09  BLS
 * A220  11  CBA
 * A221  25 06  BCS
 * A223  18 E6 01  LDAB
 * A226  11  CBA
 * A227  23 20  BLS
 * A229  12 36 01 10  BRSET
 * A22D  A6 00  LDAA
 * A22F  1B  ABA
 * A230  24 05  BCC
 * A232  CC FF FF  LDD
 * A235  20 01  BRA
 * A237  5F  CLRB
 * A238  38  PULX
 * A239  ED 02  STD
 * A23B  20 2D  BRA
 * A23D  A6 03  LDAA
 * A23F  10  SBA
 * A240  24 01  BCC
 * A242  4F  CLRA
 * A243  5F  CLRB
 * A244  38  PULX
 * A245  ED 00  STD
 * A247  20 21  BRA
 * A249  38  PULX
 * A24A  12 36 02 0E  BRSET
 * A24E  12 36 01 05  BRSET
 * A252  15 38 02  BCLR
 * A255  20 31  BRA
 * A257  15 38 01  BCLR
 * A25A  20 2C  BRA
 * A25C  12 36 01 05  BRSET
 * A260  15 38 08  BCLR
 * A263  20 23  BRA
 * A265  15 38 04  BCLR
 * A268  20 1E  BRA
 * A26A  12 36 02 0E  BRSET
 * A26E  12 36 01 05  BRSET
 * A272  14 38 02  BSET
 * A275  20 11  BRA
 * A277  14 38 01  BSET
 * A27A  20 0C  BRA
 * A27C  12 36 01 05  BRSET
 * A280  14 38 08  BSET
 * A283  20 03  BRA
 * A285  14 38 04  BSET
 */
