/* BMHM $31 — $C180–$C23C.
 * Preserve release seeding, rate priority, the extra low-byte decrement on borrow and the early/late slip-age exits.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_release_C180() {
LC180: if ((read8(0x0089) & 0x40) == 0x40) goto LC18B;
LC184: if ((read8(0x0089) & 0x10) == 0x10) goto LC19F;
LC188: transfer(0xC260);
LC18B: write8(0x0089,nzv8(read8(0x0089) | 0x10));
LC18E: write8(0x0089,nzv8(read8(0x0089) & 0x9F));
LC191: write8(0x008A,nzv8(read8(0x008A) & 0xBF));
LC194: A=clear8();
LC195: B=clear8();
LC196: write16(0x011F,nzv16(D));
LC199: write8(0x012D,nzv8(A));
LC19C: write8(0x012E,nzv8(A));
LC19F: X=nzv16(0xC380);
LC1A2: B=nzv8(read8(0x00D9));
LC1A4: A=nzv8(read8(0x007F));
LC1A6: call_resident(0xD8FE,0xC1A9);
LC1A9: if (!C) goto LC1AE;
LC1AB: X=nzv16(0x6CC5);
LC1AE: Y=nzv16(0x010C);
LC1B2: call_resident(0xC271,0xC1B5);
LC1B5: A=nzv8(read8(0x0110));
LC1B8: if (!Z) goto LC1D8;
LC1BA: A=nzv8(read8(0x018E));
LC1BD: if (Z) goto LC1C4;
LC1BF: A=nzv8(read8(0x6ADE));
LC1C2: goto LC1D8;
LC1C4: X=nzv16(0xC3C4);
LC1C7: B=nzv8(read8(0x00D9));
LC1C9: A=nzv8(read8(0x007F));
LC1CB: call_resident(0xD8FE,0xC1CE);
LC1CE: if (!C) goto LC1D3;
LC1D0: X=nzv16(0x6D1A);
LC1D3: A=nzv8(read8(0x00B2));
LC1D5: call_resident(0xF4C1,0xC1D8);
LC1D8: B=nzv8(0x08);
LC1DA: D=u16(A*B); C=bit(D,7);
LC1DB: write8(0x018F,nzv8(A));
LC1DE: B=add8(B,read8(0x018F));
LC1E1: B=sub8(B,read8(0x0127));
LC1E4: if (!C) goto LC1E7;
LC1E6: B=dec8(B);
LC1E7: A=sub8_with_borrow(A,read8(0x0126),C);
LC1EA: if (!C) goto LC23C;
LC1EC: A=neg8(A);
LC1ED: B=neg8(B);
LC1EE: A=sub8_with_borrow(A,0x00,C);
LC1F0: sub16(D,read16(0x00F1));
LC1F3: if (C || Z) goto LC1F7;
LC1F5: D=nzv16(read16(0x00F1));
LC1F7: write16(0x00F3,nzv16(D));
LC1F9: D=nzv16(read16(0x012B));
LC1FC: sub16(D,read16(0x00F3));
LC1FF: if (!C && !Z) goto LC23C;
LC201: if ((read8(0x008A) & 0x40) == 0x40) goto LC228;
LC205: D=nzv16(read16(0x00ED));
LC207: D=sub16(D,read16(0x6ADF));
LC20A: if (!C && !Z) goto LC220;
LC20C: A=nzv8(read8(0x010D));
LC20F: if (!Z) goto LC219;
LC211: X=nzv16(0x6D3C);
LC214: A=nzv8(read8(0x00B2));
LC216: call_resident(0xF4C1,0xC219);
LC219: sub8(A,read8(0x012D));
LC21C: if (!C) goto LC23A;
LC21E: goto LC23C;
LC220: A=nzv8(read8(0x012D));
LC223: write8(0x00E5,nzv8(A));
LC225: write8(0x008A,nzv8(read8(0x008A) | 0x40));
LC228: A=nzv8(read8(0x010E));
LC22B: if (!Z) goto LC235;
LC22D: X=nzv16(0x6D4D);
LC230: A=nzv8(read8(0x00B2));
LC232: call_resident(0xF4C1,0xC235);
LC235: sub8(A,read8(0x012D));
LC238: if (C) goto LC23C;
LC23A: transfer(0xC23F);
LC23C: transfer(0xC260);
}

/* Exact reviewed PC/byte anchors:
 * C180  12 89 40 07  BRSET
 * C184  12 89 10 17  BRSET
 * C188  7E C2 60  JMP
 * C18B  14 89 10  BSET
 * C18E  15 89 60  BCLR
 * C191  15 8A 40  BCLR
 * C194  4F  CLRA
 * C195  5F  CLRB
 * C196  FD 01 1F  STD
 * C199  B7 01 2D  STAA
 * C19C  B7 01 2E  STAA
 * C19F  CE C3 80  LDX
 * C1A2  D6 D9  LDAB
 * C1A4  96 7F  LDAA
 * C1A6  BD D8 FE  JSR
 * C1A9  24 03  BCC
 * C1AB  CE 6C C5  LDX
 * C1AE  18 CE 01 0C  LDY
 * C1B2  BD C2 71  JSR
 * C1B5  B6 01 10  LDAA
 * C1B8  26 1E  BNE
 * C1BA  B6 01 8E  LDAA
 * C1BD  27 05  BEQ
 * C1BF  B6 6A DE  LDAA
 * C1C2  20 14  BRA
 * C1C4  CE C3 C4  LDX
 * C1C7  D6 D9  LDAB
 * C1C9  96 7F  LDAA
 * C1CB  BD D8 FE  JSR
 * C1CE  24 03  BCC
 * C1D0  CE 6D 1A  LDX
 * C1D3  96 B2  LDAA
 * C1D5  BD F4 C1  JSR
 * C1D8  C6 08  LDAB
 * C1DA  3D  MUL
 * C1DB  B7 01 8F  STAA
 * C1DE  FB 01 8F  ADDB
 * C1E1  F0 01 27  SUBB
 * C1E4  24 01  BCC
 * C1E6  5A  DECB
 * C1E7  B2 01 26  SBCA
 * C1EA  24 50  BCC
 * C1EC  40  NEGA
 * C1ED  50  NEGB
 * C1EE  82 00  SBCA
 * C1F0  1A 93 F1  CPD
 * C1F3  23 02  BLS
 * C1F5  DC F1  LDD
 * C1F7  DD F3  STD
 * C1F9  FC 01 2B  LDD
 * C1FC  1A 93 F3  CPD
 * C1FF  22 3B  BHI
 * C201  12 8A 40 23  BRSET
 * C205  DC ED  LDD
 * C207  B3 6A DF  SUBD
 * C20A  22 14  BHI
 * C20C  B6 01 0D  LDAA
 * C20F  26 08  BNE
 * C211  CE 6D 3C  LDX
 * C214  96 B2  LDAA
 * C216  BD F4 C1  JSR
 * C219  B1 01 2D  CMPA
 * C21C  24 1C  BCC
 * C21E  20 1C  BRA
 * C220  B6 01 2D  LDAA
 * C223  97 E5  STAA
 * C225  14 8A 40  BSET
 * C228  B6 01 0E  LDAA
 * C22B  26 08  BNE
 * C22D  CE 6D 4D  LDX
 * C230  96 B2  LDAA
 * C232  BD F4 C1  JSR
 * C235  B1 01 2D  CMPA
 * C238  25 02  BCS
 * C23A  20 03  BRA
 * C23C  7E C2 60  JMP
 */
