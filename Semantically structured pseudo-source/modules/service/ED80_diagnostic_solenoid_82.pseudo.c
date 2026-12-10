/* BMHM $31 — $ED80–$EDC0.
 * Test the individual solenoid pattern and preserve the recovery budget.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_solenoid_82_ED80() {
LED80: if ((read8(0x003B) & 0x04) == 0x04) goto LEDC0;
LED84: X=nzv16(0x5B00);
LED87: if ((read8(u16(X+0x07)) & 0x02) == 0) goto LEDBC;
LED8B: A=nzv8(read8(0x017D));
LED8E: if ((read8(0x009E) & 0x01) == 0) goto LED96;
LED92: if ((read8(0x009E) & 0x10) == 0) goto LEDB0;
LED96: if ((read8(0x0096) & 0x02) == 0x02) goto LEDBC;
LED9A: write8(0x0096,nzv8(read8(0x0096) | 0x02));
LED9D: if ((read8(0x001D) & 0x02) == 0) goto LEDBC;
LEDA1: B=nzv8(read8(0x002C));
LEDA3: sub8(B,read8(u16(X+0xA5)));
LEDA5: if (!C) goto LEDBC;
LEDA7: B=inc8(B);
LEDA8: B=inc8(B);
LEDA9: write8(0x002C,nzv8(B));
LEDAB: write8(0x001D,nzv8(read8(0x001D) & 0xFD));
LEDAE: goto LEDBC;
LEDB0: if ((read8(0x001D) & 0x02) == 0x02) goto LEDBC;
LEDB4: A=inc8(A);
LEDB5: sub8(A,read8(u16(X+0xA4)));
LEDB7: if (C) goto LEDBD;
LEDB9: write8(0x001D,nzv8(read8(0x001D) | 0x02));
LEDBC: A=clear8();
LEDBD: write8(0x017D,nzv8(A));
LEDC0: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ED80  12 3B 04 3C  BRSET
 * ED84  CE 5B 00  LDX
 * ED87  1F 07 02 31  BRCLR
 * ED8B  B6 01 7D  LDAA
 * ED8E  13 9E 01 04  BRCLR
 * ED92  13 9E 10 1A  BRCLR
 * ED96  12 96 02 22  BRSET
 * ED9A  14 96 02  BSET
 * ED9D  13 1D 02 1B  BRCLR
 * EDA1  D6 2C  LDAB
 * EDA3  E1 A5  CMPB
 * EDA5  24 15  BCC
 * EDA7  5C  INCB
 * EDA8  5C  INCB
 * EDA9  D7 2C  STAB
 * EDAB  15 1D 02  BCLR
 * EDAE  20 0C  BRA
 * EDB0  12 1D 02 08  BRSET
 * EDB4  4C  INCA
 * EDB5  A1 A4  CMPA
 * EDB7  25 04  BCS
 * EDB9  14 1D 02  BSET
 * EDBC  4F  CLRA
 * EDBD  B7 01 7D  STAA
 * EDC0  39  RTS
 */
