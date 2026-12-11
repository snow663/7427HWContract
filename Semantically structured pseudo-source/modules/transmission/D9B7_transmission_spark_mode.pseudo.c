/* BMHM $31 — $D9B7–$DA6E.
 * Detect range entry from live and saved range, then preserve separate entry/retention thresholds, saturating age, and decay initialization.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_spark_mode_D9B7() {
LD9B7: if ((read8(0x00A2) & 0x0F) == 0) goto LD9BF;
LD9BB: if ((read8(0x00A3) & 0x0F) == 0) goto LD9C7;
LD9BF: if ((read8(0x00A2) & 0x20) == 0) goto LD9EF;
LD9C3: if ((read8(0x00A3) & 0x20) == 0x20) goto LD9EF;
LD9C7: write8(0x00A4,nzv8(read8(0x00A4) | 0x01));
LD9CA: write8(0x00A4,nzv8(read8(0x00A4) & 0xED));
LD9CD: clear_memory8(0x015D);
LD9D0: if ((read8(0x00A2) & 0x20) == 0x20) goto LD9DB;
LD9D4: X=nzv16(0x70D4);
LD9D7: if ((read8(X) & 0x01) == 0) goto LD9EC;
LD9DB: A=nzv8(read8(0x00D9));
LD9DD: sub8(A,0x03);
LD9DF: if (Z) goto LD9EC;
LD9E1: sub8(A,0x02);
LD9E3: if (Z) goto LD9EC;
LD9E5: A=nzv8(read8(0x00D7));
LD9E7: sub8(A,read8(0x70D3));
LD9EA: if (C || Z) goto LD9EF;
LD9EC: write8(0x00A4,nzv8(read8(0x00A4) & 0xFE));
LD9EF: if ((read8(0x00A4) & 0x03) == 0) goto LDA34;
LD9F3: A=nzv8(read8(0x015D));
LD9F6: A=inc8(A);
LD9F7: if (Z) goto LD9FC;
LD9F9: write8(0x015D,nzv8(A));
LD9FC: D=nzv16(read16(0x01AC));
LD9FF: sub16(D,read16(0x70B8));
LDA03: if (!C && !Z) goto LDA0C;
LDA05: A=nzv8(read8(0x00B2));
LDA07: sub8(A,read8(0x70BA));
LDA0A: if (C || Z) goto LDA12;
LDA0C: write8(0x00A4,nzv8(read8(0x00A4) | 0x02));
LDA0F: write8(0x00A4,nzv8(read8(0x00A4) & 0xFE));
LDA12: D=nzv16(read16(0x00C2));
LDA14: sub16(D,read16(0x70BB));
LDA18: if (C) goto LDA22;
LDA1A: A=nzv8(read8(0x015D));
LDA1D: sub8(A,read8(0x70BD));
LDA20: if (C || Z) goto LDA67;
LDA22: if ((read8(0x00A4) & 0x02) == 0) goto LDA2F;
LDA26: write8(0x00A4,nzv8(read8(0x00A4) | 0x10));
LDA29: A=nzv8(read8(0x70D2));
LDA2C: write8(0x015E,nzv8(A));
LDA2F: write8(0x00A4,nzv8(read8(0x00A4) & 0xFC));
LDA32: goto LDA67;
LDA34: A=nzv8(read8(0x00D7));
LDA36: sub8(A,read8(0x70C2));
LDA39: if (!C) goto LDA50;
LDA3B: D=nzv16(read16(0x01AC));
LDA3E: sub16(D,read16(0x70BF));
LDA42: if (C || Z) goto LDA50;
LDA44: A=nzv8(read8(0x00B2));
LDA46: sub8(A,read8(0x70C1));
LDA49: if (C || Z) goto LDA50;
LDA4B: write8(0x00A4,nzv8(read8(0x00A4) | 0x04));
LDA4E: goto LDA67;
LDA50: A=nzv8(read8(0x00D7));
LDA52: sub8(A,read8(0x70BE));
LDA55: if (!C && !Z) goto LDA6B;
LDA57: D=nzv16(read16(0x01AC));
LDA5A: sub16(D,read16(0x70C3));
LDA5E: if (C) goto LDA6B;
LDA60: A=nzv8(read8(0x00B2));
LDA62: sub8(A,read8(0x70C5));
LDA65: if (C) goto LDA6B;
LDA67: if ((read8(0x00A2) & 0x50) == 0) goto LDA6E;
LDA6B: write8(0x00A4,nzv8(read8(0x00A4) & 0xFB));
LDA6E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D9B7  13 A2 0F 04  BRCLR
 * D9BB  13 A3 0F 08  BRCLR
 * D9BF  13 A2 20 2C  BRCLR
 * D9C3  12 A3 20 28  BRSET
 * D9C7  14 A4 01  BSET
 * D9CA  15 A4 12  BCLR
 * D9CD  7F 01 5D  CLR
 * D9D0  12 A2 20 07  BRSET
 * D9D4  CE 70 D4  LDX
 * D9D7  1F 00 01 11  BRCLR
 * D9DB  96 D9  LDAA
 * D9DD  81 03  CMPA
 * D9DF  27 0B  BEQ
 * D9E1  81 02  CMPA
 * D9E3  27 07  BEQ
 * D9E5  96 D7  LDAA
 * D9E7  B1 70 D3  CMPA
 * D9EA  23 03  BLS
 * D9EC  15 A4 01  BCLR
 * D9EF  13 A4 03 41  BRCLR
 * D9F3  B6 01 5D  LDAA
 * D9F6  4C  INCA
 * D9F7  27 03  BEQ
 * D9F9  B7 01 5D  STAA
 * D9FC  FC 01 AC  LDD
 * D9FF  1A B3 70 B8  CPD
 * DA03  22 07  BHI
 * DA05  96 B2  LDAA
 * DA07  B1 70 BA  CMPA
 * DA0A  23 06  BLS
 * DA0C  14 A4 02  BSET
 * DA0F  15 A4 01  BCLR
 * DA12  DC C2  LDD
 * DA14  1A B3 70 BB  CPD
 * DA18  25 08  BCS
 * DA1A  B6 01 5D  LDAA
 * DA1D  B1 70 BD  CMPA
 * DA20  23 45  BLS
 * DA22  13 A4 02 09  BRCLR
 * DA26  14 A4 10  BSET
 * DA29  B6 70 D2  LDAA
 * DA2C  B7 01 5E  STAA
 * DA2F  15 A4 03  BCLR
 * DA32  20 33  BRA
 * DA34  96 D7  LDAA
 * DA36  B1 70 C2  CMPA
 * DA39  24 15  BCC
 * DA3B  FC 01 AC  LDD
 * DA3E  1A B3 70 BF  CPD
 * DA42  23 0C  BLS
 * DA44  96 B2  LDAA
 * DA46  B1 70 C1  CMPA
 * DA49  23 05  BLS
 * DA4B  14 A4 04  BSET
 * DA4E  20 17  BRA
 * DA50  96 D7  LDAA
 * DA52  B1 70 BE  CMPA
 * DA55  22 14  BHI
 * DA57  FC 01 AC  LDD
 * DA5A  1A B3 70 C3  CPD
 * DA5E  25 0B  BCS
 * DA60  96 B2  LDAA
 * DA62  B1 70 C5  CMPA
 * DA65  25 04  BCS
 * DA67  13 A2 50 03  BRCLR
 * DA6B  15 A4 04  BCLR
 * DA6E  39  RTS
 */
