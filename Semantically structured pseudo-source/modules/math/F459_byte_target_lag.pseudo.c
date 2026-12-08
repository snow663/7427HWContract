/* BMHM $31 — F459..F478;24 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/math/lag8.c
 * Finding: Byte target in A, gain B, old word X. Preserve signed high-byte delta product, negated gain fractional product, special zero-gain branch, partial stack words, and final ADC carry. Stable scalar equals old+floor(((target*256-old)*gain+128)/256) modulo 65536. X restored; Y unchanged.
 * Open scope: dynamic stack/CCR/bus replay, caller aliasing and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state byte_target_lag_F459()
{
    push8(B); push16(X); X=u16(SP+1); // F459..F45B
    A=sub8(A,read8(X)); // F45C
    if(C) { D=u16(A*B); C=bit(D,7); A=sub8(A,read8(u16(X+2))); } // F45E/F463/F464
    else { D=u16(A*B); C=bit(D,7); } // F460/F461
    push8(A); push8(B); D=nzv16(read16(u16(X+1))); // F466..F468
    B=neg8(B); // F46A
    if(!Z) { D=u16(A*B); C=bit(D,7); A=add8(A,0,C); } // F46B..F46E
    B=pull8(); A=add8(A,B,0); B=nzv8(A); // F470..F472
    A=pull8(); A=add8(A,read8(X),C); // F473/F474
    X=pull16(); SP=u16(SP+1); PC=pull16(); transfer(PC); // F476..F478
}
// Gain zero takes the branch around MUL/ADCA, preserving old fractional byte.

/* Exact reviewed PC/byte anchors:
 * F459  37  PSHB
 * F45A  3C  PSHX
 * F45B  30  TSX
 * F45C  A0 00  SUBA
 * F45E  25 03  BCS
 * F460  3D  MUL
 * F461  20 03  BRA
 * F463  3D  MUL
 * F464  A0 02  SUBA
 * F466  36  PSHA
 * F467  37  PSHB
 * F468  EC 01  LDD
 * F46A  50  NEGB
 * F46B  27 03  BEQ
 * F46D  3D  MUL
 * F46E  89 00  ADCA
 * F470  33  PULB
 * F471  1B  ABA
 * F472  16  TAB
 * F473  32  PULA
 * F474  A9 00  ADCA
 * F476  38  PULX
 * F477  31  INS
 * F478  39  RTS
 */
