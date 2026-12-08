/* BMHM $31 — A581..A59A;11 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_fuel_admit.c
 * Finding: Fuel qualifier samples its own 3FC0 word and 4135 limit, increments byte 0211 with wrap, and sets 004F.4 at threshold 4143. Counter reset and literal RTS retained; no dependence on spark threshold or cached common period.
 * Open scope: Joined runtime histories of the new representation, all live alias/interrupt permutations, physical acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; COM sets NZ, V=0, C=1; SBCA subtracts operand+incoming C, sets NZVC.
 * compare leaves operand unchanged. FDIV follows existing machine-state contract.
 * Not compilable firmware.
 */
machine_state fuel_qualify_A581() {
    D=nzv16(read16(0x3FC0)); (void)sub16(D,read16(0x4135)); // A581/A584
    if (!C) goto reset_count; // A588
    A=nzv8(read8(0x0211)); A=inc8(A); (void)sub8(A,read8(0x4143)); // A58A..A58E
    if (C) goto publish; // A591
    write8(0x004F,nzv8(read8(0x004F)|0x10)); // A593
reset_count:
    A=clear8(); // A596
publish:
    write8(0x0211,nzv8(A)); PC=pull16(); transfer(PC); // A597/A59A
}

/* Exact reviewed PC/byte anchors:
 * A581  FC 3F C0  LDD
 * A584  1A B3 41 35  CPD
 * A588  24 0C  BCC
 * A58A  B6 02 11  LDAA
 * A58D  4C  INCA
 * A58E  B1 41 43  CMPA
 * A591  25 04  BCS
 * A593  14 4F 10  BSET
 * A596  4F  CLRA
 * A597  B7 02 11  STAA
 * A59A  39  RTS
 */
