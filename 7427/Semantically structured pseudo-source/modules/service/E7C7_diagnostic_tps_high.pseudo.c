/* BMHM $31 — $E7C7–$E807.
 * Use strict TPS-high admission, followed by the first-good-observation budget.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_tps_high_E7C7() {
LE7C7: if ((read8(0x003B) & 0x04) == 0x04) goto LE807;
LE7CB: X=nzv16(0x5B00);
LE7CE: if ((read8(X) & 0x01) == 0) goto LE803;
LE7D2: A=nzv8(read8(0x0162));
LE7D5: B=nzv8(read8(0x00A6));
LE7D7: sub8(B,read8(u16(X+0x1C)));
LE7D9: if (!C && !Z) goto LE7F6;
LE7DB: if ((read8(0x0094) & 0x01) == 0x01) goto LE803;
LE7DF: write8(0x0094,nzv8(read8(0x0094) | 0x01));
LE7E2: if ((read8(0x0016) & 0x01) == 0) goto LE803;
LE7E6: B=nzv8(read8(0x001F));
LE7E8: sub8(B,read8(0x5B1E));
LE7EB: if (!C) goto LE803;
LE7ED: B=inc8(B);
LE7EE: B=inc8(B);
LE7EF: write8(0x001F,nzv8(B));
LE7F1: write8(0x0016,nzv8(read8(0x0016) & 0xFE));
LE7F4: goto LE803;
LE7F6: if ((read8(0x0016) & 0x01) == 0x01) goto LE803;
LE7FA: A=inc8(A);
LE7FB: sub8(A,read8(0x5B1D));
LE7FE: if (C) goto LE804;
LE800: write8(0x0016,nzv8(read8(0x0016) | 0x01));
LE803: A=clear8();
LE804: write8(0x0162,nzv8(A));
LE807: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E7C7  12 3B 04 3C  BRSET
 * E7CB  CE 5B 00  LDX
 * E7CE  1F 00 01 31  BRCLR
 * E7D2  B6 01 62  LDAA
 * E7D5  D6 A6  LDAB
 * E7D7  E1 1C  CMPB
 * E7D9  22 1B  BHI
 * E7DB  12 94 01 24  BRSET
 * E7DF  14 94 01  BSET
 * E7E2  13 16 01 1D  BRCLR
 * E7E6  D6 1F  LDAB
 * E7E8  F1 5B 1E  CMPB
 * E7EB  24 16  BCC
 * E7ED  5C  INCB
 * E7EE  5C  INCB
 * E7EF  D7 1F  STAB
 * E7F1  15 16 01  BCLR
 * E7F4  20 0D  BRA
 * E7F6  12 16 01 09  BRSET
 * E7FA  4C  INCA
 * E7FB  B1 5B 1D  CMPA
 * E7FE  25 04  BCS
 * E800  14 16 01  BSET
 * E803  4F  CLRA
 * E804  B7 01 62  STAA
 * E807  39  RTS
 */
