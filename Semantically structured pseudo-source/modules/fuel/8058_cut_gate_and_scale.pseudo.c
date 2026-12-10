/* BMHM $31 — $8058–$8109.
 * Entry-qualified speed/RPM cut gates share the span with the callable
 * $80EE and $80FC scale entries. $8106 and $8109 are the no-cut continuations.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state cut_gate_and_scale_8058() {
L8058: if ((read8(0x0016) & 0x10) == 0x10) goto L809C;
L805C: X=nzv16(0x400F);
L805F: if ((read8(X) & 0x80) == 0x80) goto L8073;
L8063: A=nzv8(read8(0x5155));
L8066: if ((read8(0x0041) & 0x20) == 0x20) goto L8070;
L806A: A=nzv8(read8(0x084D));
L806D: if (Z) goto L809C;
L806F: A=dec8(A);
L8070: write8(0x084D,nzv8(A));
L8073: A=nzv8(read8(0x0812));
L8076: sub8(A,read8(0x5156));
L8079: if (!C && !Z) goto L809C;
L807B: A=nzv8(read8(0x01D9));
L807E: sub8(A,read8(0x5159));
L8081: if (C || Z) goto L809C;
L8083: A=nzv8(read8(0x5157));
L8086: if ((read8(0x0053) & 0x08) == 0) goto L808D;
L808A: A=nzv8(read8(0x5158));
L808D: sub8(A,read8(0x0061));
L808F: if (C) goto L8096;
L8091: write8(0x0053,nzv8(read8(0x0053) & 0xF7));
L8094: goto L809C;
L8096: write8(0x0053,nzv8(read8(0x0053) | 0x08));
L8099: transfer(0x821D);
L809C: X=nzv16(0x400F);
L809F: if ((read8(X) & 0x01) == 0) goto L80A7;
L80A3: if ((read8(0x006F) & 0x34) == 0) goto L8106;
L80A7: X=nzv16(0x4967);
L80AA: Y=nzv16(0x496B);
L80AE: if ((read8(0x0046) & 0x10) == 0) goto L80B5;
L80B2: X=inc16_z(X);
L80B3: Y=inc16_z(Y);
L80B5: if ((read8(0x0016) & 0x10) == 0x10) goto L80BD;
L80B9: if ((read8(0x0099) & 0x03) == 0) goto L80BF;
L80BD: X=inc16_z(X);
L80BE: X=inc16_z(X);
L80BF: B=nzv8(read8(0x0062));
L80C1: sub8(B,read8(X));
L80C3: if (!C && !Z) goto L80E2;
L80C5: B=nzv8(read8(0x0284));
L80C8: sub8(B,read8(Y));
L80CB: if (C || Z) goto L8106;
L80CD: B=nzv8(read8(0x0062));
L80CF: sub8(B,read8(0x4966));
L80D2: if (C || Z) goto L8106;
L80D4: B=nzv8(read8(0x026A));
L80D7: sub8(B,read8(0x4965));
L80DA: if (!C) goto L80E2;
L80DC: B=inc8(B);
L80DD: write8(0x026A,nzv8(B));
L80E0: goto L8109;
L80E2: write8(0x0046,nzv8(read8(0x0046) | 0x10));
L80E5: D=nzv16(0x0000);
L80E8: write16(0x024E,nzv16(D));
L80EB: transfer(0x821D);

L80EE: push8(A);
L80EF: D=nzv16(read16(0x024E));
L80F2: D=asld(D);
L80F3: if (!C) goto L80F8;
L80F5: D=nzv16(0xFFFF);
L80F8: write16(0x024E,nzv16(D));
L80FB: A=pull8();

L80FC: X=nzv16(0x024E);
L80FF: call_resident(0xF550,0x8102);
L8102: write16(0x024E,nzv16(D));
L8105: PC=pull16(); transfer(PC);

L8106: clear_memory8(0x026A);
L8109: write8(0x0046,nzv8(read8(0x0046) & 0xEF));
    transfer(0x810C); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8058  12 16 10 40  BRSET
 * 805C  CE 40 0F  LDX
 * 805F  1E 00 80 10  BRSET
 * 8063  B6 51 55  LDAA
 * 8066  12 41 20 06  BRSET
 * 806A  B6 08 4D  LDAA
 * 806D  27 2D  BEQ
 * 806F  4A  DECA
 * 8070  B7 08 4D  STAA
 * 8073  B6 08 12  LDAA
 * 8076  B1 51 56  CMPA
 * 8079  22 21  BHI
 * 807B  B6 01 D9  LDAA
 * 807E  B1 51 59  CMPA
 * 8081  23 19  BLS
 * 8083  B6 51 57  LDAA
 * 8086  13 53 08 03  BRCLR
 * 808A  B6 51 58  LDAA
 * 808D  91 61  CMPA
 * 808F  25 05  BCS
 * 8091  15 53 08  BCLR
 * 8094  20 06  BRA
 * 8096  14 53 08  BSET
 * 8099  7E 82 1D  JMP
 * 809C  CE 40 0F  LDX
 * 809F  1F 00 01 04  BRCLR
 * 80A3  13 6F 34 5F  BRCLR
 * 80A7  CE 49 67  LDX
 * 80AA  18 CE 49 6B  LDY
 * 80AE  13 46 10 03  BRCLR
 * 80B2  08  INX
 * 80B3  18 08  INY
 * 80B5  12 16 10 04  BRSET
 * 80B9  13 99 03 02  BRCLR
 * 80BD  08  INX
 * 80BE  08  INX
 * 80BF  D6 62  LDAB
 * 80C1  E1 00  CMPB
 * 80C3  22 1D  BHI
 * 80C5  F6 02 84  LDAB
 * 80C8  18 E1 00  CMPB
 * 80CB  23 39  BLS
 * 80CD  D6 62  LDAB
 * 80CF  F1 49 66  CMPB
 * 80D2  23 32  BLS
 * 80D4  F6 02 6A  LDAB
 * 80D7  F1 49 65  CMPB
 * 80DA  24 06  BCC
 * 80DC  5C  INCB
 * 80DD  F7 02 6A  STAB
 * 80E0  20 27  BRA
 * 80E2  14 46 10  BSET
 * 80E5  CC 00 00  LDD
 * 80E8  FD 02 4E  STD
 * 80EB  7E 82 1D  JMP
 * 80EE  36  PSHA
 * 80EF  FC 02 4E  LDD
 * 80F2  05  ASLD
 * 80F3  24 03  BCC
 * 80F5  CC FF FF  LDD
 * 80F8  FD 02 4E  STD
 * 80FB  32  PULA
 * 80FC  CE 02 4E  LDX
 * 80FF  BD F5 50  JSR
 * 8102  FD 02 4E  STD
 * 8105  39  RTS
 * 8106  7F 02 6A  CLR
 * 8109  15 46 10  BCLR
 */
