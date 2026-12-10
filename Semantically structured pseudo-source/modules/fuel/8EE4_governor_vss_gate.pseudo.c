/* BMHM $31 — $8EE4–$8F38.
 * Use filtered speed including the fraction, with a high-byte-only entry seed and strict release.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_vss_gate_8EE4() {
L8EE4: A=nzv8(read8(0x50DA));
L8EE7: if (Z) goto L8F38;
L8EE9: D=nzv16(read16(0x0284));
L8EEC: A=sub8(A,read8(0x50DA));
L8EEF: if (C) goto L8F17;
L8EF1: D=asld(D);
L8EF2: if (C) goto L8EF7;
L8EF4: D=asld(D);
L8EF5: if (!C) goto L8EFA;
L8EF7: D=nzv16(0xFFFF);
L8EFA: write8(0x0294,nzv8(A));
L8EFD: write8(0x0075,nzv8(read8(0x0075) | 0x40));
L8F00: if ((read8(0x0075) & 0x80) == 0x80) goto L8F33;
L8F04: A=nzv8(read8(0x50E1));
L8F07: sub8(A,read8(0x01D9));
L8F0A: if (C) goto L8F0F;
L8F0C: A=nzv8(read8(0x01D9));
L8F0F: write8(0x0286,nzv8(A));
L8F12: write8(0x0075,nzv8(read8(0x0075) | 0x80));
L8F15: goto L8F33;
L8F17: A=neg8(A);
L8F18: B=neg8(B);
L8F19: A=sub8_with_borrow(A,0x00,C);
L8F1B: D=asld(D);
L8F1C: if (C) goto L8F21;
L8F1E: D=asld(D);
L8F1F: if (!C) goto L8F24;
L8F21: D=nzv16(0xFFFF);
L8F24: write8(0x0294,nzv8(A));
L8F27: write8(0x0075,nzv8(read8(0x0075) & 0xBF));
L8F2A: if ((read8(0x0075) & 0x80) == 0) goto L8F38;
L8F2E: sub8(A,read8(0x50DB));
L8F31: if (!C) goto L8F38;
L8F33: write8(0x0075,nzv8(read8(0x0075) & 0xEC));
L8F36: transfer(0x8F3B);
L8F38: write8(0x0075,nzv8(read8(0x0075) & 0x7F));
    transfer(0x8F3B); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8EE4  B6 50 DA  LDAA
 * 8EE7  27 4F  BEQ
 * 8EE9  FC 02 84  LDD
 * 8EEC  B0 50 DA  SUBA
 * 8EEF  25 26  BCS
 * 8EF1  05  ASLD
 * 8EF2  25 03  BCS
 * 8EF4  05  ASLD
 * 8EF5  24 03  BCC
 * 8EF7  CC FF FF  LDD
 * 8EFA  B7 02 94  STAA
 * 8EFD  14 75 40  BSET
 * 8F00  12 75 80 2F  BRSET
 * 8F04  B6 50 E1  LDAA
 * 8F07  B1 01 D9  CMPA
 * 8F0A  25 03  BCS
 * 8F0C  B6 01 D9  LDAA
 * 8F0F  B7 02 86  STAA
 * 8F12  14 75 80  BSET
 * 8F15  20 1C  BRA
 * 8F17  40  NEGA
 * 8F18  50  NEGB
 * 8F19  82 00  SBCA
 * 8F1B  05  ASLD
 * 8F1C  25 03  BCS
 * 8F1E  05  ASLD
 * 8F1F  24 03  BCC
 * 8F21  CC FF FF  LDD
 * 8F24  B7 02 94  STAA
 * 8F27  15 75 40  BCLR
 * 8F2A  13 75 80 0A  BRCLR
 * 8F2E  B1 50 DB  CMPA
 * 8F31  24 05  BCC
 * 8F33  15 75 13  BCLR
 * 8F36  20 03  BRA
 * 8F38  15 75 80  BCLR
 */
