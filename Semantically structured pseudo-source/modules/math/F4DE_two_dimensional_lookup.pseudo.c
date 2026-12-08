/* BMHM $31 — F4DE..F54F;75 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/math/lookup2d.c
 * Finding: Legacy scalar agrees for stable tables: subtract and clamp both coordinates, multiply row index by stride but use only low byte, interpolate second row first, first row next, then interpolate rows. Factory reads header stride twice (F4FD/F503), preserves B/X/Y on stack and rereads first knots. Stack temporary at Y+1 supplies the first-row result for the final blend; no host bounds checks.
 * Open scope: dynamic ROM replay of ordered bus, stack/CCR and changing header reads; caller-specific bounds and interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state lookup2d_F4DE()
{
    push16(Y); push8(B); push16(X); // F4DE..F4E1
    A=sub8(A,read8(X)); if(C) A=clear8(); // F4E2..F4E6
    B=sub8(B,read8(u16(X+1))); if(C) B=clear8(); // F4E7..F4EB
    push16(X); Y=pull16(); push8(A); // F4EC..F4EF
    A=nzv8(0x10); D=u16(A*B); C=bit(D,7); // F4F0/F4F2
    push8(B); B=nzv8(A); X=u16(X+B); // F4F3..F4F5
    A=pull8(); B=pull8(); push8(A); // F4F6..F4F8
    A=nzv8(0x10); D=u16(A*B); C=bit(D,7); push8(B); // F4F9..F4FC
    B=nzv8(read8(u16(Y+2))); D=u16(A*B); C=bit(D,7); // F4FD/F500
    X=u16(X+B); push16(X); // F501/F502: B only, row product wraps
    B=nzv8(read8(u16(Y+2))); X=u16(X+B); Y=u16(SP+1); // F503..F507
    D=nzv16(read16(u16(X+3))); A=sub8(A,B); // F509/F50B
    B=nzv8(read8(u16(Y+3))); // F50C: column fraction
    if(C) { // F50F
        A=neg8(A); D=u16(A*B); C=bit(D,7);
        A=add8(A,read8(u16(X+3)),C); // F511..F513; F515 BRA
    } else {
        D=u16(A*B); C=bit(D,7); A=add8(A,0,C);
        A=neg8(A); A=add8(A,read8(u16(X+3)),0); // F517..F51B
    }
    X=pull16(); push8(A); // F51D/F51E: save second-row result at Y+1
    D=nzv16(read16(u16(X+3))); A=sub8(A,B);
    B=nzv8(read8(u16(Y+3))); // F51F..F522
    if(C) { // F525
        A=neg8(A); D=u16(A*B); C=bit(D,7);
        A=add8(A,read8(u16(X+3)),C); // F527..F529; F52B BRA
    } else {
        D=u16(A*B); C=bit(D,7); A=add8(A,0,C);
        A=neg8(A); A=add8(A,read8(u16(X+3)),0); // F52D..F531
    }
    B=pull8(); push8(A); A=sub8(A,B); // F533..F535: first minus second
    B=nzv8(read8(u16(Y+2))); // F536: saved row fraction
    if(C) { // F539
        A=neg8(A); D=u16(A*B); C=bit(D,7);
        A=add8(A,read8(u16(Y+1)),C); // F53B..F53D; F540 BRA
    } else {
        D=u16(A*B); C=bit(D,7); A=add8(A,0,C);
        A=neg8(A); A=add8(A,read8(u16(Y+1)),0); // F542..F546
    }
    SP=u16(SP+1); X=pull16(); X=pull16(); // F549..F54B; discard fractions, restore X
    B=pull8(); Y=pull16(); PC=pull16(); transfer(PC); // F54C..F54F
}
// Stable-table result: offsets at X+0/+1, stride X+2, knots X+3.
// first=u8((row>>4)*stride)+(column>>4); second=first+stride.
// Interpolate second row, then first, then first toward second.
// Round each step separately; no single weighted bilinear rounding.

/* Exact reviewed PC/byte anchors:
 * F4DE  18 3C  PSHY
 * F4E0  37  PSHB
 * F4E1  3C  PSHX
 * F4E2  A0 00  SUBA
 * F4E4  24 01  BCC
 * F4E6  4F  CLRA
 * F4E7  E0 01  SUBB
 * F4E9  24 01  BCC
 * F4EB  5F  CLRB
 * F4EC  3C  PSHX
 * F4ED  18 38  PULY
 * F4EF  36  PSHA
 * F4F0  86 10  LDAA
 * F4F2  3D  MUL
 * F4F3  37  PSHB
 * F4F4  16  TAB
 * F4F5  3A  ABX
 * F4F6  32  PULA
 * F4F7  33  PULB
 * F4F8  36  PSHA
 * F4F9  86 10  LDAA
 * F4FB  3D  MUL
 * F4FC  37  PSHB
 * F4FD  18 E6 02  LDAB
 * F500  3D  MUL
 * F501  3A  ABX
 * F502  3C  PSHX
 * F503  18 E6 02  LDAB
 * F506  3A  ABX
 * F507  18 30  TSY
 * F509  EC 03  LDD
 * F50B  10  SBA
 * F50C  18 E6 03  LDAB
 * F50F  24 06  BCC
 * F511  40  NEGA
 * F512  3D  MUL
 * F513  A9 03  ADCA
 * F515  20 06  BRA
 * F517  3D  MUL
 * F518  89 00  ADCA
 * F51A  40  NEGA
 * F51B  AB 03  ADDA
 * F51D  38  PULX
 * F51E  36  PSHA
 * F51F  EC 03  LDD
 * F521  10  SBA
 * F522  18 E6 03  LDAB
 * F525  24 06  BCC
 * F527  40  NEGA
 * F528  3D  MUL
 * F529  A9 03  ADCA
 * F52B  20 06  BRA
 * F52D  3D  MUL
 * F52E  89 00  ADCA
 * F530  40  NEGA
 * F531  AB 03  ADDA
 * F533  33  PULB
 * F534  36  PSHA
 * F535  10  SBA
 * F536  18 E6 02  LDAB
 * F539  24 07  BCC
 * F53B  40  NEGA
 * F53C  3D  MUL
 * F53D  18 A9 01  ADCA
 * F540  20 07  BRA
 * F542  3D  MUL
 * F543  89 00  ADCA
 * F545  40  NEGA
 * F546  18 AB 01  ADDA
 * F549  31  INS
 * F54A  38  PULX
 * F54B  38  PULX
 * F54C  33  PULB
 * F54D  18 38  PULY
 * F54F  39  RTS
 */
