/* BMHM $31 — $E808–$E846.
 * Use strict TPS-low admission with a distinct latch and recovery budget.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_tps_low_E808() {
LE808: if ((read8(0x003B) & 0x04) == 0x04) goto LE846;
LE80C: X=nzv16(0x5B00);
LE80F: if ((read8(u16(X+0x01)) & 0x80) == 0) goto LE842;
LE813: A=nzv8(read8(0x0163));
LE816: B=nzv8(read8(0x00A6));
LE818: sub8(B,read8(u16(X+0x1F)));
LE81A: if (C) goto LE836;
LE81C: if ((read8(0x0094) & 0x02) == 0x02) goto LE842;
LE820: write8(0x0094,nzv8(read8(0x0094) | 0x02));
LE823: if ((read8(0x0017) & 0x80) == 0) goto LE842;
LE827: B=nzv8(read8(0x0020));
LE829: sub8(B,read8(u16(X+0x21)));
LE82B: if (!C) goto LE842;
LE82D: B=inc8(B);
LE82E: B=inc8(B);
LE82F: write8(0x0020,nzv8(B));
LE831: write8(0x0017,nzv8(read8(0x0017) & 0x7F));
LE834: goto LE842;
LE836: if ((read8(0x0017) & 0x80) == 0x80) goto LE842;
LE83A: A=inc8(A);
LE83B: sub8(A,read8(u16(X+0x20)));
LE83D: if (C) goto LE843;
LE83F: write8(0x0017,nzv8(read8(0x0017) | 0x80));
LE842: A=clear8();
LE843: write8(0x0163,nzv8(A));
LE846: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E808  12 3B 04 3A  BRSET
 * E80C  CE 5B 00  LDX
 * E80F  1F 01 80 2F  BRCLR
 * E813  B6 01 63  LDAA
 * E816  D6 A6  LDAB
 * E818  E1 1F  CMPB
 * E81A  25 1A  BCS
 * E81C  12 94 02 22  BRSET
 * E820  14 94 02  BSET
 * E823  13 17 80 1B  BRCLR
 * E827  D6 20  LDAB
 * E829  E1 21  CMPB
 * E82B  24 15  BCC
 * E82D  5C  INCB
 * E82E  5C  INCB
 * E82F  D7 20  STAB
 * E831  15 17 80  BCLR
 * E834  20 0C  BRA
 * E836  12 17 80 08  BRSET
 * E83A  4C  INCA
 * E83B  A1 20  CMPA
 * E83D  25 04  BCS
 * E83F  14 17 80  BSET
 * E842  4F  CLRA
 * E843  B7 01 63  STAA
 * E846  39  RTS
 */
