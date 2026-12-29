/* BMHM $31 — 74EA..7518;21 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/drivers/reference_prefix.c
 * Finding: Factory admission is a JMP FC11, not a host return. Preserve TCNT stack pair, direct RPM word offset, OC1 wrap, two fresh strobe RMWs and latch inhibition. Legacy logical transactions agree under stable bindings.
 * Open scope: Physical device timing and bus behavior, caller/stack aliases and interrupt histories, independent full fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLD: N/Z from result, C=old bit15, V=N xor C.
 * LSRB: N=0, Z from result, C=old bit0, V=N xor C.
 * Transfer denotes nonreturning control transfer at this module boundary.
 * Not a compilable firmware translation.
 */
machine_state reference_prefix_74EA() {
    if (read8(0x0044)&1) transfer(0xFC11); // 74EA/74EE
    D=nzv16(read16(0x300E)); push8(B); push8(A); // 74F1..74F5
    B=nzv8(read8(0x0062)); B=lsrb(B); B=nzv8(B&0xFE); // 74F6..74F9
    X=nzv16(0x465D); X=u16(X+B); // 74FB/74FE
    A=pull8(); B=pull8(); // 74FF/7500
    D=add16(D,read16(X)); write16(0x3016,nzv16(D)); // 7501/7503
    X=nzv16(0x3062); // 7506
    write8(X,nzv8(read8(X)&0xBF)); // 7509
    write8(X,nzv8(read8(X)|0x40)); // 750C
    if (!(read8(0x0044)&0x10)) write8(0x0050,nzv8(read8(0x0050)|0x20)); // 750F/7513
    B=nzv8(0xFF); write8(0x306F,nzv8(B)); // 7516/7518
    transfer(0x751B);
}

/* Exact reviewed PC/byte anchors:
 * 74EA  13 44 01 03  BRCLR
 * 74EE  7E FC 11  JMP
 * 74F1  FC 30 0E  LDD
 * 74F4  37  PSHB
 * 74F5  36  PSHA
 * 74F6  D6 62  LDAB
 * 74F8  54  LSRB
 * 74F9  C4 FE  ANDB
 * 74FB  CE 46 5D  LDX
 * 74FE  3A  ABX
 * 74FF  32  PULA
 * 7500  33  PULB
 * 7501  E3 00  ADDD
 * 7503  FD 30 16  STD
 * 7506  CE 30 62  LDX
 * 7509  1D 00 40  BCLR
 * 750C  1C 00 40  BSET
 * 750F  12 44 10 03  BRSET
 * 7513  14 50 20  BSET
 * 7516  C6 FF  LDAB
 * 7518  F7 30 6F  STAB
 */
