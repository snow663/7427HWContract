/* BMHM $31 — $EE02–$EE5E.
 * Keep signed slip comparison, first observation and retained recovery budget separate from the qualified timer.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_tcc_slip_EE02() {
LEE02: if ((read8(0x003B) & 0x04) == 0x04) goto LEE5E;
LEE06: X=nzv16(0x5B00);
LEE09: if ((read8(u16(X+0x03)) & 0x80) == 0) goto LEE5A;
LEE0D: A=nzv8(read8(0x0168));
LEE10: if ((read8(0x0095) & 0x01) == 0x01) goto LEE2A;
LEE14: write8(0x0095,nzv8(read8(0x0095) | 0x01));
LEE17: if ((read8(0x0019) & 0x80) == 0) goto LEE5A;
LEE1B: B=nzv8(read8(0x0025));
LEE1D: sub8(B,read8(u16(X+0x62)));
LEE1F: if (!C) goto LEE5A;
LEE21: B=inc8(B);
LEE22: B=inc8(B);
LEE23: write8(0x0025,nzv8(B));
LEE25: write8(0x0019,nzv8(read8(0x0019) & 0x7F));
LEE28: goto LEE5A;
LEE2A: if ((read8(0x0019) & 0x80) == 0x80) goto LEE5A;
LEE2E: Y=nzv16(read16(0x00EB));
LEE31: sub16(Y,read16(u16(X+0x5F)));
LEE34: if (N != V) goto LEE5A;
LEE36: if ((read8(0x0089) & 0x20) == 0) goto LEE5A;
LEE3A: B=nzv8(read8(0x00D9));
LEE3C: if (Z) goto LEE5A;
LEE3E: sub8(B,0x03);
LEE40: if (Z) goto LEE5A;
LEE42: if ((read8(0x001C) & 0x08) == 0x08) goto LEE5A;
LEE46: if ((read8(0x001C) & 0x01) == 0x01) goto LEE5A;
LEE4A: if ((read8(0x0017) & 0x02) == 0x02) goto LEE5A;
LEE4E: if ((read8(0x00A2) & 0x0C) == 0) goto LEE5A;
LEE52: A=inc8(A);
LEE53: sub8(A,read8(u16(X+0x61)));
LEE55: if (C) goto LEE5B;
LEE57: write8(0x0019,nzv8(read8(0x0019) | 0x80));
LEE5A: A=clear8();
LEE5B: write8(0x0168,nzv8(A));
LEE5E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EE02  12 3B 04 58  BRSET
 * EE06  CE 5B 00  LDX
 * EE09  1F 03 80 4D  BRCLR
 * EE0D  B6 01 68  LDAA
 * EE10  12 95 01 16  BRSET
 * EE14  14 95 01  BSET
 * EE17  13 19 80 3F  BRCLR
 * EE1B  D6 25  LDAB
 * EE1D  E1 62  CMPB
 * EE1F  24 39  BCC
 * EE21  5C  INCB
 * EE22  5C  INCB
 * EE23  D7 25  STAB
 * EE25  15 19 80  BCLR
 * EE28  20 30  BRA
 * EE2A  12 19 80 2C  BRSET
 * EE2E  18 DE EB  LDY
 * EE31  1A AC 5F  CPY
 * EE34  2D 24  BLT
 * EE36  13 89 20 20  BRCLR
 * EE3A  D6 D9  LDAB
 * EE3C  27 1C  BEQ
 * EE3E  C1 03  CMPB
 * EE40  27 18  BEQ
 * EE42  12 1C 08 14  BRSET
 * EE46  12 1C 01 10  BRSET
 * EE4A  12 17 02 0C  BRSET
 * EE4E  13 A2 0C 08  BRCLR
 * EE52  4C  INCA
 * EE53  A1 61  CMPA
 * EE55  25 04  BCS
 * EE57  14 19 80  BSET
 * EE5A  4F  CLRA
 * EE5B  B7 01 68  STAA
 * EE5E  39  RTS
 */
