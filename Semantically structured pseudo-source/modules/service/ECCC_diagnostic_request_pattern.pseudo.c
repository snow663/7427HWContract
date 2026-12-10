/* BMHM $31 — $ECCC–$ECFE.
 * Qualify the illegal request and clear once on the first good observation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_request_pattern_ECCC() {
LECCC: if ((read8(0x003B) & 0x04) == 0x04) goto LECFE;
LECD0: X=nzv16(0x5B00);
LECD3: if ((read8(u16(X+0x07)) & 0x20) == 0) goto LECFA;
LECD7: A=nzv8(read8(0x0179));
LECDA: if ((read8(0x009F) & 0x08) == 0x08) goto LECEE;
LECDE: if ((read8(0x0095) & 0x40) == 0x40) goto LECFA;
LECE2: write8(0x0095,nzv8(read8(0x0095) | 0x40));
LECE5: if ((read8(0x001D) & 0x20) == 0) goto LECFA;
LECE9: write8(0x001D,nzv8(read8(0x001D) & 0xDF));
LECEC: goto LECFA;
LECEE: if ((read8(0x001D) & 0x20) == 0x20) goto LECFA;
LECF2: A=inc8(A);
LECF3: sub8(A,read8(u16(X+0x9D)));
LECF5: if (C) goto LECFB;
LECF7: write8(0x001D,nzv8(read8(0x001D) | 0x20));
LECFA: A=clear8();
LECFB: write8(0x0179,nzv8(A));
LECFE: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ECCC  12 3B 04 2E  BRSET
 * ECD0  CE 5B 00  LDX
 * ECD3  1F 07 20 23  BRCLR
 * ECD7  B6 01 79  LDAA
 * ECDA  12 9F 08 10  BRSET
 * ECDE  12 95 40 18  BRSET
 * ECE2  14 95 40  BSET
 * ECE5  13 1D 20 11  BRCLR
 * ECE9  15 1D 20  BCLR
 * ECEC  20 0C  BRA
 * ECEE  12 1D 20 08  BRSET
 * ECF2  4C  INCA
 * ECF3  A1 9D  CMPA
 * ECF5  25 04  BCS
 * ECF7  14 1D 20  BSET
 * ECFA  4F  CLRA
 * ECFB  B7 01 79  STAA
 * ECFE  39  RTS
 */
