/* BMHM $31 — $EBC0–$EC2C.
 * Use N-based magnitude after wrapped subtraction and select the threshold by range.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_output_speed_EBC0() {
LEBC0: if ((read8(0x003B) & 0x04) == 0x04) goto LEC2C;
LEBC4: X=nzv16(0x5B00);
LEBC7: if ((read8(u16(X+0x06)) & 0x04) == 0) goto LEC28;
LEBCB: D=nzv16(read16(0x00D5));
LEBCD: D=sub16(D,read16(0x00CC));
LEBCF: if (!N) goto LEBD5;
LEBD1: B=neg8(B);
LEBD2: A=neg8(A);
LEBD3: A=sub8_with_borrow(A,0x00,C);
LEBD5: if ((read8(0x00A2) & 0x50) == 0) goto LEBDF;
LEBD9: sub16(D,read16(0x5B88));
LEBDD: goto LEBE3;
LEBDF: sub16(D,read16(0x5B86));
LEBE3: if (!C && !Z) goto LEC00;
LEBE5: if ((read8(0x0095) & 0x10) == 0x10) goto LEC28;
LEBE9: write8(0x0095,nzv8(read8(0x0095) | 0x10));
LEBEC: if ((read8(0x001C) & 0x04) == 0) goto LEC28;
LEBF0: B=nzv8(read8(0x0029));
LEBF2: sub8(B,read8(0x5B8C));
LEBF5: if (!C) goto LEC28;
LEBF7: B=inc8(B);
LEBF8: B=inc8(B);
LEBF9: write8(0x0029,nzv8(B));
LEBFB: write8(0x001C,nzv8(read8(0x001C) & 0xFB));
LEBFE: goto LEC28;
LEC00: if ((read8(0x001C) & 0x04) == 0x04) goto LEC28;
LEC04: A=nzv8(read8(0x01AB));
LEC07: if (!Z) goto LEC28;
LEC09: D=nzv16(read16(0x01AC));
LEC0C: sub16(D,read16(0x5B8A));
LEC10: if (C) goto LEC28;
LEC12: A=nzv8(read8(0x00A1));
LEC14: sub8(A,0xFF);
LEC16: if (!Z) goto LEC28;
LEC18: if ((read8(0x0017) & 0x02) == 0x02) goto LEC28;
LEC1C: A=nzv8(read8(0x0175));
LEC1F: A=inc8(A);
LEC20: sub8(A,read8(0x5B8D));
LEC23: if (C) goto LEC29;
LEC25: write8(0x001C,nzv8(read8(0x001C) | 0x04));
LEC28: A=clear8();
LEC29: write8(0x0175,nzv8(A));
LEC2C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EBC0  12 3B 04 68  BRSET
 * EBC4  CE 5B 00  LDX
 * EBC7  1F 06 04 5D  BRCLR
 * EBCB  DC D5  LDD
 * EBCD  93 CC  SUBD
 * EBCF  2A 04  BPL
 * EBD1  50  NEGB
 * EBD2  40  NEGA
 * EBD3  82 00  SBCA
 * EBD5  13 A2 50 06  BRCLR
 * EBD9  1A B3 5B 88  CPD
 * EBDD  20 04  BRA
 * EBDF  1A B3 5B 86  CPD
 * EBE3  22 1B  BHI
 * EBE5  12 95 10 3F  BRSET
 * EBE9  14 95 10  BSET
 * EBEC  13 1C 04 38  BRCLR
 * EBF0  D6 29  LDAB
 * EBF2  F1 5B 8C  CMPB
 * EBF5  24 31  BCC
 * EBF7  5C  INCB
 * EBF8  5C  INCB
 * EBF9  D7 29  STAB
 * EBFB  15 1C 04  BCLR
 * EBFE  20 28  BRA
 * EC00  12 1C 04 24  BRSET
 * EC04  B6 01 AB  LDAA
 * EC07  26 1F  BNE
 * EC09  FC 01 AC  LDD
 * EC0C  1A B3 5B 8A  CPD
 * EC10  25 16  BCS
 * EC12  96 A1  LDAA
 * EC14  81 FF  CMPA
 * EC16  26 10  BNE
 * EC18  12 17 02 0C  BRSET
 * EC1C  B6 01 75  LDAA
 * EC1F  4C  INCA
 * EC20  B1 5B 8D  CMPA
 * EC23  25 04  BCS
 * EC25  14 1C 04  BSET
 * EC28  4F  CLRA
 * EC29  B7 01 75  STAA
 * EC2C  39  RTS
 */
