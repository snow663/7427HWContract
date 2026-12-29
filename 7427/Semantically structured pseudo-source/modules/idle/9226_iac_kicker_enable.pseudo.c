/* BMHM $31 — 9226..923F;9 rooted starts.
 * An already active kicker skips the baseline and timer initialization. Every route clears the request at 004B.7. The TPS-zero update writes only the high byte.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_kicker_enable_9226() {
L9226: if ((read8(0x37) & 0x04) == 0x04) goto L923C;
L922A: A = nzv8(read8(0x02B1));
L922D: A = add8(A, read8(0x50D5), 0);
L9230: write8(0x02F6, nzv8(A));
L9233: A = nzv8(read8(0x50D3));
L9236: write8(0x088D, nzv8(A));
L9239: write8(0x37, nzv8(read8(0x37) | 0x04));
L923C: write8(0x4B, nzv8(read8(0x4B) & 0x7F));
L923F: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9226  12 37 04 12  BRSET
 * 922A  B6 02 B1  LDAA
 * 922D  BB 50 D5  ADDA
 * 9230  B7 02 F6  STAA
 * 9233  B6 50 D3  LDAA
 * 9236  B7 08 8D  STAA
 * 9239  14 37 04  BSET
 * 923C  15 4B 80  BCLR
 * 923F  39  RTS
 */
