/* BMHM $31 — $EB4D–$EB80.
 * Compare the raw barometric sample against the lower threshold using timed entry and recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_baro_adc_low_EB4D() {
LEB4D: if ((read8(0x003B) & 0x04) == 0x04) goto LEB80;
LEB51: X=nzv16(0x5B00);
LEB54: if ((read8(u16(X+0x05)) & 0x02) == 0) goto LEB7C;
LEB58: A=nzv8(read8(0x016F));
LEB5B: B=nzv8(read8(0x02F3));
LEB5E: sub8(B,read8(u16(X+0x71)));
LEB60: if (C) goto LEB70;
LEB62: if ((read8(0x001B) & 0x02) == 0) goto LEB7C;
LEB66: A=inc8(A);
LEB67: sub8(A,read8(u16(X+0x72)));
LEB69: if (C) goto LEB7D;
LEB6B: write8(0x001B,nzv8(read8(0x001B) & 0xFD));
LEB6E: goto LEB7C;
LEB70: if ((read8(0x001B) & 0x02) == 0x02) goto LEB7C;
LEB74: A=inc8(A);
LEB75: sub8(A,read8(u16(X+0x72)));
LEB77: if (C) goto LEB7D;
LEB79: write8(0x001B,nzv8(read8(0x001B) | 0x02));
LEB7C: A=clear8();
LEB7D: write8(0x016F,nzv8(A));
LEB80: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EB4D  12 3B 04 2F  BRSET
 * EB51  CE 5B 00  LDX
 * EB54  1F 05 02 24  BRCLR
 * EB58  B6 01 6F  LDAA
 * EB5B  F6 02 F3  LDAB
 * EB5E  E1 71  CMPB
 * EB60  25 0E  BCS
 * EB62  13 1B 02 16  BRCLR
 * EB66  4C  INCA
 * EB67  A1 72  CMPA
 * EB69  25 12  BCS
 * EB6B  15 1B 02  BCLR
 * EB6E  20 0C  BRA
 * EB70  12 1B 02 08  BRSET
 * EB74  4C  INCA
 * EB75  A1 72  CMPA
 * EB77  25 04  BCS
 * EB79  14 1B 02  BSET
 * EB7C  4F  CLRA
 * EB7D  B7 01 6F  STAA
 * EB80  39  RTS
 */
