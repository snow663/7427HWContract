/* BMHM $31 — $EDC1–$EE01.
 * Require both pattern bits before the byte timer qualifies the fault.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_solenoid_83_EDC1() {
LEDC1: if ((read8(0x003B) & 0x04) == 0x04) goto LEE01;
LEDC5: X=nzv16(0x5B00);
LEDC8: if ((read8(u16(X+0x07)) & 0x01) == 0) goto LEDFD;
LEDCC: A=nzv8(read8(0x017E));
LEDCF: if ((read8(0x009E) & 0x01) == 0) goto LEDD7;
LEDD3: if ((read8(0x009E) & 0x30) == 0x30) goto LEDF1;
LEDD7: if ((read8(0x0096) & 0x04) == 0x04) goto LEDFD;
LEDDB: write8(0x0096,nzv8(read8(0x0096) | 0x04));
LEDDE: if ((read8(0x001D) & 0x01) == 0) goto LEDFD;
LEDE2: B=nzv8(read8(0x002D));
LEDE4: sub8(B,read8(u16(X+0xA7)));
LEDE6: if (!C) goto LEDFD;
LEDE8: B=inc8(B);
LEDE9: B=inc8(B);
LEDEA: write8(0x002D,nzv8(B));
LEDEC: write8(0x001D,nzv8(read8(0x001D) & 0xFE));
LEDEF: goto LEDFD;
LEDF1: if ((read8(0x001D) & 0x01) == 0x01) goto LEDFD;
LEDF5: A=inc8(A);
LEDF6: sub8(A,read8(u16(X+0xA6)));
LEDF8: if (C) goto LEDFE;
LEDFA: write8(0x001D,nzv8(read8(0x001D) | 0x01));
LEDFD: A=clear8();
LEDFE: write8(0x017E,nzv8(A));
LEE01: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EDC1  12 3B 04 3C  BRSET
 * EDC5  CE 5B 00  LDX
 * EDC8  1F 07 01 31  BRCLR
 * EDCC  B6 01 7E  LDAA
 * EDCF  13 9E 01 04  BRCLR
 * EDD3  12 9E 30 1A  BRSET
 * EDD7  12 96 04 22  BRSET
 * EDDB  14 96 04  BSET
 * EDDE  13 1D 01 1B  BRCLR
 * EDE2  D6 2D  LDAB
 * EDE4  E1 A7  CMPB
 * EDE6  24 15  BCC
 * EDE8  5C  INCB
 * EDE9  5C  INCB
 * EDEA  D7 2D  STAB
 * EDEC  15 1D 01  BCLR
 * EDEF  20 0C  BRA
 * EDF1  12 1D 01 08  BRSET
 * EDF5  4C  INCA
 * EDF6  A1 A6  CMPA
 * EDF8  25 04  BCS
 * EDFA  14 1D 01  BSET
 * EDFD  4F  CLRA
 * EDFE  B7 01 7E  STAA
 * EE01  39  RTS
 */
