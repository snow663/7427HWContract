/* BMHM $31 — $E5F1–$E60A.
 * Prioritize the explicitly enabled supply faults. The fallback tests only byte $0100.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_supply_reaction_E5F1() {
LE5F1: A=nzv8(read8(0x5B2F));
LE5F4: A=nzv8(A & read8(0x001A));
LE5F6: A=nzv8(A & 0x18);
LE5F8: if (!Z) goto LE603;
LE5FA: if ((read8(0x0086) & 0x80) == 0x80) goto LE607;
LE5FE: test8(read8(0x0100));
LE601: if (!Z) goto LE607;
LE603: write8(0x0099,nzv8(read8(0x0099) | 0x08));
LE606: PC=pull16(); transfer(PC);
LE607: write8(0x0099,nzv8(read8(0x0099) & 0xF7));
LE60A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E5F1  B6 5B 2F  LDAA
 * E5F4  94 1A  ANDA
 * E5F6  84 18  ANDA
 * E5F8  26 09  BNE
 * E5FA  12 86 80 09  BRSET
 * E5FE  7D 01 00  TST
 * E601  26 04  BNE
 * E603  14 99 08  BSET
 * E606  39  RTS
 * E607  15 99 08  BCLR
 * E60A  39  RTS
 */
