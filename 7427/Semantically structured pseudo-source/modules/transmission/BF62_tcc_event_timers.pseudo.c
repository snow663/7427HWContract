/* BMHM $31 — $BF62–$C00A.
 * Preserve age wrap suppression, accumulator decay, and the decrement-before-reload order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_event_timers_BF62() {
LBF62: X=nzv16(read16(0x011B));
LBF65: X=inc16_z(X);
LBF66: if (Z) goto LBF6B;
LBF68: write16(0x011B,nzv16(X));
LBF6B: X=nzv16(read16(0x011D));
LBF6E: X=inc16_z(X);
LBF6F: if (!Z) goto LBF72;
LBF71: X=dec16_z(X);
LBF72: write16(0x011D,nzv16(X));
LBF75: sub16(X,read16(0x6AE5));
LBF78: if (C) goto LBF8C;
LBF7A: A=clear8();
LBF7B: B=clear8();
LBF7C: write16(0x011D,nzv16(D));
LBF7F: D=nzv16(read16(0x0121));
LBF82: D=sub16(D,read16(0x6AE9));
LBF85: if (!C) goto LBF89;
LBF87: A=clear8();
LBF88: B=clear8();
LBF89: write16(0x0121,nzv16(D));
LBF8C: D=nzv16(read16(0x0121));
LBF8F: sub16(D,read16(0x6AE1));
LBF93: if (!C) goto LBF9B;
LBF95: D=nzv16(read16(0x6AE1));
LBF98: write16(0x0121,nzv16(D));
LBF9B: X=nzv16(0x6AB4);
LBF9E: if ((read8(0x008B) & 0x20) == 0) goto LBFB5;
LBFA2: A=nzv8(read8(0x0123));
LBFA5: sub8(A,read8(0x6AEB));
LBFA8: if (!C) goto LBFB2;
LBFAA: A=inc8(A);
LBFAB: if (Z) goto LBFB8;
LBFAD: write8(0x0123,nzv8(A));
LBFB0: goto LBFB8;
LBFB2: write8(0x008B,nzv8(read8(0x008B) & 0xDF));
LBFB5: clear_memory8(0x0123);
LBFB8: B=nzv8(read8(0x012D));
LBFBB: B=inc8(B);
LBFBC: if (Z) goto LBFC1;
LBFBE: write8(0x012D,nzv8(B));
LBFC1: B=nzv8(read8(0x012E));
LBFC4: B=inc8(B);
LBFC5: if (Z) goto LBFCA;
LBFC7: write8(0x012E,nzv8(B));
LBFCA: if ((read8(0x0089) & 0x40) == 0x40) goto LBFDB;
LBFCE: if ((read8(0x0089) & 0x10) == 0x10) goto LBFDB;
LBFD2: B=nzv8(read8(0x0125));
LBFD5: B=inc8(B);
LBFD6: if (Z) goto LBFDB;
LBFD8: write8(0x0125,nzv8(B));
LBFDB: A=nzv8(read8(0x018C));
LBFDE: if (Z) goto LBFE3;
LBFE0: A=dec8(A);
LBFE1: goto LBFEF;
LBFE3: if ((read8(0x0083) & 0x08) == 0) goto LBFF2;
LBFE7: X=nzv16(0x6AD2);
LBFEA: B=nzv8(read8(0x00D9));
LBFEC: X=u16(X+B);
LBFED: A=nzv8(read8(X));
LBFEF: write8(0x018C,nzv8(A));
LBFF2: A=nzv8(read8(0x0124));
LBFF5: if (Z) goto LBFFA;
LBFF7: A=dec8(A);
LBFF8: goto LC007;
LBFFA: if ((read8(0x0083) & 0x01) == 0) goto LC00A;
LBFFE: X=nzv16(0x6AD5);
LC001: B=nzv8(read8(0x00D9));
LC003: B=dec8(B);
LC004: X=u16(X+B);
LC005: A=nzv8(read8(X));
LC007: write8(0x0124,nzv8(A));
LC00A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BF62  FE 01 1B  LDX
 * BF65  08  INX
 * BF66  27 03  BEQ
 * BF68  FF 01 1B  STX
 * BF6B  FE 01 1D  LDX
 * BF6E  08  INX
 * BF6F  26 01  BNE
 * BF71  09  DEX
 * BF72  FF 01 1D  STX
 * BF75  BC 6A E5  CPX
 * BF78  25 12  BCS
 * BF7A  4F  CLRA
 * BF7B  5F  CLRB
 * BF7C  FD 01 1D  STD
 * BF7F  FC 01 21  LDD
 * BF82  B3 6A E9  SUBD
 * BF85  24 02  BCC
 * BF87  4F  CLRA
 * BF88  5F  CLRB
 * BF89  FD 01 21  STD
 * BF8C  FC 01 21  LDD
 * BF8F  1A B3 6A E1  CPD
 * BF93  24 06  BCC
 * BF95  FC 6A E1  LDD
 * BF98  FD 01 21  STD
 * BF9B  CE 6A B4  LDX
 * BF9E  13 8B 20 13  BRCLR
 * BFA2  B6 01 23  LDAA
 * BFA5  B1 6A EB  CMPA
 * BFA8  24 08  BCC
 * BFAA  4C  INCA
 * BFAB  27 0B  BEQ
 * BFAD  B7 01 23  STAA
 * BFB0  20 06  BRA
 * BFB2  15 8B 20  BCLR
 * BFB5  7F 01 23  CLR
 * BFB8  F6 01 2D  LDAB
 * BFBB  5C  INCB
 * BFBC  27 03  BEQ
 * BFBE  F7 01 2D  STAB
 * BFC1  F6 01 2E  LDAB
 * BFC4  5C  INCB
 * BFC5  27 03  BEQ
 * BFC7  F7 01 2E  STAB
 * BFCA  12 89 40 0D  BRSET
 * BFCE  12 89 10 09  BRSET
 * BFD2  F6 01 25  LDAB
 * BFD5  5C  INCB
 * BFD6  27 03  BEQ
 * BFD8  F7 01 25  STAB
 * BFDB  B6 01 8C  LDAA
 * BFDE  27 03  BEQ
 * BFE0  4A  DECA
 * BFE1  20 0C  BRA
 * BFE3  13 83 08 0B  BRCLR
 * BFE7  CE 6A D2  LDX
 * BFEA  D6 D9  LDAB
 * BFEC  3A  ABX
 * BFED  A6 00  LDAA
 * BFEF  B7 01 8C  STAA
 * BFF2  B6 01 24  LDAA
 * BFF5  27 03  BEQ
 * BFF7  4A  DECA
 * BFF8  20 0D  BRA
 * BFFA  13 83 01 0C  BRCLR
 * BFFE  CE 6A D5  LDX
 * C001  D6 D9  LDAB
 * C003  5A  DECB
 * C004  3A  ABX
 * C005  A6 00  LDAA
 * C007  B7 01 24  STAA
 * C00A  39  RTS
 */
