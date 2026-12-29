/* BMHM $31 — $E62D–$E653.
 * Scan live, enabled alternate reactions in descending bank order. Publish only $0098.3.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_primary_reaction_E62D() {
LE62D: Y=nzv16(0x5B00);
LE631: B=nzv8(0x09);
LE633: A=nzv8(read8(u16(Y+0x3C)));
LE636: A=nzv8(A & read8(u16(Y+0x33)));
LE639: X=nzv16(0x0015);
LE63C: X=u16(X+B);
LE63D: A=nzv8(A & read8(X));
LE63F: X=nzv16(0xE716);
LE642: X=u16(X+B);
LE643: A=nzv8(A & read8(X));
LE645: if (!Z) goto LE650;
LE647: Y=dec16_z(Y);
LE649: B=dec8(B);
LE64A: if (!Z) goto LE633;
LE64C: write8(0x0098,nzv8(read8(0x0098) & 0xF7));
LE64F: PC=pull16(); transfer(PC);
LE650: write8(0x0098,nzv8(read8(0x0098) | 0x08));
LE653: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E62D  18 CE 5B 00  LDY
 * E631  C6 09  LDAB
 * E633  18 A6 3C  LDAA
 * E636  18 A4 33  ANDA
 * E639  CE 00 15  LDX
 * E63C  3A  ABX
 * E63D  A4 00  ANDA
 * E63F  CE E7 16  LDX
 * E642  3A  ABX
 * E643  A4 00  ANDA
 * E645  26 09  BNE
 * E647  18 09  DEY
 * E649  5A  DECB
 * E64A  26 E7  BNE
 * E64C  15 98 08  BCLR
 * E64F  39  RTS
 * E650  14 98 08  BSET
 * E653  39  RTS
 */
