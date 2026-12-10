/* BMHM $31 — $E75F–$E792.
 * A sample strictly below the threshold qualifies the low fault. Recovery and entry use the new timer.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_coolant_adc_low_E75F() {
LE75F: if ((read8(0x003B) & 0x04) == 0x04) goto LE792;
LE763: X=nzv16(0x5B00);
LE766: if ((read8(X) & 0x40) == 0) goto LE78E;
LE76A: A=nzv8(read8(0x0160));
LE76D: B=nzv8(read8(0x082D));
LE770: sub8(B,read8(u16(X+0x13)));
LE772: if (C) goto LE782;
LE774: if ((read8(0x0016) & 0x40) == 0) goto LE78E;
LE778: A=inc8(A);
LE779: sub8(A,read8(u16(X+0x14)));
LE77B: if (C) goto LE78F;
LE77D: write8(0x0016,nzv8(read8(0x0016) & 0xBF));
LE780: goto LE78E;
LE782: if ((read8(0x0016) & 0x40) == 0x40) goto LE78E;
LE786: A=inc8(A);
LE787: sub8(A,read8(u16(X+0x14)));
LE789: if (C) goto LE78F;
LE78B: write8(0x0016,nzv8(read8(0x0016) | 0x40));
LE78E: A=clear8();
LE78F: write8(0x0160,nzv8(A));
LE792: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E75F  12 3B 04 2F  BRSET
 * E763  CE 5B 00  LDX
 * E766  1F 00 40 24  BRCLR
 * E76A  B6 01 60  LDAA
 * E76D  F6 08 2D  LDAB
 * E770  E1 13  CMPB
 * E772  25 0E  BCS
 * E774  13 16 40 16  BRCLR
 * E778  4C  INCA
 * E779  A1 14  CMPA
 * E77B  25 12  BCS
 * E77D  15 16 40  BCLR
 * E780  20 0C  BRA
 * E782  12 16 40 08  BRSET
 * E786  4C  INCA
 * E787  A1 14  CMPA
 * E789  25 04  BCS
 * E78B  14 16 40  BSET
 * E78E  4F  CLRA
 * E78F  B7 01 60  STAA
 * E792  39  RTS
 */
