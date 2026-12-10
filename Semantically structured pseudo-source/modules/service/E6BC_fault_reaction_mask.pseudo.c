/* BMHM $31 — $E6BC–$E6E3.
 * X points one byte before the first mask. Descending bank reads use complemented alternate bits. B and Y are restored; TSTA describes the returned match.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_reaction_mask_E6BC() {
LE6BC: push16(Y);
LE6BE: push8(B);
LE6BF: Y=nzv16(0x5B00);
LE6C3: B=nzv8(0x09);
LE6C5: X=u16(X+B);
LE6C6: A=nzv8(read8(u16(Y+0x3C)));
LE6C9: A=nzv8(~A); C=1;
LE6CA: A=nzv8(A & read8(u16(Y+0x33)));
LE6CD: push16(X);
LE6CE: X=nzv16(0x0015);
LE6D1: X=u16(X+B);
LE6D2: A=nzv8(A & read8(X));
LE6D4: X=pull16();
LE6D5: A=nzv8(A & read8(X));
LE6D7: if (!Z) goto LE6DF;
LE6D9: X=dec16_z(X);
LE6DA: Y=dec16_z(Y);
LE6DC: B=dec8(B);
LE6DD: if (!Z) goto LE6C6;
LE6DF: B=pull8();
LE6E0: Y=pull16();
LE6E2: test8(A);
LE6E3: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E6BC  18 3C  PSHY
 * E6BE  37  PSHB
 * E6BF  18 CE 5B 00  LDY
 * E6C3  C6 09  LDAB
 * E6C5  3A  ABX
 * E6C6  18 A6 3C  LDAA
 * E6C9  43  COMA
 * E6CA  18 A4 33  ANDA
 * E6CD  3C  PSHX
 * E6CE  CE 00 15  LDX
 * E6D1  3A  ABX
 * E6D2  A4 00  ANDA
 * E6D4  38  PULX
 * E6D5  A4 00  ANDA
 * E6D7  26 06  BNE
 * E6D9  09  DEX
 * E6DA  18 09  DEY
 * E6DC  5A  DECB
 * E6DD  26 E7  BNE
 * E6DF  33  PULB
 * E6E0  18 38  PULY
 * E6E2  4D  TSTA
 * E6E3  39  RTS
 */
