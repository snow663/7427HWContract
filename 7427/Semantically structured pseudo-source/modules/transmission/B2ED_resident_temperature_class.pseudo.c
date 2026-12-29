/* BMHM $31 — $B2ED–$B318.
 * Use the signed hysteresis comparisons and fetch both gain bytes from the finally saved class.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_temperature_class_B2ED() {
LB2ED: A=nzv8(read8(0x00B5));
LB2EF: B=nzv8(0x08);
LB2F1: D=u16(A*B); C=bit(D,7);
LB2F2: D=sub16(D,0x0001);
LB2F5: if (N != V) goto LB2FC;
LB2F7: sub8(A,read8(0x0152));
LB2FA: if (N == V) goto LB304;
LB2FC: D=add16(D,0x0011);
LB2FF: sub8(A,read8(0x0152));
LB302: if (N == V) goto LB307;
LB304: write8(0x0152,nzv8(A));
LB307: B=nzv8(read8(0x0152));
LB30A: X=nzv16(0xB31D);
LB30D: X=u16(X+B);
LB30E: A=nzv8(read8(X));
LB310: write8(0x0153,nzv8(A));
LB313: A=nzv8(read8(u16(X+0x08)));
LB315: write8(0x0154,nzv8(A));
LB318: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B2ED  96 B5  LDAA
 * B2EF  C6 08  LDAB
 * B2F1  3D  MUL
 * B2F2  83 00 01  SUBD
 * B2F5  2D 05  BLT
 * B2F7  B1 01 52  CMPA
 * B2FA  2C 08  BGE
 * B2FC  C3 00 11  ADDD
 * B2FF  B1 01 52  CMPA
 * B302  2C 03  BGE
 * B304  B7 01 52  STAA
 * B307  F6 01 52  LDAB
 * B30A  CE B3 1D  LDX
 * B30D  3A  ABX
 * B30E  A6 00  LDAA
 * B310  B7 01 53  STAA
 * B313  A6 08  LDAA
 * B315  B7 01 54  STAA
 * B318  39  RTS
 */
