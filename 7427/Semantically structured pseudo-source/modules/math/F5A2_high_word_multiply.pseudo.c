/* BMHM $31 — high word of unsigned D × X with no rounding.
 * Four byte products use an on-stack work area. D:X is the full product;
 * the final PULX retrieves the low product word from overwritten stack bytes.
 */
machine_state high_word_multiply_F5A2() {
LF5A2: push16(X);
LF5A3: push8(A);
LF5A4: push16(X);
LF5A5: push8(B);
LF5A6: push8(A);
LF5A7: X=u16(SP+1);
LF5A8: A=nzv8(read8(u16(X+3)));
LF5AA: D=u16(A*B); C=bit(D,7);
LF5AB: write16(u16(X+5),nzv16(D));
LF5AD: D=nzv16(read16(u16(X+1)));
LF5AF: D=u16(A*B); C=bit(D,7);
LF5B0: B=add8(B,read8(u16(X+5)));
LF5B2: A=add8(A,0,C);
LF5B4: write16(u16(X+4),nzv16(D));
LF5B6: A=nzv8(read8(X));
LF5B8: B=nzv8(read8(u16(X+3)));
LF5BA: clear_memory8(u16(X+3));
LF5BC: D=u16(A*B); C=bit(D,7);
LF5BD: D=add16(D,read16(u16(X+4)));
LF5BF: write8(u16(X+3),rol8(read8(u16(X+3))));
LF5C1: write16(u16(X+4),nzv16(D));
LF5C3: A=nzv8(read8(X));
LF5C5: B=nzv8(read8(u16(X+2)));
LF5C7: D=u16(A*B); C=bit(D,7);
LF5C8: D=add16(D,read16(u16(X+3)));
LF5CA: SP=u16(SP+1);
LF5CB: X=pull16();
LF5CC: X=pull16();
LF5CD: X=pull16();
LF5CE: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F5A2  3C  PSHX
 * F5A3  36  PSHA
 * F5A4  3C  PSHX
 * F5A5  37  PSHB
 * F5A6  36  PSHA
 * F5A7  30  TSX
 * F5A8  A6 03  LDAA
 * F5AA  3D  MUL
 * F5AB  ED 05  STD
 * F5AD  EC 01  LDD
 * F5AF  3D  MUL
 * F5B0  EB 05  ADDB
 * F5B2  89 00  ADCA
 * F5B4  ED 04  STD
 * F5B6  A6 00  LDAA
 * F5B8  E6 03  LDAB
 * F5BA  6F 03  CLR
 * F5BC  3D  MUL
 * F5BD  E3 04  ADDD
 * F5BF  69 03  ROL
 * F5C1  ED 04  STD
 * F5C3  A6 00  LDAA
 * F5C5  E6 02  LDAB
 * F5C7  3D  MUL
 * F5C8  E3 03  ADDD
 * F5CA  31  INS
 * F5CB  38  PULX
 * F5CC  38  PULX
 * F5CD  38  PULX
 * F5CE  39  RTS
 */
