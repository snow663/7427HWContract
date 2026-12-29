/* BMHM $31. Shift-lamp request at 0053.2. Register D aliases A:B.
 * FDIV follows contracts/machine_state.md. IDIV returns the unsigned quotient
 * in X and remainder in D. Zero divisor gives X=FFFF, C=1, D indeterminate.
 * IDIV clears V and sets Z from X. XGDX exchanges without changing CCR.
 * Divide exceptions do not feed a remainder into the lamp decision.
 */
machine_state shift_lamp_ACA7() {

    /* Shared option precedes diagnostic and service overrides. All three paths bypass the counter. */
LACA7: X = nzv16(0x400E);
LACAA: if ((read8(u16(X + 0x00)) & 0x04) == 0x04) goto LACB1;
LACAE: goto LADA9;
LACB1: if ((read8(0x50) & 0x10) == 0) goto LACBB;
LACB5: if ((read8(0x4F) & 0x80) == 0x80) goto LACBB;
LACB9: goto LACD0;
LACBB: if ((read8(0x3B) & 0x10) == 0) goto LACD3;
LACBF: X = nzv16(0x038F);
LACC2: if ((read8(u16(X + 0x00)) & 0x01) == 0) goto LACD3;
LACC6: X = nzv16(0x0390);
LACC9: if ((read8(u16(X + 0x00)) & 0x01) == 0x01) goto LACD0;
LACCD: goto LAD48;
LACD0: goto LAD4D;

    /* Save both sampled bytes across subtraction. Read the prior baseline after the hardware sample. */
LACD3: D = nzv16(read16(0x3FE0));
LACD6: push8(B);
LACD7: push8(A);
LACD8: D = sub16(D, read16(0x0847));
LACDB: write16(0x0849, nzv16(D));
LACDE: A = pull8();
LACDF: B = pull8();
LACE0: write16(0x0847, nzv16(D));
LACE3: X = nzv16(0x5113);
LACE6: A = nzv8(read8(0x06));
LACE8: (void)sub8(A, read8(u16(X + 0x0C)));
LACEA: if (C || Z) goto LAD38;

    /* Throttle threshold uses the retained gear before the estimator resets it. */
LACEC: A = nzv8(read8(u16(X + 0x0D)));
LACEE: B = nzv8(read8(0x0845));
LACF1: (void)sub8(B, 0x02);
LACF3: if (C || Z) goto LACF7;
LACF5: A = nzv8(read8(u16(X + 0x0E)));
LACF7: (void)sub8(A, read8(0x01D9));
LACFA: if (!C && !Z) goto LAD38;
LACFC: A = nzv8(read8(0x0284));
LACFF: (void)sub8(A, 0x05);
LAD01: if (C) goto LAD38;
LAD03: A = nzv8(read8(0x62));
LAD05: (void)sub8(A, read8(u16(X + 0x0F)));
LAD07: if (!C && !Z) goto LAD4D;
LAD09: (void)sub8(A, 0x28);
LAD0B: if (C) goto LAD38;

    /* Begin at candidate 1. The doubled-width ratio is never kept: the divisor wraps at 16 bits and only the low quotient byte reaches 084B. */
LAD0D: B = nzv8(0x01);
LAD0F: write8(0x0845, nzv8(B));
LAD12: push16(X);
LAD13: D = nzv16(0x000F);
LAD16: X = nzv16(read16(0x5F));
LAD18: fdiv_D_by_X();
LAD19: D = nzv16(read16(0x0849));
LAD1C: D = lsrd(D);
LAD1D: D = add16(D, read16(0x0849));
LAD20: (X, D) = (D, X);
LAD21: idiv_D_by_X();
LAD22: push16(X);
LAD23: A = pull8();
LAD24: B = pull8();
LAD25: write8(0x084B, nzv8(B));
LAD28: X = pull16();

    /* Equality accepts the candidate. A fourth miss increments gear to 5 and selects the high-gear reload. */
LAD29: (void)sub8(B, read8(u16(X + 0x00)));
LAD2B: if (!C) goto LAD52;
LAD2D: write8(0x0845, inc8(read8(0x0845)));
LAD30: X = inc16_z(X);
LAD31: A = nzv8(read8(0x0845));
LAD34: (void)sub8(A, 0x05);
LAD36: if (C) goto LAD29;
LAD38: A = nzv8(read8(0x5123));
LAD3B: B = nzv8(read8(0x0845));
LAD3E: (void)sub8(B, 0x02);
LAD40: if (C || Z) goto LAD45;
LAD42: A = nzv8(read8(0x5124));
LAD45: write8(0x0846, nzv8(A));
LAD48: write8(0x53, nzv8(read8(0x53) & 0xFB));
LAD4B: goto LADA9;
LAD4D: write8(0x53, nzv8(read8(0x53) | 0x04));
LAD50: goto LADA9;

    /* Require RPM strictly above the matched gear threshold. Round the doubled throttle product with 0080, saturating either carry. */
LAD52: A = nzv8(read8(0x62));
LAD54: (void)sub8(A, read8(u16(X + 0x04)));
LAD56: if (C || Z) goto LAD38;
LAD58: A = nzv8(read8(u16(X + 0x08)));
LAD5A: B = nzv8(read8(0x01D9));
LAD5D: D = u16(A * B); C = bit(D,7);
LAD5E: D = asl16(D);
LAD5F: if (C) goto LAD66;
LAD61: D = add16(D, 0x0080);
LAD64: if (!C) goto LAD68;
LAD66: A = nzv8(0xFF);
LAD68: push8(A);

    /* The previous lamp state selects adjacent RPM views eleven bytes apart. The barometric view starts at 5151. */
LAD69: X = nzv16(0x5125);
LAD6C: B = nzv8(read8(0x0845));
LAD6F: (void)sub8(B, 0x02);
LAD71: if (C || Z) goto LAD76;
LAD73: X = nzv16(0x513B);
LAD76: B = nzv8(0x0B);
LAD78: if ((read8(0x53) & 0x04) == 0x04) goto LAD7D;
LAD7C: X = u16(X + B);
LAD7D: B = nzv8(0x28);
LAD7F: A = nzv8(read8(0x62));
LAD81: (void)sub8(A, 0xC8);
LAD83: if (C) goto LAD87;
LAD85: A = nzv8(0xC8);
LAD87: call_resident(0xF4BD, 0xAD8A);
LAD8A: push8(A);
LAD8B: A = nzv8(read8(0x01CC));
LAD8E: B = nzv8(0x60);
LAD90: X = nzv16(0x5151);
LAD93: call_resident(0xF4BD, 0xAD96);

    /* Double RPM times BARO, saturate on carry, then compare without the throttle-side rounding bias. */
LAD96: B = pull8();
LAD97: D = u16(A * B); C = bit(D,7);
LAD98: D = asl16(D);
LAD99: if (!C) goto LAD9D;
LAD9B: A = nzv8(0xFF);
LAD9D: B = pull8();
LAD9E: (void)sub8(A, B);
LAD9F: if (C) goto LAD38;

    /* Entering with zero admits ON. Entering with one stores zero and clears the lamp for this call. */
LADA1: A = nzv8(read8(0x0846));
LADA4: if (Z) goto LAD4D;
LADA6: A = dec8(A);
LADA7: goto LAD45;
LADA9: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ACA7  CE 40 0E  LDX
 * ACAA  1E 00 04 03  BRSET
 * ACAE  7E AD A9  JMP
 * ACB1  13 50 10 06  BRCLR
 * ACB5  12 4F 80 02  BRSET
 * ACB9  20 15  BRA
 * ACBB  13 3B 10 14  BRCLR
 * ACBF  CE 03 8F  LDX
 * ACC2  1F 00 01 0D  BRCLR
 * ACC6  CE 03 90  LDX
 * ACC9  1E 00 01 03  BRSET
 * ACCD  7E AD 48  JMP
 * ACD0  7E AD 4D  JMP
 * ACD3  FC 3F E0  LDD
 * ACD6  37  PSHB
 * ACD7  36  PSHA
 * ACD8  B3 08 47  SUBD
 * ACDB  FD 08 49  STD
 * ACDE  32  PULA
 * ACDF  33  PULB
 * ACE0  FD 08 47  STD
 * ACE3  CE 51 13  LDX
 * ACE6  96 06  LDAA
 * ACE8  A1 0C  CMPA
 * ACEA  23 4C  BLS
 * ACEC  A6 0D  LDAA
 * ACEE  F6 08 45  LDAB
 * ACF1  C1 02  CMPB
 * ACF3  23 02  BLS
 * ACF5  A6 0E  LDAA
 * ACF7  B1 01 D9  CMPA
 * ACFA  22 3C  BHI
 * ACFC  B6 02 84  LDAA
 * ACFF  81 05  CMPA
 * AD01  25 35  BCS
 * AD03  96 62  LDAA
 * AD05  A1 0F  CMPA
 * AD07  22 44  BHI
 * AD09  81 28  CMPA
 * AD0B  25 2B  BCS
 * AD0D  C6 01  LDAB
 * AD0F  F7 08 45  STAB
 * AD12  3C  PSHX
 * AD13  CC 00 0F  LDD
 * AD16  DE 5F  LDX
 * AD18  03  FDIV
 * AD19  FC 08 49  LDD
 * AD1C  04  LSRD
 * AD1D  F3 08 49  ADDD
 * AD20  8F  XGDX
 * AD21  02  IDIV
 * AD22  3C  PSHX
 * AD23  32  PULA
 * AD24  33  PULB
 * AD25  F7 08 4B  STAB
 * AD28  38  PULX
 * AD29  E1 00  CMPB
 * AD2B  24 25  BCC
 * AD2D  7C 08 45  INC
 * AD30  08  INX
 * AD31  B6 08 45  LDAA
 * AD34  81 05  CMPA
 * AD36  25 F1  BCS
 * AD38  B6 51 23  LDAA
 * AD3B  F6 08 45  LDAB
 * AD3E  C1 02  CMPB
 * AD40  23 03  BLS
 * AD42  B6 51 24  LDAA
 * AD45  B7 08 46  STAA
 * AD48  15 53 04  BCLR
 * AD4B  20 5C  BRA
 * AD4D  14 53 04  BSET
 * AD50  20 57  BRA
 * AD52  96 62  LDAA
 * AD54  A1 04  CMPA
 * AD56  23 E0  BLS
 * AD58  A6 08  LDAA
 * AD5A  F6 01 D9  LDAB
 * AD5D  3D  MUL
 * AD5E  05  ASLD
 * AD5F  25 05  BCS
 * AD61  C3 00 80  ADDD
 * AD64  24 02  BCC
 * AD66  86 FF  LDAA
 * AD68  36  PSHA
 * AD69  CE 51 25  LDX
 * AD6C  F6 08 45  LDAB
 * AD6F  C1 02  CMPB
 * AD71  23 03  BLS
 * AD73  CE 51 3B  LDX
 * AD76  C6 0B  LDAB
 * AD78  12 53 04 01  BRSET
 * AD7C  3A  ABX
 * AD7D  C6 28  LDAB
 * AD7F  96 62  LDAA
 * AD81  81 C8  CMPA
 * AD83  25 02  BCS
 * AD85  86 C8  LDAA
 * AD87  BD F4 BD  JSR
 * AD8A  36  PSHA
 * AD8B  B6 01 CC  LDAA
 * AD8E  C6 60  LDAB
 * AD90  CE 51 51  LDX
 * AD93  BD F4 BD  JSR
 * AD96  33  PULB
 * AD97  3D  MUL
 * AD98  05  ASLD
 * AD99  24 02  BCC
 * AD9B  86 FF  LDAA
 * AD9D  33  PULB
 * AD9E  11  CBA
 * AD9F  25 97  BCS
 * ADA1  B6 08 46  LDAA
 * ADA4  27 A7  BEQ
 * ADA6  4A  DECA
 * ADA7  20 9C  BRA
 * ADA9  39  RTS
 */
