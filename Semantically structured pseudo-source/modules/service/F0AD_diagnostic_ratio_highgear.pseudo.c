/* BMHM $31 — $F0AD–$F130.
 * Qualify the high-gear ratio floor and temperature before charging the retained timer.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_ratio_highgear_F0AD() {
LF0AD: if ((read8(0x003B) & 0x04) == 0x04) goto LF0D5;
LF0B1: X=nzv16(0x5B00);
LF0B4: if ((read8(u16(X+0x08)) & 0x10) == 0) goto LF0D3;
LF0B8: A=nzv8(read8(0x0181));
LF0BB: if ((read8(0x0096) & 0x20) == 0x20) goto LF0D7;
LF0BF: write8(0x0096,nzv8(read8(0x0096) | 0x20));
LF0C2: if ((read8(0x001E) & 0x10) == 0) goto LF0D3;
LF0C6: B=nzv8(read8(0x0030));
LF0C8: sub8(B,read8(u16(X+0xC0)));
LF0CA: if (!C) goto LF12C;
LF0CC: B=inc8(B);
LF0CD: B=inc8(B);
LF0CE: write8(0x0030,nzv8(B));
LF0D0: write8(0x001E,nzv8(read8(0x001E) & 0xEF));
LF0D3: goto LF12C;
LF0D5: goto LF130;
LF0D7: if ((read8(0x001E) & 0x10) == 0x10) goto LF12C;
LF0DB: B=nzv8(read8(0x00D9));
LF0DD: sub8(B,0x02);
LF0DF: if (C) goto LF12C;
LF0E1: Y=nzv16(read16(0x00F9));
LF0E4: sub16(Y,read16(u16(X+0xB3)));
LF0E7: if (C) goto LF12C;
LF0E9: if ((read8(0x0016) & 0x01) == 0x01) goto LF12C;
LF0ED: if ((read8(0x0017) & 0x80) == 0x80) goto LF12C;
LF0F1: B=nzv8(read8(0x00B2));
LF0F3: sub8(B,read8(u16(X+0xAC)));
LF0F5: if (C || Z) goto LF12C;
LF0F7: B=nzv8(read8(0x00B5));
LF0F9: sub8(B,read8(u16(X+0xAE)));
LF0FB: if (C || Z) goto LF12C;
LF0FD: if ((read8(0x001C) & 0x08) == 0x08) goto LF12C;
LF101: Y=nzv16(read16(0x01AC));
LF105: sub16(Y,read16(u16(X+0x84)));
LF108: if (C || Z) goto LF12C;
LF10A: if ((read8(0x0017) & 0x20) == 0x20) goto LF12C;
LF10E: if ((read8(0x001C) & 0x04) == 0x04) goto LF12C;
LF112: if ((read8(0x001C) & 0x01) == 0x01) goto LF12C;
LF116: B=nzv8(read8(0x00D7));
LF118: sub8(B,read8(u16(X+0xAD)));
LF11A: if (C || Z) goto LF12C;
LF11C: if ((read8(0x0017) & 0x02) == 0x02) goto LF12C;
LF120: if ((read8(0x00A2) & 0x0F) == 0) goto LF12C;
LF124: A=inc8(A);
LF125: sub8(A,read8(u16(X+0xBF)));
LF127: if (C) goto LF12D;
LF129: write8(0x001E,nzv8(read8(0x001E) | 0x10));
LF12C: A=clear8();
LF12D: write8(0x0181,nzv8(A));
LF130: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F0AD  12 3B 04 24  BRSET
 * F0B1  CE 5B 00  LDX
 * F0B4  1F 08 10 1B  BRCLR
 * F0B8  B6 01 81  LDAA
 * F0BB  12 96 20 18  BRSET
 * F0BF  14 96 20  BSET
 * F0C2  13 1E 10 0D  BRCLR
 * F0C6  D6 30  LDAB
 * F0C8  E1 C0  CMPB
 * F0CA  24 60  BCC
 * F0CC  5C  INCB
 * F0CD  5C  INCB
 * F0CE  D7 30  STAB
 * F0D0  15 1E 10  BCLR
 * F0D3  20 57  BRA
 * F0D5  20 59  BRA
 * F0D7  12 1E 10 51  BRSET
 * F0DB  D6 D9  LDAB
 * F0DD  C1 02  CMPB
 * F0DF  25 4B  BCS
 * F0E1  18 DE F9  LDY
 * F0E4  1A AC B3  CPY
 * F0E7  25 43  BCS
 * F0E9  12 16 01 3F  BRSET
 * F0ED  12 17 80 3B  BRSET
 * F0F1  D6 B2  LDAB
 * F0F3  E1 AC  CMPB
 * F0F5  23 35  BLS
 * F0F7  D6 B5  LDAB
 * F0F9  E1 AE  CMPB
 * F0FB  23 2F  BLS
 * F0FD  12 1C 08 2B  BRSET
 * F101  18 FE 01 AC  LDY
 * F105  1A AC 84  CPY
 * F108  23 22  BLS
 * F10A  12 17 20 1E  BRSET
 * F10E  12 1C 04 1A  BRSET
 * F112  12 1C 01 16  BRSET
 * F116  D6 D7  LDAB
 * F118  E1 AD  CMPB
 * F11A  23 10  BLS
 * F11C  12 17 02 0C  BRSET
 * F120  13 A2 0F 08  BRCLR
 * F124  4C  INCA
 * F125  A1 BF  CMPA
 * F127  25 04  BCS
 * F129  14 1E 10  BSET
 * F12C  4F  CLRA
 * F12D  B7 01 81  STAA
 * F130  39  RTS
 */
