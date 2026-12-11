/* BMHM $31 — $FAA9–$FAC7.
 * Disarm the action, copy the fixed block using live reads, and complement the current ID after the loop.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_upload_FAA9() {
LFAA9: sub8(B,0x01);
LFAAB: if (!Z) transfer(0xFACA);
LFAAD: write8(0x0001,nzv8(read8(0x0001) & 0xFE));
LFAB0: X=nzv16(read16(0x038E));
LFAB3: Y=nzv16(0x0390);
LFAB7: B=nzv8(0x20);
LFAB9: A=nzv8(read8(Y));
LFABC: write8(X,nzv8(A));
LFABE: Y=inc16_z(Y);
LFAC0: X=inc16_z(X);
LFAC1: B=dec8(B);
LFAC2: if (!Z) goto LFAB9;
LFAC4: write8(0x0364,nzv8(~read8(0x0364))); C=1;
LFAC7: transfer(0xFBD4);
}

/* Exact reviewed PC/byte anchors:
 * FAA9  C1 01  CMPB
 * FAAB  26 1D  BNE
 * FAAD  15 01 01  BCLR
 * FAB0  FE 03 8E  LDX
 * FAB3  18 CE 03 90  LDY
 * FAB7  C6 20  LDAB
 * FAB9  18 A6 00  LDAA
 * FABC  A7 00  STAA
 * FABE  18 08  INY
 * FAC0  08  INX
 * FAC1  5A  DECB
 * FAC2  26 F5  BNE
 * FAC4  73 03 64  COM
 * FAC7  7E FB D4  JMP
 */
