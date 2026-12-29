/* BMHM $31 — $E6F5–$E716.
 * Try the masked range fault before the slip fault. The caller may immediately replace $00A2.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_range_reaction_E6F5() {
LE6F5: A=nzv8(read8(0x5B35));
LE6F8: A=nzv8(~A); C=1;
LE6F9: A=nzv8(A & read8(0x5B2C));
LE6FC: A=nzv8(A & read8(0x0017));
LE6FE: A=nzv8(A & 0x02);
LE700: if (!Z) goto LE70F;
LE702: A=nzv8(read8(0x5B3A));
LE705: A=nzv8(~A); C=1;
LE706: A=nzv8(A & read8(0x5B31));
LE709: A=nzv8(A & read8(0x001C));
LE70B: A=nzv8(A & 0x20);
LE70D: if (Z) goto LE713;
LE70F: write8(0x0098,nzv8(read8(0x0098) | 0x04));
LE712: PC=pull16(); transfer(PC);
LE713: write8(0x0098,nzv8(read8(0x0098) & 0xFB));
LE716: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E6F5  B6 5B 35  LDAA
 * E6F8  43  COMA
 * E6F9  B4 5B 2C  ANDA
 * E6FC  94 17  ANDA
 * E6FE  84 02  ANDA
 * E700  26 0D  BNE
 * E702  B6 5B 3A  LDAA
 * E705  43  COMA
 * E706  B4 5B 31  ANDA
 * E709  94 1C  ANDA
 * E70B  84 20  ANDA
 * E70D  27 04  BEQ
 * E70F  14 98 04  BSET
 * E712  39  RTS
 * E713  15 98 04  BCLR
 * E716  39  RTS
 */
