/* BMHM $31 — $E5CF–$E5F0.
 * Scan the high and low TPS sources through independent enable and suppression masks.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_tps_reaction_E5CF() {
LE5CF: A=nzv8(read8(0x5B34));
LE5D2: A=nzv8(~A); C=1;
LE5D3: A=nzv8(A & read8(0x5B2B));
LE5D6: A=nzv8(A & read8(0x0016));
LE5D8: A=nzv8(A & 0x01);
LE5DA: if (!Z) goto LE5E9;
LE5DC: A=nzv8(read8(0x5B35));
LE5DF: A=nzv8(~A); C=1;
LE5E0: A=nzv8(A & read8(0x5B2C));
LE5E3: A=nzv8(A & read8(0x0017));
LE5E5: A=nzv8(A & 0x80);
LE5E7: if (Z) goto LE5ED;
LE5E9: write8(0x0098,nzv8(read8(0x0098) | 0x01));
LE5EC: PC=pull16(); transfer(PC);
LE5ED: write8(0x0098,nzv8(read8(0x0098) & 0xFE));
LE5F0: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E5CF  B6 5B 34  LDAA
 * E5D2  43  COMA
 * E5D3  B4 5B 2B  ANDA
 * E5D6  94 16  ANDA
 * E5D8  84 01  ANDA
 * E5DA  26 0D  BNE
 * E5DC  B6 5B 35  LDAA
 * E5DF  43  COMA
 * E5E0  B4 5B 2C  ANDA
 * E5E3  94 17  ANDA
 * E5E5  84 80  ANDA
 * E5E7  27 04  BEQ
 * E5E9  14 98 01  BSET
 * E5EC  39  RTS
 * E5ED  15 98 01  BCLR
 * E5F0  39  RTS
 */
