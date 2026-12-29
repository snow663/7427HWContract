/* BMHM $31 — $D969–$D97F.
 * Use signed centered BARO and the post-add sign gate before the literal wrapped doubling.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_baro_factor_D969() {
LD969: A=nzv8(read8(0x00AC));
LD96B: A=sub8(A,0x80);
LD96D: B=nzv8(read8(X));
LD96F: D=u16(A*B); C=bit(D,7);
LD970: test8(read8(0x00AC));
LD973: if (N) goto LD977;
LD975: A=sub8(A,read8(X));
LD977: A=add8(A,0x40);
LD979: if (!Z && N == V) goto LD97E;
LD97B: D=nzv16(0x0000);
LD97E: D=asld(D);
LD97F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D969  96 AC  LDAA
 * D96B  80 80  SUBA
 * D96D  E6 00  LDAB
 * D96F  3D  MUL
 * D970  7D 00 AC  TST
 * D973  2B 02  BMI
 * D975  A0 00  SUBA
 * D977  8B 40  ADDA
 * D979  2E 03  BGT
 * D97B  CC 00 00  LDD
 * D97E  05  ASLD
 * D97F  39  RTS
 */
