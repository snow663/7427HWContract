/* BMHM $31 — $F02F–$F0AC.
 * Qualify the low-gear ratio ceiling and preserve the native first-observation recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_ratio_lowgear_F02F() {
LF02F: if ((read8(0x003B) & 0x04) == 0x04) goto LF057;
LF033: X=nzv16(0x5B00);
LF036: if ((read8(u16(X+0x08)) & 0x20) == 0) goto LF055;
LF03A: A=nzv8(read8(0x0180));
LF03D: if ((read8(0x0096) & 0x10) == 0x10) goto LF059;
LF041: write8(0x0096,nzv8(read8(0x0096) | 0x10));
LF044: if ((read8(0x001E) & 0x20) == 0) goto LF0A8;
LF048: B=nzv8(read8(0x002F));
LF04A: sub8(B,read8(u16(X+0xAB)));
LF04C: if (!C) goto LF0A8;
LF04E: B=inc8(B);
LF04F: B=inc8(B);
LF050: write8(0x002F,nzv8(B));
LF052: write8(0x001E,nzv8(read8(0x001E) & 0xDF));
LF055: goto LF0A8;
LF057: goto LF0AC;
LF059: if ((read8(0x001E) & 0x20) == 0x20) goto LF0A8;
LF05D: B=nzv8(read8(0x00D9));
LF05F: sub8(B,0x02);
LF061: if (!C) goto LF0A8;
LF063: Y=nzv16(read16(0x00F9));
LF066: sub16(Y,read16(u16(X+0xB9)));
LF069: if (!C && !Z) goto LF0A8;
LF06B: if ((read8(0x0016) & 0x01) == 0x01) goto LF0A8;
LF06F: if ((read8(0x0017) & 0x80) == 0x80) goto LF0A8;
LF073: B=nzv8(read8(0x00B2));
LF075: sub8(B,read8(u16(X+0xAC)));
LF077: if (C || Z) goto LF0A8;
LF079: if ((read8(0x001C) & 0x08) == 0x08) goto LF0A8;
LF07D: Y=nzv16(read16(0x01AC));
LF081: sub16(Y,read16(u16(X+0x84)));
LF084: if (C || Z) goto LF0A8;
LF086: if ((read8(0x0017) & 0x20) == 0x20) goto LF0A8;
LF08A: if ((read8(0x001C) & 0x04) == 0x04) goto LF0A8;
LF08E: if ((read8(0x001C) & 0x01) == 0x01) goto LF0A8;
LF092: B=nzv8(read8(0x00D7));
LF094: sub8(B,read8(u16(X+0xAD)));
LF096: if (C || Z) goto LF0A8;
LF098: if ((read8(0x0017) & 0x02) == 0x02) goto LF0A8;
LF09C: if ((read8(0x00A2) & 0x0F) == 0) goto LF0A8;
LF0A0: A=inc8(A);
LF0A1: sub8(A,read8(u16(X+0xAA)));
LF0A3: if (C) goto LF0A9;
LF0A5: write8(0x001E,nzv8(read8(0x001E) | 0x20));
LF0A8: A=clear8();
LF0A9: write8(0x0180,nzv8(A));
LF0AC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F02F  12 3B 04 24  BRSET
 * F033  CE 5B 00  LDX
 * F036  1F 08 20 1B  BRCLR
 * F03A  B6 01 80  LDAA
 * F03D  12 96 10 18  BRSET
 * F041  14 96 10  BSET
 * F044  13 1E 20 60  BRCLR
 * F048  D6 2F  LDAB
 * F04A  E1 AB  CMPB
 * F04C  24 5A  BCC
 * F04E  5C  INCB
 * F04F  5C  INCB
 * F050  D7 2F  STAB
 * F052  15 1E 20  BCLR
 * F055  20 51  BRA
 * F057  20 53  BRA
 * F059  12 1E 20 4B  BRSET
 * F05D  D6 D9  LDAB
 * F05F  C1 02  CMPB
 * F061  24 45  BCC
 * F063  18 DE F9  LDY
 * F066  1A AC B9  CPY
 * F069  22 3D  BHI
 * F06B  12 16 01 39  BRSET
 * F06F  12 17 80 35  BRSET
 * F073  D6 B2  LDAB
 * F075  E1 AC  CMPB
 * F077  23 2F  BLS
 * F079  12 1C 08 2B  BRSET
 * F07D  18 FE 01 AC  LDY
 * F081  1A AC 84  CPY
 * F084  23 22  BLS
 * F086  12 17 20 1E  BRSET
 * F08A  12 1C 04 1A  BRSET
 * F08E  12 1C 01 16  BRSET
 * F092  D6 D7  LDAB
 * F094  E1 AD  CMPB
 * F096  23 10  BLS
 * F098  12 17 02 0C  BRSET
 * F09C  13 A2 0F 08  BRCLR
 * F0A0  4C  INCA
 * F0A1  A1 AA  CMPA
 * F0A3  25 04  BCS
 * F0A5  14 1E 20  BSET
 * F0A8  4F  CLRA
 * F0A9  B7 01 80  STAA
 * F0AC  39  RTS
 */
