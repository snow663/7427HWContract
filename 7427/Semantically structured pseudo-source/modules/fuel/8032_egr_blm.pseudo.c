/* BMHM $31 — $8032–$8055.
 * Subtract the EGR term before qualifying the learned correction.
 * The $80EE call supplies the doubled BLM application.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state egr_blm_8032() {
L8032: D=nzv16(read16(0x01B2));
L8035: D=add16(D,0x0080);
L8038: X=nzv16(0x024E);
L803B: call_resident(0xF550,0x803E);
L803E: D=lsrd(D);
L803F: D=lsrd(D);
L8040: write16(0x0252,nzv16(D));
L8043: D=nzv16(read16(0x024E));
L8046: D=sub16(D,read16(0x0252));
L8049: write16(0x024E,nzv16(D));
L804C: A=nzv8(read8(0x0248));
L804F: if (N) goto L8055;
L8051: if ((read8(0x003D) & 0x20) == 0x20) transfer(0x8058);
L8055: call_resident(0x80EE,0x8058);
    transfer(0x8058); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8032  FC 01 B2  LDD
 * 8035  C3 00 80  ADDD
 * 8038  CE 02 4E  LDX
 * 803B  BD F5 50  JSR
 * 803E  04  LSRD
 * 803F  04  LSRD
 * 8040  FD 02 52  STD
 * 8043  FC 02 4E  LDD
 * 8046  B3 02 52  SUBD
 * 8049  FD 02 4E  STD
 * 804C  B6 02 48  LDAA
 * 804F  2B 04  BMI
 * 8051  12 3D 20 03  BRSET
 * 8055  BD 80 EE  JSR
 */
