/* BMHM $31 — $EA40–$EA7B.
 * Preserve the strict battery-high relation, word timer and first-good observation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_battery_52_EA40() {
LEA40: if ((read8(0x003B) & 0x04) == 0x04) goto LEA7B;
LEA44: X=nzv16(0x5B00);
LEA47: if ((read8(u16(X+0x04)) & 0x10) == 0) goto LEA73;
LEA4B: Y=nzv16(read16(0x0169));
LEA4F: B=nzv8(read8(0x00A7));
LEA51: sub8(B,read8(u16(X+0x63)));
LEA53: if (!C && !Z) goto LEA65;
LEA55: if ((read8(0x0097) & 0x01) == 0x01) goto LEA73;
LEA59: write8(0x0097,nzv8(read8(0x0097) | 0x01));
LEA5C: if ((read8(0x001A) & 0x10) == 0) goto LEA73;
LEA60: write8(0x001A,nzv8(read8(0x001A) & 0xEF));
LEA63: goto LEA73;
LEA65: if ((read8(0x001A) & 0x10) == 0x10) goto LEA73;
LEA69: Y=inc16_z(Y);
LEA6B: sub16(Y,read16(u16(X+0x64)));
LEA6E: if (C) goto LEA77;
LEA70: write8(0x001A,nzv8(read8(0x001A) | 0x10));
LEA73: Y=nzv16(0x0000);
LEA77: write16(0x0169,nzv16(Y));
LEA7B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EA40  12 3B 04 37  BRSET
 * EA44  CE 5B 00  LDX
 * EA47  1F 04 10 28  BRCLR
 * EA4B  18 FE 01 69  LDY
 * EA4F  D6 A7  LDAB
 * EA51  E1 63  CMPB
 * EA53  22 10  BHI
 * EA55  12 97 01 1A  BRSET
 * EA59  14 97 01  BSET
 * EA5C  13 1A 10 13  BRCLR
 * EA60  15 1A 10  BCLR
 * EA63  20 0E  BRA
 * EA65  12 1A 10 0A  BRSET
 * EA69  18 08  INY
 * EA6B  1A AC 64  CPY
 * EA6E  25 07  BCS
 * EA70  14 1A 10  BSET
 * EA73  18 CE 00 00  LDY
 * EA77  18 FF 01 69  STY
 * EA7B  39  RTS
 */
