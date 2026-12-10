/* BMHM $31 — $EB81–$EBBF.
 * Use the word speed threshold, conditional range admission and timed recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_engine_speed_EB81() {
LEB81: if ((read8(0x003B) & 0x04) == 0x04) goto LEBBF;
LEB85: X=nzv16(0x5B00);
LEB88: if ((read8(u16(X+0x06)) & 0x08) == 0) goto LEBBB;
LEB8C: A=nzv8(read8(0x0174));
LEB8F: Y=nzv16(read16(0x00B7));
LEB92: sub16(Y,read16(u16(X+0x81)));
LEB95: if (C) goto LEBA5;
LEB97: if ((read8(0x001C) & 0x08) == 0) goto LEBBB;
LEB9B: A=inc8(A);
LEB9C: sub8(A,read8(u16(X+0x83)));
LEB9E: if (C) goto LEBBC;
LEBA0: write8(0x001C,nzv8(read8(0x001C) & 0xF7));
LEBA3: goto LEBBB;
LEBA5: if ((read8(0x001C) & 0x08) == 0x08) goto LEBBB;
LEBA9: if ((read8(0x0017) & 0x02) == 0x02) goto LEBBB;
LEBAD: B=nzv8(read8(0x00A2));
LEBAF: B=nzv8(B & 0x52);
LEBB1: if (!Z) goto LEBBB;
LEBB3: A=inc8(A);
LEBB4: sub8(A,read8(u16(X+0x83)));
LEBB6: if (C) goto LEBBC;
LEBB8: write8(0x001C,nzv8(read8(0x001C) | 0x08));
LEBBB: A=clear8();
LEBBC: write8(0x0174,nzv8(A));
LEBBF: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EB81  12 3B 04 3A  BRSET
 * EB85  CE 5B 00  LDX
 * EB88  1F 06 08 2F  BRCLR
 * EB8C  B6 01 74  LDAA
 * EB8F  18 DE B7  LDY
 * EB92  1A AC 81  CPY
 * EB95  25 0E  BCS
 * EB97  13 1C 08 20  BRCLR
 * EB9B  4C  INCA
 * EB9C  A1 83  CMPA
 * EB9E  25 1C  BCS
 * EBA0  15 1C 08  BCLR
 * EBA3  20 16  BRA
 * EBA5  12 1C 08 12  BRSET
 * EBA9  12 17 02 0E  BRSET
 * EBAD  D6 A2  LDAB
 * EBAF  C4 52  ANDB
 * EBB1  26 08  BNE
 * EBB3  4C  INCA
 * EBB4  A1 83  CMPA
 * EBB6  25 04  BCS
 * EBB8  14 1C 08  BSET
 * EBBB  4F  CLRA
 * EBBC  B7 01 74  STAA
 * EBBF  39  RTS
 */
