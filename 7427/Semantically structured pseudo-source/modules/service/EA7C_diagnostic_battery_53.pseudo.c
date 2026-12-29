/* BMHM $31 — $EA7C–$EAB0.
 * Preserve the literal battery-high comparison, byte timer and recovery latch.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_battery_53_EA7C() {
LEA7C: if ((read8(0x003B) & 0x04) == 0x04) goto LEAB0;
LEA80: X=nzv16(0x5B00);
LEA83: if ((read8(u16(X+0x04)) & 0x08) == 0) goto LEAAC;
LEA87: A=nzv8(read8(0x016B));
LEA8A: B=nzv8(read8(0x00A7));
LEA8C: sub8(B,read8(u16(X+0x66)));
LEA8E: if (!C && !Z) goto LEAA0;
LEA90: if ((read8(0x0095) & 0x02) == 0x02) goto LEAAC;
LEA94: write8(0x0095,nzv8(read8(0x0095) | 0x02));
LEA97: if ((read8(0x001A) & 0x08) == 0) goto LEAAC;
LEA9B: write8(0x001A,nzv8(read8(0x001A) & 0xF7));
LEA9E: goto LEAAC;
LEAA0: if ((read8(0x001A) & 0x08) == 0x08) goto LEAAC;
LEAA4: A=inc8(A);
LEAA5: sub8(A,read8(u16(X+0x67)));
LEAA7: if (C) goto LEAAD;
LEAA9: write8(0x001A,nzv8(read8(0x001A) | 0x08));
LEAAC: A=clear8();
LEAAD: write8(0x016B,nzv8(A));
LEAB0: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EA7C  12 3B 04 30  BRSET
 * EA80  CE 5B 00  LDX
 * EA83  1F 04 08 25  BRCLR
 * EA87  B6 01 6B  LDAA
 * EA8A  D6 A7  LDAB
 * EA8C  E1 66  CMPB
 * EA8E  22 10  BHI
 * EA90  12 95 02 18  BRSET
 * EA94  14 95 02  BSET
 * EA97  13 1A 08 11  BRCLR
 * EA9B  15 1A 08  BCLR
 * EA9E  20 0C  BRA
 * EAA0  12 1A 08 08  BRSET
 * EAA4  4C  INCA
 * EAA5  A1 67  CMPA
 * EAA7  25 04  BCS
 * EAA9  14 1A 08  BSET
 * EAAC  4F  CLRA
 * EAAD  B7 01 6B  STAA
 * EAB0  39  RTS
 */
