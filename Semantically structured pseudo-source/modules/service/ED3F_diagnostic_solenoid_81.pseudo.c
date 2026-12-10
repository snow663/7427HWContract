/* BMHM $31 — $ED3F–$ED7F.
 * Test the individual solenoid pattern and preserve the recovery budget.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_solenoid_81_ED3F() {
LED3F: if ((read8(0x003B) & 0x04) == 0x04) goto LED7F;
LED43: X=nzv16(0x5B00);
LED46: if ((read8(u16(X+0x07)) & 0x04) == 0) goto LED7B;
LED4A: A=nzv8(read8(0x017C));
LED4D: if ((read8(0x009E) & 0x01) == 0) goto LED55;
LED51: if ((read8(0x009E) & 0x20) == 0) goto LED6F;
LED55: if ((read8(0x0096) & 0x01) == 0x01) goto LED7B;
LED59: write8(0x0096,nzv8(read8(0x0096) | 0x01));
LED5C: if ((read8(0x001D) & 0x04) == 0) goto LED7B;
LED60: B=nzv8(read8(0x002B));
LED62: sub8(B,read8(u16(X+0xA3)));
LED64: if (!C) goto LED7B;
LED66: B=inc8(B);
LED67: B=inc8(B);
LED68: write8(0x002B,nzv8(B));
LED6A: write8(0x001D,nzv8(read8(0x001D) & 0xFB));
LED6D: goto LED7B;
LED6F: if ((read8(0x001D) & 0x04) == 0x04) goto LED7B;
LED73: A=inc8(A);
LED74: sub8(A,read8(u16(X+0xA2)));
LED76: if (C) goto LED7C;
LED78: write8(0x001D,nzv8(read8(0x001D) | 0x04));
LED7B: A=clear8();
LED7C: write8(0x017C,nzv8(A));
LED7F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ED3F  12 3B 04 3C  BRSET
 * ED43  CE 5B 00  LDX
 * ED46  1F 07 04 31  BRCLR
 * ED4A  B6 01 7C  LDAA
 * ED4D  13 9E 01 04  BRCLR
 * ED51  13 9E 20 1A  BRCLR
 * ED55  12 96 01 22  BRSET
 * ED59  14 96 01  BSET
 * ED5C  13 1D 04 1B  BRCLR
 * ED60  D6 2B  LDAB
 * ED62  E1 A3  CMPB
 * ED64  24 15  BCC
 * ED66  5C  INCB
 * ED67  5C  INCB
 * ED68  D7 2B  STAB
 * ED6A  15 1D 04  BCLR
 * ED6D  20 0C  BRA
 * ED6F  12 1D 04 08  BRSET
 * ED73  4C  INCA
 * ED74  A1 A2  CMPA
 * ED76  25 04  BCS
 * ED78  14 1D 04  BSET
 * ED7B  4F  CLRA
 * ED7C  B7 01 7C  STAA
 * ED7F  39  RTS
 */
