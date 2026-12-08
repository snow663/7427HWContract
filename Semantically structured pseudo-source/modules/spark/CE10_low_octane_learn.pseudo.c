/* BMHM $31 — CE10..CE7B;43 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/low_octane_learn.c
 * Finding: Full phase byte must equal06. Old activity sampled before fault gate; fault decrements with zero floor but leaves latches. Decreasing load qualifies regardless of increase limit. Low threshold tested before high; first observation rescales retained activity, middle band clears both latches without stores.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state low_octane_learn_CE10() {
LCE10: A=nzv8(read8(0x0002));
LCE12: (void)sub8(A,0x06);
LCE14: if (!Z) goto LCE7B;
LCE16: B=nzv8(read8(0x0209));
LCE19: if (((read8(0x0019) & 0x10))) goto LCE64;
LCE1D: A=nzv8(read8(0x0006));
LCE1F: (void)sub8(A,read8(0x45B6));
LCE22: if (C || Z) goto LCE78;
LCE24: A=nzv8(read8(0x01C0));
LCE27: (void)sub8(A,read8(0x45B7));
LCE2A: if (C) goto LCE78;
LCE2C: A=sub8(A,read8(0x01C2));
LCE2F: if (C) goto LCE36;
LCE31: (void)sub8(A,read8(0x45B8));
LCE34: if (!C && !Z) goto LCE78;
LCE36: A=nzv8(read8(0x020C));
LCE39: (void)sub8(A,read8(0x45BA));
LCE3C: if (C || Z) goto LCE58;
LCE3E: (void)sub8(A,read8(0x45B9));
LCE41: if (C || Z) goto LCE78;
LCE43: if (((read8(0x0052) & 0x01))) goto LCE4F;
LCE47: write8(0x0052,nzv8(read8(0x0052) | 0x01));
LCE4A: write8(0x0052,nzv8(read8(0x0052) & ~ 0x02));
LCE4D: goto LCE6A;
LCE4F: B=add8(B,read8(0x45BB),0);
LCE52: if (!C) goto LCE6A;
LCE54: B=nzv8(0xFF);
LCE56: goto LCE6A;
LCE58: if (((read8(0x0052) & 0x02))) goto LCE64;
LCE5C: write8(0x0052,nzv8(read8(0x0052) | 0x02));
LCE5F: write8(0x0052,nzv8(read8(0x0052) & ~ 0x01));
LCE62: goto LCE6A;
LCE64: B=sub8(B,read8(0x45BC));
LCE67: if (!C) goto LCE6A;
LCE69: B=clear8();
LCE6A: write8(0x0209,nzv8(B));
LCE6D: A=nzv8(read8(0x45BD));
LCE70: D=u16(A*B); C=bit(D,7);
LCE71: A=add8(A,0x00,C);
LCE73: write8(0x020A,nzv8(A));
LCE76: goto LCE7B;
LCE78: write8(0x0052,nzv8(read8(0x0052) & ~ 0x03));
LCE7B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CE10  96 02  LDAA
 * CE12  81 06  CMPA
 * CE14  26 65  BNE
 * CE16  F6 02 09  LDAB
 * CE19  12 19 10 47  BRSET
 * CE1D  96 06  LDAA
 * CE1F  B1 45 B6  CMPA
 * CE22  23 54  BLS
 * CE24  B6 01 C0  LDAA
 * CE27  B1 45 B7  CMPA
 * CE2A  25 4C  BCS
 * CE2C  B0 01 C2  SUBA
 * CE2F  25 05  BCS
 * CE31  B1 45 B8  CMPA
 * CE34  22 42  BHI
 * CE36  B6 02 0C  LDAA
 * CE39  B1 45 BA  CMPA
 * CE3C  23 1A  BLS
 * CE3E  B1 45 B9  CMPA
 * CE41  23 35  BLS
 * CE43  12 52 01 08  BRSET
 * CE47  14 52 01  BSET
 * CE4A  15 52 02  BCLR
 * CE4D  20 1B  BRA
 * CE4F  FB 45 BB  ADDB
 * CE52  24 16  BCC
 * CE54  C6 FF  LDAB
 * CE56  20 12  BRA
 * CE58  12 52 02 08  BRSET
 * CE5C  14 52 02  BSET
 * CE5F  15 52 01  BCLR
 * CE62  20 06  BRA
 * CE64  F0 45 BC  SUBB
 * CE67  24 01  BCC
 * CE69  5F  CLRB
 * CE6A  F7 02 09  STAB
 * CE6D  B6 45 BD  LDAA
 * CE70  3D  MUL
 * CE71  89 00  ADCA
 * CE73  B7 02 0A  STAA
 * CE76  20 03  BRA
 * CE78  15 52 03  BCLR
 * CE7B  39  RTS
 */
