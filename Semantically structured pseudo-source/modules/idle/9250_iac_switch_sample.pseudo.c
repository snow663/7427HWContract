/* BMHM $31 — 9250..925D;9 rooted starts.
 * Sample PORTD.2 once. PSHA/PULA preserve A across the read, PULA preserves BITA flags for BEQ, and SEC/CLC returns the switch in carry. B retains the threshold selected by the caller.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_switch_sample_9250() {
L9250: push8(A);
L9251: A = nzv8(read8(0x3008));
L9254: (void)nzv8(A & 0x04);
L9256: A = pull8();
L9257: if (Z) goto L925C;
L9259: C = 1;
L925A: goto L925D;
L925C: C = 0;
L925D: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9250  36  PSHA
 * 9251  B6 30 08  LDAA
 * 9254  85 04  BITA
 * 9256  32  PULA
 * 9257  27 03  BEQ
 * 9259  0D  SEC
 * 925A  20 01  BRA
 * 925C  0C  CLC
 * 925D  39  RTS
 */
