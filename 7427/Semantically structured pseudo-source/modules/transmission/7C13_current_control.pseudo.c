/* BMHM $31 — force-current calculation and battery-qualified observation.
 * Entry $7C13 is called from $7B9B. RTS at $7D20 returns to $7B9E.
 * The caller reloads $014C into B, sets A to $06, and writes D at $7BA3.
 * That caller sequence is owned by the $7B6D tick-service module.
 * ror8/rol8 rotate through carry; asr8 replicates sign. These update
 * NZVC, with V=N xor C. test8 sets NZ and clears VC. H is preserved.
 * Other conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state force_current_control_7C13() {
L7C13: if (read8(0x004C) & 0x20) goto L7C25;
L7C17: A=clear8();
L7C18: B=clear8();
L7C19: write16(0x0150,nzv16(D));
L7C1C: write8(0x014C,nzv8(A));
L7C1F: write8(0x014F,nzv8(A));
L7C22: goto L7CA8;

    // Save signed prior-error × gain. The sign test and correction reread RAM.
L7C25: A=nzv8(read8(0x014F));
L7C28: B=nzv8(read8(0x0154));
L7C2B: D=u16(A*B); C=bit(D,7);
L7C2C: test8(read8(0x014F));
L7C2F: if (!N) goto L7C34;
L7C31: A=sub8(A,read8(0x0154));
L7C34: push8(B);
L7C35: push8(A);

    // Limit demand, saturate the subtraction, and remove errors of ±1.
L7C36: A=nzv8(read8(0x014D));
L7C39: sub8(A,0x39);
L7C3B: if (C || Z) goto L7C3F;
L7C3D: A=nzv8(0x39);
L7C3F: A=sub8(A,read8(0x014E));
L7C42: A=ror8(A);
L7C43: A=rol8(A);
L7C44: if (!V) goto L7C4A;
L7C46: A=nzv8(0x7F);
L7C48: A=add8(A,0,C);
L7C4A: sub8(A,0x01);
L7C4C: if (Z) goto L7C52;
L7C4E: sub8(A,0xFF);
L7C50: if (!Z) goto L7C53;
L7C52: A=clear8();
L7C53: write8(0x014F,nzv8(A));

    // Subtract the saved product from the new signed-error product.
L7C56: B=nzv8(read8(0x0153));
L7C59: D=u16(A*B); C=bit(D,7);
L7C5A: test8(read8(0x014F));
L7C5D: if (!N) goto L7C62;
L7C5F: A=sub8(A,read8(0x0153));
L7C62: X=u16(SP+1);
L7C63: D=sub16(D,read16(X));
L7C65: if (!V) goto L7C6E;
L7C67: D=nzv16(0x8000);
L7C6A: B=sub8_with_borrow(B,0,C);
L7C6C: A=sub8_with_borrow(A,0,C);
L7C6E: A=asr8(A);
L7C6F: B=ror8(B);
L7C70: A=asr8(A);
L7C71: B=ror8(B);
L7C72: B=add8(B,0,C);
L7C74: A=add8(A,0,C);
L7C76: X=pull16(); // Discard the saved product into X, preserving its stack effects.

    // The nonnegative route compares a wrapped sum; the negative route uses carry.
L7C77: test8(A);
L7C78: if (N) goto L7C88;
L7C7A: D=add16(D,read16(0x0150));
L7C7D: sub16(D,0x0E00);
L7C81: if (C || Z) goto L7C96;
L7C83: D=nzv16(0x0E00);
L7C86: goto L7C96;
L7C88: D=add16(D,read16(0x0150));
L7C8B: if (!C) goto L7C93;
L7C8D: sub16(D,0);
L7C91: if (!C) goto L7C96; // Unsigned compare to zero cannot borrow.
L7C93: D=nzv16(0);
L7C96: write16(0x0150,nzv16(D));
L7C99: X=nzv16(0x0E00);
L7C9C: fdiv();
L7C9D: swap(D,X);
L7C9E: D=add16(D,0x0080);
L7CA1: if (!C) goto L7CA5;
L7CA3: A=nzv8(0xFF);
L7CA5: write8(0x014C,nzv8(A));

    // Observe full-scale command with both flags clear; classify on expiry.
L7CA8: if (read8(0x008E) & 0x80) goto L7CE3;
L7CAC: if (read8(0x0086) & 0x01) goto L7CE3;
L7CB0: D=nzv16(read16(0x0150));
L7CB3: sub16(D,0x0E00);
L7CB7: if (!Z) goto L7CE3;
L7CB9: A=nzv8(read8(0x00FC));
L7CBB: A=inc8(A);
L7CBC: sub8(A,read8(0x6E54));
L7CBF: if (C || Z) goto L7CE1;
L7CC1: clear_memory8(0x00FC);
L7CC4: A=nzv8(read8(0x6E56));
L7CC7: A=sub8(A,read8(0x6E55));
L7CCA: B=nzv8(read8(0x00B5));
L7CCC: D=u16(A*B); C=bit(D,7);
L7CCD: D=add16(D,0x0080);
L7CD0: A=add8(A,read8(0x6E55));
L7CD3: sub8(A,read8(0x00A7));
L7CD5: if (C || Z) goto L7CDC;
L7CD7: write8(0x0086,nzv8(read8(0x0086) | 0x01));
L7CDA: goto L7CE3;
L7CDC: write8(0x008E,nzv8(read8(0x008E) | 0x80));
L7CDF: goto L7CE3;
L7CE1: write8(0x00FC,nzv8(A));

    // Retest live flags and accumulator. Inhibit recovery uses its own knots.
L7CE3: if (read8(0x008E) & 0x80) goto L7CF7;
L7CE7: if (read8(0x0086) & 0x01) goto L7CF7;
L7CEB: D=nzv16(read16(0x0150));
L7CEE: sub16(D,0x0E00);
L7CF2: if (!C) goto L7CF7;
L7CF4: clear_memory8(0x00FC);
L7CF7: if (!(read8(0x0086) & 0x01)) goto L7D20;
L7CFB: A=nzv8(read8(0x6E58));
L7CFE: A=sub8(A,read8(0x6E57));
L7D01: B=nzv8(read8(0x00B5));
L7D03: D=u16(A*B); C=bit(D,7);
L7D04: D=add16(D,0x0080);
L7D07: A=add8(A,read8(0x6E57));
L7D0A: sub8(A,read8(0x00A7));
L7D0C: if (!C) goto L7D20;
L7D0E: A=nzv8(read8(0x00FC));
L7D10: A=inc8(A);
L7D11: sub8(A,read8(0x6E54));
L7D14: if (C || Z) goto L7D1E;
L7D16: clear_memory8(0x00FC);
L7D19: write8(0x0086,nzv8(read8(0x0086) & 0xFE));
L7D1C: goto L7D20;
L7D1E: write8(0x00FC,nzv8(A));
L7D20: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7C13  12 4C 20 0E  BRSET
 * 7C17  4F  CLRA
 * 7C18  5F  CLRB
 * 7C19  FD 01 50  STD
 * 7C1C  B7 01 4C  STAA
 * 7C1F  B7 01 4F  STAA
 * 7C22  7E 7C A8  JMP
 * 7C25  B6 01 4F  LDAA
 * 7C28  F6 01 54  LDAB
 * 7C2B  3D  MUL
 * 7C2C  7D 01 4F  TST
 * 7C2F  2A 03  BPL
 * 7C31  B0 01 54  SUBA
 * 7C34  37  PSHB
 * 7C35  36  PSHA
 * 7C36  B6 01 4D  LDAA
 * 7C39  81 39  CMPA
 * 7C3B  23 02  BLS
 * 7C3D  86 39  LDAA
 * 7C3F  B0 01 4E  SUBA
 * 7C42  46  RORA
 * 7C43  49  ROLA
 * 7C44  28 04  BVC
 * 7C46  86 7F  LDAA
 * 7C48  89 00  ADCA
 * 7C4A  81 01  CMPA
 * 7C4C  27 04  BEQ
 * 7C4E  81 FF  CMPA
 * 7C50  26 01  BNE
 * 7C52  4F  CLRA
 * 7C53  B7 01 4F  STAA
 * 7C56  F6 01 53  LDAB
 * 7C59  3D  MUL
 * 7C5A  7D 01 4F  TST
 * 7C5D  2A 03  BPL
 * 7C5F  B0 01 53  SUBA
 * 7C62  30  TSX
 * 7C63  A3 00  SUBD
 * 7C65  28 07  BVC
 * 7C67  CC 80 00  LDD
 * 7C6A  C2 00  SBCB
 * 7C6C  82 00  SBCA
 * 7C6E  47  ASRA
 * 7C6F  56  RORB
 * 7C70  47  ASRA
 * 7C71  56  RORB
 * 7C72  C9 00  ADCB
 * 7C74  89 00  ADCA
 * 7C76  38  PULX
 * 7C77  4D  TSTA
 * 7C78  2B 0E  BMI
 * 7C7A  F3 01 50  ADDD
 * 7C7D  1A 83 0E 00  CPD
 * 7C81  23 13  BLS
 * 7C83  CC 0E 00  LDD
 * 7C86  20 0E  BRA
 * 7C88  F3 01 50  ADDD
 * 7C8B  24 06  BCC
 * 7C8D  1A 83 00 00  CPD
 * 7C91  24 03  BCC
 * 7C93  CC 00 00  LDD
 * 7C96  FD 01 50  STD
 * 7C99  CE 0E 00  LDX
 * 7C9C  03  FDIV
 * 7C9D  8F  XGDX
 * 7C9E  C3 00 80  ADDD
 * 7CA1  24 02  BCC
 * 7CA3  86 FF  LDAA
 * 7CA5  B7 01 4C  STAA
 * 7CA8  12 8E 80 37  BRSET
 * 7CAC  12 86 01 33  BRSET
 * 7CB0  FC 01 50  LDD
 * 7CB3  1A 83 0E 00  CPD
 * 7CB7  26 2A  BNE
 * 7CB9  96 FC  LDAA
 * 7CBB  4C  INCA
 * 7CBC  B1 6E 54  CMPA
 * 7CBF  23 20  BLS
 * 7CC1  7F 00 FC  CLR
 * 7CC4  B6 6E 56  LDAA
 * 7CC7  B0 6E 55  SUBA
 * 7CCA  D6 B5  LDAB
 * 7CCC  3D  MUL
 * 7CCD  C3 00 80  ADDD
 * 7CD0  BB 6E 55  ADDA
 * 7CD3  91 A7  CMPA
 * 7CD5  23 05  BLS
 * 7CD7  14 86 01  BSET
 * 7CDA  20 07  BRA
 * 7CDC  14 8E 80  BSET
 * 7CDF  20 02  BRA
 * 7CE1  97 FC  STAA
 * 7CE3  12 8E 80 10  BRSET
 * 7CE7  12 86 01 0C  BRSET
 * 7CEB  FC 01 50  LDD
 * 7CEE  1A 83 0E 00  CPD
 * 7CF2  24 03  BCC
 * 7CF4  7F 00 FC  CLR
 * 7CF7  13 86 01 25  BRCLR
 * 7CFB  B6 6E 58  LDAA
 * 7CFE  B0 6E 57  SUBA
 * 7D01  D6 B5  LDAB
 * 7D03  3D  MUL
 * 7D04  C3 00 80  ADDD
 * 7D07  BB 6E 57  ADDA
 * 7D0A  91 A7  CMPA
 * 7D0C  24 12  BCC
 * 7D0E  96 FC  LDAA
 * 7D10  4C  INCA
 * 7D11  B1 6E 54  CMPA
 * 7D14  23 08  BLS
 * 7D16  7F 00 FC  CLR
 * 7D19  15 86 01  BCLR
 * 7D1C  20 02  BRA
 * 7D1E  97 FC  STAA
 * 7D20  39  RTS
 */
