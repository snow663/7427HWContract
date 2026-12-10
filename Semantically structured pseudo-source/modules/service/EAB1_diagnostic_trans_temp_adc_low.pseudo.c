/* BMHM $31 — $EAB1–$EAE3.
 * Use the raw transmission sample and its strictly low threshold.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_trans_temp_adc_low_EAB1() {
LEAB1: if ((read8(0x003B) & 0x04) == 0x04) goto LEAE3;
LEAB5: X=nzv16(0x5B00);
LEAB8: if ((read8(u16(X+0x05)) & 0x40) == 0) goto LEADF;
LEABC: A=nzv8(read8(0x016C));
LEABF: B=nzv8(read8(0x00A5));
LEAC1: sub8(B,read8(u16(X+0x68)));
LEAC3: if (C) goto LEAD3;
LEAC5: if ((read8(0x001B) & 0x40) == 0) goto LEADF;
LEAC9: A=inc8(A);
LEACA: sub8(A,read8(u16(X+0x69)));
LEACC: if (C) goto LEAE0;
LEACE: write8(0x001B,nzv8(read8(0x001B) & 0xBF));
LEAD1: goto LEADF;
LEAD3: if ((read8(0x001B) & 0x40) == 0x40) goto LEADF;
LEAD7: A=inc8(A);
LEAD8: sub8(A,read8(u16(X+0x69)));
LEADA: if (C) goto LEAE0;
LEADC: write8(0x001B,nzv8(read8(0x001B) | 0x40));
LEADF: A=clear8();
LEAE0: write8(0x016C,nzv8(A));
LEAE3: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EAB1  12 3B 04 2E  BRSET
 * EAB5  CE 5B 00  LDX
 * EAB8  1F 05 40 23  BRCLR
 * EABC  B6 01 6C  LDAA
 * EABF  D6 A5  LDAB
 * EAC1  E1 68  CMPB
 * EAC3  25 0E  BCS
 * EAC5  13 1B 40 16  BRCLR
 * EAC9  4C  INCA
 * EACA  A1 69  CMPA
 * EACC  25 12  BCS
 * EACE  15 1B 40  BCLR
 * EAD1  20 0C  BRA
 * EAD3  12 1B 40 08  BRSET
 * EAD7  4C  INCA
 * EAD8  A1 69  CMPA
 * EADA  25 04  BCS
 * EADC  14 1B 40  BSET
 * EADF  4F  CLRA
 * EAE0  B7 01 6C  STAA
 * EAE3  39  RTS
 */
