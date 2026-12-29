/* BMHM $31 — $E286–$E2C5.
 * Clear the enabled live flag and preserve the entry latch priorities. The pump timer comparison uses the incremented byte.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pump_feedback_E286() {
LE286: X=nzv16(0x5B04);
LE289: if ((read8(X) & 0x04) == 0) transfer(0xE2C8);
LE28D: write8(0x001A,nzv8(read8(0x001A) & 0xFB));
LE290: if ((read8(0x0072) & 0x01) == 0x01) goto LE2C5;
LE294: B=nzv8(read8(0x00A7));
LE296: sub8(B,read8(0x4E88));
LE299: if (C) transfer(0xE2C8);
LE29B: A=nzv8(read8(0x0055));
LE29D: if ((read8(0x0072) & 0x02) == 0) goto LE2AC;
LE2A1: if ((read8(0x004F) & 0x10) == 0) transfer(0xE2C8);
LE2A5: sub8(A,read8(0x4E87));
LE2A8: if (!C) transfer(0xE2C8);
LE2AA: goto LE2C5;
LE2AC: B=nzv8(read8(0x022A));
LE2AF: B=inc8(B);
LE2B0: write8(0x022A,nzv8(B));
LE2B3: sub8(B,read8(0x4E85));
LE2B6: if (!C && !Z) goto LE2C2;
LE2B8: sub8(A,read8(0x4E86));
LE2BB: if (C) transfer(0xE2C8);
LE2BD: write8(0x0072,nzv8(read8(0x0072) | 0x02));
LE2C0: transfer(0xE2C8);
LE2C2: write8(0x0072,nzv8(read8(0x0072) | 0x01));
LE2C5: write8(0x001A,nzv8(read8(0x001A) | 0x04));
    transfer(0xE2C8); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E286  CE 5B 04  LDX
 * E289  1F 00 04 3B  BRCLR
 * E28D  15 1A 04  BCLR
 * E290  12 72 01 31  BRSET
 * E294  D6 A7  LDAB
 * E296  F1 4E 88  CMPB
 * E299  25 2D  BCS
 * E29B  96 55  LDAA
 * E29D  13 72 02 0B  BRCLR
 * E2A1  13 4F 10 23  BRCLR
 * E2A5  B1 4E 87  CMPA
 * E2A8  24 1E  BCC
 * E2AA  20 19  BRA
 * E2AC  F6 02 2A  LDAB
 * E2AF  5C  INCB
 * E2B0  F7 02 2A  STAB
 * E2B3  F1 4E 85  CMPB
 * E2B6  22 0A  BHI
 * E2B8  B1 4E 86  CMPA
 * E2BB  25 0B  BCS
 * E2BD  14 72 02  BSET
 * E2C0  20 06  BRA
 * E2C2  14 72 01  BSET
 * E2C5  14 1A 04  BSET
 */
