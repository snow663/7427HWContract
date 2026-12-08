/* BMHM $31. Sample the signature on every admission. The compare leaves
 * the signature in X and its flags live at the branch and external entry.
 */
machine_state connection_probe_F5DC() {
LF5DC: X = nzv16(read16(0x1800));
LF5DF: (void)sub16(X, 0x7E18);
LF5E2: if (!Z) goto LF5E7;
LF5E4: call_external(0x180C, 0xF5E7); /* Native frame. Return and effects depend on supplied code. */
LF5E7: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F5DC  FE 18 00  LDX
 * F5DF  8C 7E 18  CPX
 * F5E2  26 03  BNE
 * F5E4  BD 18 0C  JSR
 * F5E7  39  RTS
 */
