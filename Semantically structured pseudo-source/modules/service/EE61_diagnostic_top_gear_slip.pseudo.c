/* BMHM $31 — $EE61–$EEBB.
 * Use word magnitude and actual gear/TCC/fault gates before incrementing the timer.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_top_gear_slip_EE61() {
LEE61: if ((read8(0x003B) & 0x04) == 0x04) goto LEEBB;
LEE65: X=nzv16(0x5B00);
LEE68: if ((read8(u16(X+0x06)) & 0x20) == 0) goto LEEB7;
LEE6C: A=nzv8(read8(0x0172));
LEE6F: Y=nzv16(read16(0x00ED));
LEE72: sub16(Y,read16(u16(X+0x77)));
LEE75: if (!C && !Z) goto LEE91;
LEE77: if ((read8(0x0095) & 0x04) == 0x04) goto LEEB7;
LEE7B: write8(0x0095,nzv8(read8(0x0095) | 0x04));
LEE7E: if ((read8(0x001C) & 0x20) == 0) goto LEEB7;
LEE82: B=nzv8(read8(0x0028));
LEE84: sub8(B,read8(u16(X+0x7A)));
LEE86: if (!C) goto LEEB7;
LEE88: B=inc8(B);
LEE89: B=inc8(B);
LEE8A: write8(0x0028,nzv8(B));
LEE8C: write8(0x001C,nzv8(read8(0x001C) & 0xDF));
LEE8F: goto LEEB7;
LEE91: if ((read8(0x001C) & 0x20) == 0x20) goto LEEB7;
LEE95: B=nzv8(read8(0x00D9));
LEE97: sub8(B,0x03);
LEE99: if (!Z) goto LEEB7;
LEE9B: if ((read8(0x0089) & 0x20) == 0) goto LEEB7;
LEE9F: if ((read8(0x001C) & 0x08) == 0x08) goto LEEB7;
LEEA3: if ((read8(0x001C) & 0x01) == 0x01) goto LEEB7;
LEEA7: if ((read8(0x0017) & 0x02) == 0x02) goto LEEB7;
LEEAB: if ((read8(0x00A2) & 0x0F) == 0) goto LEEB7;
LEEAF: A=inc8(A);
LEEB0: sub8(A,read8(u16(X+0x79)));
LEEB2: if (C) goto LEEB8;
LEEB4: write8(0x001C,nzv8(read8(0x001C) | 0x20));
LEEB7: A=clear8();
LEEB8: write8(0x0172,nzv8(A));
LEEBB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EE61  12 3B 04 56  BRSET
 * EE65  CE 5B 00  LDX
 * EE68  1F 06 20 4B  BRCLR
 * EE6C  B6 01 72  LDAA
 * EE6F  18 DE ED  LDY
 * EE72  1A AC 77  CPY
 * EE75  22 1A  BHI
 * EE77  12 95 04 3C  BRSET
 * EE7B  14 95 04  BSET
 * EE7E  13 1C 20 35  BRCLR
 * EE82  D6 28  LDAB
 * EE84  E1 7A  CMPB
 * EE86  24 2F  BCC
 * EE88  5C  INCB
 * EE89  5C  INCB
 * EE8A  D7 28  STAB
 * EE8C  15 1C 20  BCLR
 * EE8F  20 26  BRA
 * EE91  12 1C 20 22  BRSET
 * EE95  D6 D9  LDAB
 * EE97  C1 03  CMPB
 * EE99  26 1C  BNE
 * EE9B  13 89 20 18  BRCLR
 * EE9F  12 1C 08 14  BRSET
 * EEA3  12 1C 01 10  BRSET
 * EEA7  12 17 02 0C  BRSET
 * EEAB  13 A2 0F 08  BRCLR
 * EEAF  4C  INCA
 * EEB0  A1 79  CMPA
 * EEB2  25 04  BCS
 * EEB4  14 1C 20  BSET
 * EEB7  4F  CLRA
 * EEB8  B7 01 72  STAA
 * EEBB  39  RTS
 */
