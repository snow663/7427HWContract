/* BMHM $31 — $E4EA–$E51C.
 * Keep literal entry thresholds and distinguish warmup short-term mode from closed-loop bits.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state closed_loop_mode_E4EA() {
LE4EA: A=nzv8(read8(0x0006));
LE4EC: sub8(A,read8(0x48D0));
LE4EF: if (C || Z) goto LE519;
LE4F1: if ((read8(0x0086) & 0x40) == 0) goto LE4FC;
LE4F5: A=nzv8(read8(0x0801));
LE4F8: A=nzv8(A & 0x03);
LE4FA: if (!Z) goto LE519;
LE4FC: write8(0x0046,nzv8(read8(0x0046) | 0x80));
LE4FF: write8(0x003E,nzv8(read8(0x003E) | 0xA0));
LE502: if ((read8(0x0050) & 0x02) == 0) transfer(0xE51E);
LE506: write8(0x003E,nzv8(read8(0x003E) & 0x7D));
LE509: transfer(0xE561);
LE50B: write8(0x0052,nzv8(read8(0x0052) | 0x80));
LE50E: A=nzv8(read8(0x024A));
LE511: sub8(A,read8(0x48E9));
LE514: if (!C) goto LE519;
LE516: write8(0x0052,nzv8(read8(0x0052) & 0x7F));
LE519: write8(0x003E,nzv8(read8(0x003E) & 0x5D));
LE51C: transfer(0xE561);
}

/* Exact reviewed PC/byte anchors:
 * E4EA  96 06  LDAA
 * E4EC  B1 48 D0  CMPA
 * E4EF  23 28  BLS
 * E4F1  13 86 40 07  BRCLR
 * E4F5  B6 08 01  LDAA
 * E4F8  84 03  ANDA
 * E4FA  26 1D  BNE
 * E4FC  14 46 80  BSET
 * E4FF  14 3E A0  BSET
 * E502  13 50 02 18  BRCLR
 * E506  15 3E 82  BCLR
 * E509  20 56  BRA
 * E50B  14 52 80  BSET
 * E50E  B6 02 4A  LDAA
 * E511  B1 48 E9  CMPA
 * E514  24 03  BCC
 * E516  15 52 80  BCLR
 * E519  15 3E A2  BCLR
 * E51C  20 43  BRA
 */
