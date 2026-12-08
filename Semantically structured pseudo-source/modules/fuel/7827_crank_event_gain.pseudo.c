/* BMHM $31 — 7827..7859;24 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/fuel/crank_event_gain.c
 * Finding: Input word is live D, not an implicit global read. Age>23 selects repeat; otherwise hot/warm/cold in literal order. PSHB/PSHA and TSX pass saved word to F550; PULX loads original input word into X, not the entry X. ASLD carry saturates. Legacy scalar agrees under stable bindings.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state crank_event_gain_7827() {
    push8(B); push8(A); // 7827/7828
    B=nzv8(read8(0x02CE)); (void)sub8(B,0x17); // 7829/782C
    if (!C&&!Z) { // 782E
        B=nzv8(B&7); X=nzv16(0x4E26); // 7830/7832
        goto gain; // 7835
    }
    X=nzv16(0x4E0E); // 7837
    if (read8(0x0004)&0x10) goto gain; // 783A
    X=nzv16(0x4DF6); A=nzv8(read8(0x0006)); // 783E/7841
    (void)sub8(A,read8(0x4D99)); // 7843
    if (C) X=nzv16(0x4DDE); // 7846/7848
gain:
    X=u16(X+B); A=nzv8(read8(X)); // 784B/784C
    X=u16(SP+1); // 784E TSX
    call_resident(0xF550,0x7852); // 784F
    X=pull16(); // 7852 original input word, NOT entry X
    D=asld(D); if (C) D=nzv16(0xFFFF); // 7853/7854/7856
    PC=pull16(); transfer(PC); // 7859
}

/* Exact reviewed PC/byte anchors:
 * 7827  37  PSHB
 * 7828  36  PSHA
 * 7829  F6 02 CE  LDAB
 * 782C  C1 17  CMPB
 * 782E  23 07  BLS
 * 7830  C4 07  ANDB
 * 7832  CE 4E 26  LDX
 * 7835  20 14  BRA
 * 7837  CE 4E 0E  LDX
 * 783A  12 04 10 0D  BRSET
 * 783E  CE 4D F6  LDX
 * 7841  96 06  LDAA
 * 7843  B1 4D 99  CMPA
 * 7846  24 03  BCC
 * 7848  CE 4D DE  LDX
 * 784B  3A  ABX
 * 784C  A6 00  LDAA
 * 784E  30  TSX
 * 784F  BD F5 50  JSR
 * 7852  38  PULX
 * 7853  05  ASLD
 * 7854  24 03  BCC
 * 7856  CC FF FF  LDD
 * 7859  39  RTS
 */
