/* BMHM $31 — $EEBC–$EF2A.
 * Use a signed slip window and strict endpoints. Preserve the first observation and inhibit paths.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_tcc_released_slip_EEBC() {
LEEBC: if ((read8(0x003B) & 0x04) == 0x04) goto LEF2A;
LEEC0: X=nzv16(0x5B00);
LEEC3: if ((read8(u16(X+0x06)) & 0x10) == 0) goto LEF26;
LEEC7: A=nzv8(read8(0x0173));
LEECA: if ((read8(0x0095) & 0x08) == 0x08) goto LEEDA;
LEECE: write8(0x0095,nzv8(read8(0x0095) | 0x08));
LEED1: if ((read8(0x001C) & 0x10) == 0) goto LEF26;
LEED5: write8(0x001C,nzv8(read8(0x001C) & 0xEF));
LEED8: goto LEF26;
LEEDA: if ((read8(0x001C) & 0x10) == 0x10) goto LEF26;
LEEDE: Y=nzv16(read16(0x00EB));
LEEE1: sub16(Y,read16(u16(X+0x7D)));
LEEE4: if (Z || N != V) goto LEF26;
LEEE6: sub16(Y,read16(u16(X+0x7B)));
LEEE9: if (N == V) goto LEF26;
LEEEB: B=nzv8(read8(0x00B2));
LEEED: sub8(B,read8(u16(X+0x80)));
LEEEF: if (C || Z) goto LEF26;
LEEF1: if ((read8(0x0016) & 0x01) == 0x01) goto LEF26;
LEEF5: if ((read8(0x0017) & 0x80) == 0x80) goto LEF26;
LEEF9: if ((read8(0x0089) & 0x20) == 0x20) goto LEF26;
LEEFD: B=nzv8(read8(0x00D9));
LEEFF: if (Z) goto LEF26;
LEF01: sub8(B,0x03);
LEF03: if (Z) goto LEF26;
LEF05: if ((read8(0x001C) & 0x08) == 0x08) goto LEF26;
LEF09: Y=nzv16(read16(0x01AC));
LEF0D: sub16(Y,read16(u16(X+0x84)));
LEF10: if (C || Z) goto LEF26;
LEF12: if ((read8(0x001C) & 0x01) == 0x01) goto LEF26;
LEF16: if ((read8(0x0017) & 0x02) == 0x02) goto LEF26;
LEF1A: if ((read8(0x00A2) & 0x0C) == 0) goto LEF26;
LEF1E: A=inc8(A);
LEF1F: sub8(A,read8(u16(X+0x7F)));
LEF21: if (C) goto LEF27;
LEF23: write8(0x001C,nzv8(read8(0x001C) | 0x10));
LEF26: A=clear8();
LEF27: write8(0x0173,nzv8(A));
LEF2A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EEBC  12 3B 04 6A  BRSET
 * EEC0  CE 5B 00  LDX
 * EEC3  1F 06 10 5F  BRCLR
 * EEC7  B6 01 73  LDAA
 * EECA  12 95 08 0C  BRSET
 * EECE  14 95 08  BSET
 * EED1  13 1C 10 51  BRCLR
 * EED5  15 1C 10  BCLR
 * EED8  20 4C  BRA
 * EEDA  12 1C 10 48  BRSET
 * EEDE  18 DE EB  LDY
 * EEE1  1A AC 7D  CPY
 * EEE4  2F 40  BLE
 * EEE6  1A AC 7B  CPY
 * EEE9  2C 3B  BGE
 * EEEB  D6 B2  LDAB
 * EEED  E1 80  CMPB
 * EEEF  23 35  BLS
 * EEF1  12 16 01 31  BRSET
 * EEF5  12 17 80 2D  BRSET
 * EEF9  12 89 20 29  BRSET
 * EEFD  D6 D9  LDAB
 * EEFF  27 25  BEQ
 * EF01  C1 03  CMPB
 * EF03  27 21  BEQ
 * EF05  12 1C 08 1D  BRSET
 * EF09  18 FE 01 AC  LDY
 * EF0D  1A AC 84  CPY
 * EF10  23 14  BLS
 * EF12  12 1C 01 10  BRSET
 * EF16  12 17 02 0C  BRSET
 * EF1A  13 A2 0C 08  BRCLR
 * EF1E  4C  INCA
 * EF1F  A1 7F  CMPA
 * EF21  25 04  BCS
 * EF23  14 1C 10  BSET
 * EF26  4F  CLRA
 * EF27  B7 01 73  STAA
 * EF2A  39  RTS
 */
