/* BMHM $31 — $EAE4–$EB16.
 * Use the raw transmission sample and its strictly high threshold.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_trans_temp_adc_high_EAE4() {
LEAE4: if ((read8(0x003B) & 0x04) == 0x04) goto LEB16;
LEAE8: X=nzv16(0x5B00);
LEAEB: if ((read8(u16(X+0x05)) & 0x20) == 0) goto LEB12;
LEAEF: A=nzv8(read8(0x016D));
LEAF2: B=nzv8(read8(0x00A5));
LEAF4: sub8(B,read8(u16(X+0x6B)));
LEAF6: if (!C && !Z) goto LEB06;
LEAF8: if ((read8(0x001B) & 0x20) == 0) goto LEB12;
LEAFC: A=inc8(A);
LEAFD: sub8(A,read8(u16(X+0x6C)));
LEAFF: if (C) goto LEB13;
LEB01: write8(0x001B,nzv8(read8(0x001B) & 0xDF));
LEB04: goto LEB12;
LEB06: if ((read8(0x001B) & 0x20) == 0x20) goto LEB12;
LEB0A: A=inc8(A);
LEB0B: sub8(A,read8(u16(X+0x6C)));
LEB0D: if (C) goto LEB13;
LEB0F: write8(0x001B,nzv8(read8(0x001B) | 0x20));
LEB12: A=clear8();
LEB13: write8(0x016D,nzv8(A));
LEB16: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EAE4  12 3B 04 2E  BRSET
 * EAE8  CE 5B 00  LDX
 * EAEB  1F 05 20 23  BRCLR
 * EAEF  B6 01 6D  LDAA
 * EAF2  D6 A5  LDAB
 * EAF4  E1 6B  CMPB
 * EAF6  22 0E  BHI
 * EAF8  13 1B 20 16  BRCLR
 * EAFC  4C  INCA
 * EAFD  A1 6C  CMPA
 * EAFF  25 12  BCS
 * EB01  15 1B 20  BCLR
 * EB04  20 0C  BRA
 * EB06  12 1B 20 08  BRSET
 * EB0A  4C  INCA
 * EB0B  A1 6C  CMPA
 * EB0D  25 04  BCS
 * EB0F  14 1B 20  BSET
 * EB12  4F  CLRA
 * EB13  B7 01 6D  STAA
 * EB16  39  RTS
 */
