/* BMHM $31 — F4BD..F4DD;25 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/math/lookup16.c;pseudo-source/src/math/lookup_capped.c
 * Finding: Legacy scalar interpolation matches stable unsigned knots. Factory F4BD subtracts B offset with underflow clamp then falls into F4C1; F4C1 preserves incoming B/X using stack, reads both adjacent knots as one word and rereads first knot after rounded product. A returns interpolated value with live CCR. F499/F49A cap wrapper remains separate.
 * Open scope: ordered bus/read replay for changing knots, live stack/CCR proof, other caller entries and interrupt histories; F499/F49A not migrated
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state offset_lookup16_F4BD()
{
    A=sub8(A,B); // F4BD SBA
    if (C) A=clear8(); // F4BE/F4C0
L_F4C1: // direct entry bypasses offset handling
    push16(X); push8(B); // F4C1/F4C2
    B=nzv8(0x10); D=u16(A*B); C=bit(D,7); // F4C3/F4C5
    push8(B); B=nzv8(A); X=u16(X+B); // F4C6..F4C8
    D=nzv16(read16(X)); A=sub8(A,B); B=pull8(); // F4C9..F4CC
    if (C) { // F4CD ascending slope
        A=neg8(A); D=u16(A*B); C=bit(D,7); // F4CF/F4D0
        A=add8(A,read8(X),C); // F4D1
        // F4D3 BRA F4DB
    } else {
        D=u16(A*B); C=bit(D,7); // F4D5
        A=add8(A,0,C); A=neg8(A); // F4D6/F4D8
        A=add8(A,read8(X),0); // F4D9
    }
    B=pull8(); X=pull16(); // F4DB/F4DC
    PC=pull16(); transfer(PC); // F4DD
}
// Stable-knot scalar view: offset entry clamps input-offset at 0.
// Direct entry coordinate q: first=knots[q>>4], second=knots[(q>>4)+1].
// step=(abs(first-second)*(u8(q<<4))+128)>>8.
// A=first +/- step. This is not a replacement for literal bus/stack effects.

/* Exact reviewed PC/byte anchors:
 * F4BD  10  SBA
 * F4BE  24 01  BCC
 * F4C0  4F  CLRA
 * F4C1  3C  PSHX
 * F4C2  37  PSHB
 * F4C3  C6 10  LDAB
 * F4C5  3D  MUL
 * F4C6  37  PSHB
 * F4C7  16  TAB
 * F4C8  3A  ABX
 * F4C9  EC 00  LDD
 * F4CB  10  SBA
 * F4CC  33  PULB
 * F4CD  24 06  BCC
 * F4CF  40  NEGA
 * F4D0  3D  MUL
 * F4D1  A9 00  ADCA
 * F4D3  20 06  BRA
 * F4D5  3D  MUL
 * F4D6  89 00  ADCA
 * F4D8  40  NEGA
 * F4D9  AB 00  ADDA
 * F4DB  33  PULB
 * F4DC  38  PULX
 * F4DD  39  RTS
 */
