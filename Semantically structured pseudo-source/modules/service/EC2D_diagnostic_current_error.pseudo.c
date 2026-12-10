/* BMHM $31 — $EC2D–$EC78.
 * Compare the byte magnitude to the current threshold. Time the admitted fault and apply the one-time good-observation recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_current_error_EC2D() {
LEC2D: if ((read8(0x003B) & 0x04) == 0x04) goto LEC78;
LEC31: X=nzv16(0x5B00);
LEC34: if ((read8(u16(X+0x06)) & 0x02) == 0) goto LEC74;
LEC38: A=nzv8(read8(0x0176));
LEC3B: if ((read8(0x008E) & 0x80) == 0x80) goto LEC63;
LEC3F: B=nzv8(read8(0x014F));
LEC42: if (!N) goto LEC45;
LEC44: B=neg8(B);
LEC45: sub8(B,read8(u16(X+0x8E)));
LEC47: if (!C && !Z) goto LEC63;
LEC49: if ((read8(0x0095) & 0x20) == 0x20) goto LEC74;
LEC4D: write8(0x0095,nzv8(read8(0x0095) | 0x20));
LEC50: if ((read8(0x001C) & 0x02) == 0) goto LEC74;
LEC54: B=nzv8(read8(0x002A));
LEC56: sub8(B,read8(u16(X+0x90)));
LEC58: if (!C) goto LEC74;
LEC5A: B=inc8(B);
LEC5B: B=inc8(B);
LEC5C: write8(0x002A,nzv8(B));
LEC5E: write8(0x001C,nzv8(read8(0x001C) & 0xFD));
LEC61: goto LEC74;
LEC63: if ((read8(0x001D) & 0x80) == 0x80) goto LEC74;
LEC67: test8(read8(0x0178));
LEC6A: if (!Z) goto LEC74;
LEC6C: A=inc8(A);
LEC6D: sub8(A,read8(u16(X+0x8F)));
LEC6F: if (C) goto LEC75;
LEC71: write8(0x001C,nzv8(read8(0x001C) | 0x02));
LEC74: A=clear8();
LEC75: write8(0x0176,nzv8(A));
LEC78: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EC2D  12 3B 04 47  BRSET
 * EC31  CE 5B 00  LDX
 * EC34  1F 06 02 3C  BRCLR
 * EC38  B6 01 76  LDAA
 * EC3B  12 8E 80 24  BRSET
 * EC3F  F6 01 4F  LDAB
 * EC42  2A 01  BPL
 * EC44  50  NEGB
 * EC45  E1 8E  CMPB
 * EC47  22 1A  BHI
 * EC49  12 95 20 27  BRSET
 * EC4D  14 95 20  BSET
 * EC50  13 1C 02 20  BRCLR
 * EC54  D6 2A  LDAB
 * EC56  E1 90  CMPB
 * EC58  24 1A  BCC
 * EC5A  5C  INCB
 * EC5B  5C  INCB
 * EC5C  D7 2A  STAB
 * EC5E  15 1C 02  BCLR
 * EC61  20 11  BRA
 * EC63  12 1D 80 0D  BRSET
 * EC67  7D 01 78  TST
 * EC6A  26 08  BNE
 * EC6C  4C  INCA
 * EC6D  A1 8F  CMPA
 * EC6F  25 04  BCS
 * EC71  14 1C 02  BSET
 * EC74  4F  CLRA
 * EC75  B7 01 76  STAA
 * EC78  39  RTS
 */
