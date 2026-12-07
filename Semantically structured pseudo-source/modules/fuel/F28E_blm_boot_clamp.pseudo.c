/* BMHM $31 — F28E..F2A9;13 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/fuel/blm_boot_clamp.c
 * Finding: Boot maximum/minimum are loaded once from 48FD/48FE. Each cell is reread for lower-bound test after optional upper write; two independent comparisons, not else-if or normalized bounds. Legacy algorithm agrees for stable owner storage; raw reads/registers explicit.
 * Open scope: RAM owner binding, invalid calibration policy outside factory semantics, interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state blm_boot_clamp_F28E()
{
    A=nzv8(read8(0x48FD)); B=nzv8(read8(0x48FE)); X=nzv16(0x02B3); // F28E..F294
    do {
        (void)sub8(A,read8(X)); if (C) write8(X,nzv8(A)); // F297/F299/F29B
        (void)sub8(B,read8(X)); if (!C&&!Z) write8(X,nzv8(B)); // F29D/F29F/F2A1
        X=inc16_z(X); (void)sub16(X,0x02C7); // F2A3/F2A4
    } while (C||Z); // F2A7
    PC=pull16(); transfer(PC); // F2A9
}

/* Exact reviewed PC/byte anchors:
 * F28E  B6 48 FD  LDAA
 * F291  F6 48 FE  LDAB
 * F294  CE 02 B3  LDX
 * F297  A1 00  CMPA
 * F299  24 02  BCC
 * F29B  A7 00  STAA
 * F29D  E1 00  CMPB
 * F29F  23 02  BLS
 * F2A1  E7 00  STAB
 * F2A3  08  INX
 * F2A4  8C 02 C7  CPX
 * F2A7  23 EE  BLS
 * F2A9  39  RTS
 */
