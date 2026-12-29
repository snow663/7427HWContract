/* BMHM $31 — F420..F458 plus F479..F498;51 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/math/lag16.c;pseudo-source/src/transmission/resident_lag_f420.c
 * Finding: F436 uses unsigned borrow; F420 uses signed N xor V. Both save X on stack and share F447 tail. F479 operates directly on caller-supplied X storage, publishing intermediate word before final result in D. Gain read twice on nonnegative path and three times on negative path. Legacy scalar agrees for stable coefficients; preserve distinct entry ABI and actual intermediate write.
 * Open scope: dynamic ordered bus and stack/CCR replay, changing coefficient or aliased stack storage, F479 caller joins and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state word_lag_F420()
{
    push16(X); X=u16(SP+1); D=sub16(D,read16(X)); push8(B); // F420..F424
    if(N!=V) { // F425 BLT
        B=nzv8(read8(Y)); D=u16(A*B); C=bit(D,7);
        A=sub8(A,read8(Y)); // F42D..F431
    } else { B=nzv8(read8(Y)); D=u16(A*B); C=bit(D,7); } // F427/F42A
    transfer(0xF447); // F42B/F434
}
machine_state word_lag_F436()
{
    push16(X); X=u16(SP+1); D=sub16(D,read16(X)); push8(B); // F436..F43A
    B=nzv8(read8(Y)); // F43B
    if(C) { D=u16(A*B); C=bit(D,7); A=sub8(A,read8(Y)); } // F43E/F443/F444
    else { D=u16(A*B); C=bit(D,7); } // F440/F441
L_F447:
    D=add16(D,read16(X)); write16(X,nzv16(D)); // F447/F449
    A=pull8(); B=nzv8(read8(Y)); D=u16(A*B); C=bit(D,7); // F44B..F44F
    A=add8(A,read8(u16(X+1)),C); B=nzv8(A); // F450/F452
    A=nzv8(read8(X)); A=add8(A,0,C); // F453/F455
    X=pull16(); PC=pull16(); transfer(PC); // F457/F458
}
machine_state word_lag_F479()
{
    D=sub16(D,read16(X)); push8(B); B=nzv8(read8(Y)); // F479..F47C
    if(C) { D=u16(A*B); C=bit(D,7); A=sub8(A,read8(Y)); } // F47F/F484/F485
    else { D=u16(A*B); C=bit(D,7); } // F481/F482
    D=add16(D,read16(X)); write16(X,nzv16(D)); // F488/F48A
    A=pull8(); B=nzv8(read8(Y)); D=u16(A*B); C=bit(D,7); // F48C..F490
    A=add8(A,read8(u16(X+1)),C); B=nzv8(A);
    A=nzv8(read8(X)); A=add8(A,0,C); // F491..F496
    PC=pull16(); transfer(PC); // F498
}
// Stable gain g: delta=u16(target-old), hi=(delta>>8)-256*negative.
// negative is unsigned target<old for F436/F479, signed comparison for F420.
// partial=u16(old+hi*g); result=u16(partial+((delta_low*g+128)>>8)).
// F479 writes partial to caller memory; the full result returns in D.

/* Exact reviewed PC/byte anchors:
 * F420  3C  PSHX
 * F421  30  TSX
 * F422  A3 00  SUBD
 * F424  37  PSHB
 * F425  2D 06  BLT
 * F427  18 E6 00  LDAB
 * F42A  3D  MUL
 * F42B  20 1A  BRA
 * F42D  18 E6 00  LDAB
 * F430  3D  MUL
 * F431  18 A0 00  SUBA
 * F434  20 11  BRA
 * F436  3C  PSHX
 * F437  30  TSX
 * F438  A3 00  SUBD
 * F43A  37  PSHB
 * F43B  18 E6 00  LDAB
 * F43E  25 03  BCS
 * F440  3D  MUL
 * F441  20 04  BRA
 * F443  3D  MUL
 * F444  18 A0 00  SUBA
 * F447  E3 00  ADDD
 * F449  ED 00  STD
 * F44B  32  PULA
 * F44C  18 E6 00  LDAB
 * F44F  3D  MUL
 * F450  A9 01  ADCA
 * F452  16  TAB
 * F453  A6 00  LDAA
 * F455  89 00  ADCA
 * F457  38  PULX
 * F458  39  RTS
 * F479  A3 00  SUBD
 * F47B  37  PSHB
 * F47C  18 E6 00  LDAB
 * F47F  25 03  BCS
 * F481  3D  MUL
 * F482  20 04  BRA
 * F484  3D  MUL
 * F485  18 A0 00  SUBA
 * F488  E3 00  ADDD
 * F48A  ED 00  STD
 * F48C  32  PULA
 * F48D  18 E6 00  LDAB
 * F490  3D  MUL
 * F491  A9 01  ADCA
 * F493  16  TAB
 * F494  A6 00  LDAA
 * F496  89 00  ADCA
 * F498  39  RTS
 */
