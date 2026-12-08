/* BMHM $31 — F550..F563;15 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/math/gain_word.c
 * Finding: A supplies gain, X points to big-endian input word. Low-byte product is rounded by MUL carry and ADCA; high-byte product plus saved rounded term supplies D. X restored, Y untouched, stack scratch writes explicit. Legacy scalar agrees for stable nonaliased input.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state gain_word_F550() {
    push8(A); B=nzv8(read8(X+1)); // F550/F551
    D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // F553/F554
    B=pull8(); push8(A); // F556/F557
    A=nzv8(read8(X)); D=u16(A*B); C=bit(D,7); // F558/F55A
    push16(X); X=u16(SP+1); // F55B/F55C
    B=add8(B,read8(X+2),0); A=add8(A,0,C); // F55D/F55F
    X=pull16(); SP=u16(SP+1); // F561/F562
    PC=pull16(); transfer(PC); // F563
}

/* Exact reviewed PC/byte anchors:
 * F550  36  PSHA
 * F551  E6 01  LDAB
 * F553  3D  MUL
 * F554  89 00  ADCA
 * F556  33  PULB
 * F557  36  PSHA
 * F558  A6 00  LDAA
 * F55A  3D  MUL
 * F55B  3C  PSHX
 * F55C  30  TSX
 * F55D  EB 02  ADDB
 * F55F  89 00  ADCA
 * F561  38  PULX
 * F562  31  INS
 * F563  39  RTS
 */
