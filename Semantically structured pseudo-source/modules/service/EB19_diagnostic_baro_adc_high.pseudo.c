/* BMHM $31 — $EB19–$EB4C.
 * Compare the raw barometric sample against the upper threshold using timed entry and recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_baro_adc_high_EB19() {
LEB19: if ((read8(0x003B) & 0x04) == 0x04) goto LEB4C;
LEB1D: X=nzv16(0x5B00);
LEB20: if ((read8(u16(X+0x05)) & 0x04) == 0) goto LEB48;
LEB24: A=nzv8(read8(0x016E));
LEB27: B=nzv8(read8(0x02F3));
LEB2A: sub8(B,read8(u16(X+0x6D)));
LEB2C: if (!C && !Z) goto LEB3C;
LEB2E: if ((read8(0x001B) & 0x04) == 0) goto LEB48;
LEB32: A=inc8(A);
LEB33: sub8(A,read8(u16(X+0x6E)));
LEB35: if (C) goto LEB49;
LEB37: write8(0x001B,nzv8(read8(0x001B) & 0xFB));
LEB3A: goto LEB48;
LEB3C: if ((read8(0x001B) & 0x04) == 0x04) goto LEB48;
LEB40: A=inc8(A);
LEB41: sub8(A,read8(u16(X+0x6E)));
LEB43: if (C) goto LEB49;
LEB45: write8(0x001B,nzv8(read8(0x001B) | 0x04));
LEB48: A=clear8();
LEB49: write8(0x016E,nzv8(A));
LEB4C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EB19  12 3B 04 2F  BRSET
 * EB1D  CE 5B 00  LDX
 * EB20  1F 05 04 24  BRCLR
 * EB24  B6 01 6E  LDAA
 * EB27  F6 02 F3  LDAB
 * EB2A  E1 6D  CMPB
 * EB2C  22 0E  BHI
 * EB2E  13 1B 04 16  BRCLR
 * EB32  4C  INCA
 * EB33  A1 6E  CMPA
 * EB35  25 12  BCS
 * EB37  15 1B 04  BCLR
 * EB3A  20 0C  BRA
 * EB3C  12 1B 04 08  BRSET
 * EB40  4C  INCA
 * EB41  A1 6E  CMPA
 * EB43  25 04  BCS
 * EB45  14 1B 04  BSET
 * EB48  4F  CLRA
 * EB49  B7 01 6E  STAA
 * EB4C  39  RTS
 */
