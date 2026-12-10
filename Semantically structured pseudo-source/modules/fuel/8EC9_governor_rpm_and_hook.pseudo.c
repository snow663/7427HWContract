/* BMHM $31 — $8EC9–$8EE2.
 * Publish the RPM error first. Optional $1809 returns A and carry to the native branch.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_rpm_and_hook_8EC9() {
L8EC9: write8(0x0075,nzv8(read8(0x0075) & 0xFB));
L8ECC: A=nzv8(read8(0x50D8));
L8ECF: A=sub8(A,read8(0x028E));
L8ED2: if (!C) goto L8ED8;
L8ED4: A=neg8(A);
L8ED5: write8(0x0075,nzv8(read8(0x0075) | 0x04));
L8ED8: write8(0x0293,nzv8(A));
L8EDB: if ((read8(0x0086) & 0x40) == 0) transfer(0x8EE4);
L8EDF: call_external(0x1809,0x8EE2);
L8EE2: if (C) transfer(0x8EC5);
    transfer(0x8EE4); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8EC9  15 75 04  BCLR
 * 8ECC  B6 50 D8  LDAA
 * 8ECF  B0 02 8E  SUBA
 * 8ED2  24 04  BCC
 * 8ED4  40  NEGA
 * 8ED5  14 75 04  BSET
 * 8ED8  B7 02 93  STAA
 * 8EDB  13 86 40 05  BRCLR
 * 8EDF  BD 18 09  JSR
 * 8EE2  25 E1  BCS
 */
