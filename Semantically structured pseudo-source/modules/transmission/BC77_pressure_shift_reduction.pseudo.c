/* BMHM $31 — $BC77–$BCC5.
 * Preserve the ratio-driven timer reload and use the timer-store flags after restoring entry A.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_shift_reduction_BC77() {
LBC77: push8(A);
LBC78: A=nzv8(read8(0x0198));
LBC7B: if (Z) goto LBC7E;
LBC7D: A=dec8(A);
LBC7E: X=nzv16(read16(0x00F9));
LBC80: if ((read8(0x0083) & 0x03) == 0) goto LBCB6;
LBC84: B=nzv8(read8(0x00D9));
LBC86: sub8(B,0x02);
LBC88: if (!Z) goto LBC97;
LBC8A: sub16(X,read16(0x68AF));
LBC8D: if (C || Z) goto LBCB6;
LBC8F: A=nzv8(read8(0x5F06));
LBC92: B=nzv8(read8(0x5F07));
LBC95: goto LBCB3;
LBC97: sub8(B,0x03);
LBC99: if (!Z) goto LBCB6;
LBC9B: sub16(X,read16(0x68AF));
LBC9E: if (C || Z) goto LBCA8;
LBCA0: A=nzv8(read8(0x5F08));
LBCA3: B=nzv8(read8(0x5F09));
LBCA6: goto LBCB3;
LBCA8: sub16(X,read16(0x68B1));
LBCAB: if (C || Z) goto LBCB6;
LBCAD: A=nzv8(read8(0x5F0A));
LBCB0: B=nzv8(read8(0x5F0B));
LBCB3: write8(0x0199,nzv8(B));
LBCB6: write8(0x0198,nzv8(A));
LBCB9: A=pull8();
LBCBA: if (Z) goto LBCC5;
LBCBC: A=sub8(A,read8(0x0199));
LBCBF: if (!V) goto LBCC5;
LBCC1: A=nzv8(0x7F);
LBCC3: A=add8(A,0x00,C);
LBCC5: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BC77  36  PSHA
 * BC78  B6 01 98  LDAA
 * BC7B  27 01  BEQ
 * BC7D  4A  DECA
 * BC7E  DE F9  LDX
 * BC80  13 83 03 32  BRCLR
 * BC84  D6 D9  LDAB
 * BC86  C1 02  CMPB
 * BC88  26 0D  BNE
 * BC8A  BC 68 AF  CPX
 * BC8D  23 27  BLS
 * BC8F  B6 5F 06  LDAA
 * BC92  F6 5F 07  LDAB
 * BC95  20 1C  BRA
 * BC97  C1 03  CMPB
 * BC99  26 1B  BNE
 * BC9B  BC 68 AF  CPX
 * BC9E  23 08  BLS
 * BCA0  B6 5F 08  LDAA
 * BCA3  F6 5F 09  LDAB
 * BCA6  20 0B  BRA
 * BCA8  BC 68 B1  CPX
 * BCAB  23 09  BLS
 * BCAD  B6 5F 0A  LDAA
 * BCB0  F6 5F 0B  LDAB
 * BCB3  F7 01 99  STAB
 * BCB6  B7 01 98  STAA
 * BCB9  32  PULA
 * BCBA  27 09  BEQ
 * BCBC  B0 01 99  SUBA
 * BCBF  28 04  BVC
 * BCC1  86 7F  LDAA
 * BCC3  89 00  ADCA
 * BCC5  39  RTS
 */
