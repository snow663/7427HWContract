/* BMHM $31 — $EF88–$F02E.
 * Preserve four open ratio windows, the gear exception and the ordered input gates.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_ratio_invalid_EF88() {
LEF88: if ((read8(0x003B) & 0x04) == 0x04) goto LEFB1;
LEF8C: X=nzv16(0x5B00);
LEF8F: if ((read8(u16(X+0x08)) & 0x40) == 0) goto LEFAE;
LEF93: A=nzv8(read8(0x017F));
LEF96: if ((read8(0x0096) & 0x08) == 0x08) goto LEFB4;
LEF9A: write8(0x0096,nzv8(read8(0x0096) | 0x08));
LEF9D: if ((read8(0x001E) & 0x40) == 0) goto LEFAE;
LEFA1: B=nzv8(read8(0x002E));
LEFA3: sub8(B,read8(u16(X+0xA9)));
LEFA5: if (!C) goto LEFAE;
LEFA7: B=inc8(B);
LEFA8: B=inc8(B);
LEFA9: write8(0x002E,nzv8(B));
LEFAB: write8(0x001E,nzv8(read8(0x001E) & 0xBF));
LEFAE: goto LF02A;
LEFB1: goto LF02E;
LEFB4: Y=nzv16(read16(0x00F9));
LEFB7: sub16(Y,read16(u16(X+0xAF)));
LEFBA: if (C || Z) goto LEFC1;
LEFBC: sub16(Y,read16(u16(X+0xB1)));
LEFBF: if (C) goto LF02A;
LEFC1: sub16(Y,read16(u16(X+0xB3)));
LEFC4: if (C || Z) goto LEFCB;
LEFC6: sub16(Y,read16(u16(X+0xB5)));
LEFC9: if (C) goto LF02A;
LEFCB: sub16(Y,read16(u16(X+0xB7)));
LEFCE: if (C || Z) goto LEFD5;
LEFD0: sub16(Y,read16(u16(X+0xB9)));
LEFD3: if (C) goto LF02A;
LEFD5: B=nzv8(read8(0x00D9));
LEFD7: sub8(B,0x03);
LEFD9: if (Z) goto LF02A;
LEFDB: sub16(Y,read16(u16(X+0xBB)));
LEFDE: if (C || Z) goto LEFE5;
LEFE0: sub16(Y,read16(u16(X+0xBD)));
LEFE3: if (C) goto LF02A;
LEFE5: if ((read8(0x001E) & 0x40) == 0x40) goto LF02A;
LEFE9: if ((read8(0x0016) & 0x01) == 0x01) goto LF02A;
LEFED: if ((read8(0x0017) & 0x80) == 0x80) goto LF02A;
LEFF1: if ((read8(0x001E) & 0x10) == 0x10) goto LF02A;
LEFF5: if ((read8(0x0017) & 0x02) == 0x02) goto LF02A;
LEFF9: B=nzv8(read8(0x00B2));
LEFFB: sub8(B,read8(u16(X+0xAC)));
LEFFD: if (C || Z) goto LF02A;
LEFFF: if ((read8(0x001C) & 0x08) == 0x08) goto LF02A;
LF003: Y=nzv16(read16(0x01AC));
LF007: sub16(Y,read16(u16(X+0x84)));
LF00A: if (C || Z) goto LF02A;
LF00C: if ((read8(0x0017) & 0x20) == 0x20) goto LF02A;
LF010: if ((read8(0x001C) & 0x04) == 0x04) goto LF02A;
LF014: if ((read8(0x001C) & 0x01) == 0x01) goto LF02A;
LF018: B=nzv8(read8(0x00D7));
LF01A: sub8(B,read8(u16(X+0xAD)));
LF01C: if (C || Z) goto LF02A;
LF01E: if ((read8(0x00A2) & 0x2F) == 0) goto LF02A;
LF022: A=inc8(A);
LF023: sub8(A,read8(u16(X+0xA8)));
LF025: if (C) goto LF02B;
LF027: write8(0x001E,nzv8(read8(0x001E) | 0x40));
LF02A: A=clear8();
LF02B: write8(0x017F,nzv8(A));
LF02E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EF88  12 3B 04 25  BRSET
 * EF8C  CE 5B 00  LDX
 * EF8F  1F 08 40 1B  BRCLR
 * EF93  B6 01 7F  LDAA
 * EF96  12 96 08 1A  BRSET
 * EF9A  14 96 08  BSET
 * EF9D  13 1E 40 0D  BRCLR
 * EFA1  D6 2E  LDAB
 * EFA3  E1 A9  CMPB
 * EFA5  24 07  BCC
 * EFA7  5C  INCB
 * EFA8  5C  INCB
 * EFA9  D7 2E  STAB
 * EFAB  15 1E 40  BCLR
 * EFAE  7E F0 2A  JMP
 * EFB1  7E F0 2E  JMP
 * EFB4  18 DE F9  LDY
 * EFB7  1A AC AF  CPY
 * EFBA  23 05  BLS
 * EFBC  1A AC B1  CPY
 * EFBF  25 69  BCS
 * EFC1  1A AC B3  CPY
 * EFC4  23 05  BLS
 * EFC6  1A AC B5  CPY
 * EFC9  25 5F  BCS
 * EFCB  1A AC B7  CPY
 * EFCE  23 05  BLS
 * EFD0  1A AC B9  CPY
 * EFD3  25 55  BCS
 * EFD5  D6 D9  LDAB
 * EFD7  C1 03  CMPB
 * EFD9  27 4F  BEQ
 * EFDB  1A AC BB  CPY
 * EFDE  23 05  BLS
 * EFE0  1A AC BD  CPY
 * EFE3  25 45  BCS
 * EFE5  12 1E 40 41  BRSET
 * EFE9  12 16 01 3D  BRSET
 * EFED  12 17 80 39  BRSET
 * EFF1  12 1E 10 35  BRSET
 * EFF5  12 17 02 31  BRSET
 * EFF9  D6 B2  LDAB
 * EFFB  E1 AC  CMPB
 * EFFD  23 2B  BLS
 * EFFF  12 1C 08 27  BRSET
 * F003  18 FE 01 AC  LDY
 * F007  1A AC 84  CPY
 * F00A  23 1E  BLS
 * F00C  12 17 20 1A  BRSET
 * F010  12 1C 04 16  BRSET
 * F014  12 1C 01 12  BRSET
 * F018  D6 D7  LDAB
 * F01A  E1 AD  CMPB
 * F01C  23 0C  BLS
 * F01E  13 A2 2F 08  BRCLR
 * F022  4C  INCA
 * F023  A1 A8  CMPA
 * F025  25 04  BCS
 * F027  14 1E 40  BSET
 * F02A  4F  CLRA
 * F02B  B7 01 7F  STAA
 * F02E  39  RTS
 */
