/* BMHM $31 — $B56B–$B586.
 * Bypass when either option bit is set. Otherwise run six resident calls and return to the scheduler.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_pressure_group_B56B() {
LB56B: X=nzv16(0x400F);
LB56E: if ((read8(X) & 0xC0) == 0) goto LB574;
LB572: goto LB586;
LB574: call_resident(0xB587,0xB577);
LB577: call_resident(0xBE5C,0xB57A);
LB57A: call_resident(0xBA38,0xB57D);
LB57D: call_resident(0xBF62,0xB580);
LB580: call_resident(0xBEBC,0xB583);
LB583: call_resident(0xC00B,0xB586);
LB586: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B56B  CE 40 0F  LDX
 * B56E  1F 00 C0 02  BRCLR
 * B572  20 12  BRA
 * B574  BD B5 87  JSR
 * B577  BD BE 5C  JSR
 * B57A  BD BA 38  JSR
 * B57D  BD BF 62  JSR
 * B580  BD BE BC  JSR
 * B583  BD C0 0B  JSR
 * B586  39  RTS
 */
