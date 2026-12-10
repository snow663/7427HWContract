/* BMHM $31 — $E51E–$E561.
 * Qualify learning separately from closed-loop selection with exact AFR and inclusive load limits.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state blm_learning_admission_E51E() {
LE51E: A=nzv8(read8(0x006F));
LE520: A=nzv8(A & 0x48);
LE522: if (!Z) goto LE55E;
LE524: A=nzv8(read8(0x0006));
LE526: sub8(A,read8(0x48D6));
LE529: if (C || Z) goto LE55E;
LE52B: A=nzv8(read8(0x024A));
LE52E: sub8(A,read8(0x48E7));
LE531: if (!Z) goto LE55E;
LE533: A=nzv8(read8(0x01C9));
LE536: sub8(A,read8(0x48D3));
LE539: if (!C && !Z) goto LE55E;
LE53B: A=nzv8(read8(0x01CF));
LE53E: B=nzv8(read8(0x400E));
LE541: nzv8(B & 0x01);
LE543: if (!Z) goto LE548;
LE545: A=nzv8(read8(0x01C6));
LE548: sub8(A,read8(0x48D5));
LE54B: if (!C && !Z) goto LE55E;
LE54D: sub8(A,read8(0x48D4));
LE550: if (C) goto LE55E;
LE552: A=nzv8(read8(0x0062));
LE554: sub8(A,read8(0x48D7));
LE557: if (!C) goto LE55E;
LE559: write8(0x003E,nzv8(read8(0x003E) | 0x02));
LE55C: goto LE561;
LE55E: write8(0x003E,nzv8(read8(0x003E) & 0xFD));
LE561: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E51E  96 6F  LDAA
 * E520  84 48  ANDA
 * E522  26 3A  BNE
 * E524  96 06  LDAA
 * E526  B1 48 D6  CMPA
 * E529  23 33  BLS
 * E52B  B6 02 4A  LDAA
 * E52E  B1 48 E7  CMPA
 * E531  26 2B  BNE
 * E533  B6 01 C9  LDAA
 * E536  B1 48 D3  CMPA
 * E539  22 23  BHI
 * E53B  B6 01 CF  LDAA
 * E53E  F6 40 0E  LDAB
 * E541  C5 01  BITB
 * E543  26 03  BNE
 * E545  B6 01 C6  LDAA
 * E548  B1 48 D5  CMPA
 * E54B  22 11  BHI
 * E54D  B1 48 D4  CMPA
 * E550  25 0C  BCS
 * E552  96 62  LDAA
 * E554  B1 48 D7  CMPA
 * E557  24 05  BCC
 * E559  14 3E 02  BSET
 * E55C  20 03  BRA
 * E55E  15 3E 02  BCLR
 * E561  39  RTS
 */
