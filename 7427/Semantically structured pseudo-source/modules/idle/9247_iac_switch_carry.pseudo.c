/* BMHM $31 — $9247–$924F.
 * Return carry set for a clear bit 7 in the sampled board-input shadow. Preserve the other flags.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_switch_carry_9247() {
L9247: if ((read8(0x004D) & 0x80) == 0x80) goto L924E;
L924B: C=1;
L924C: goto L924F;
L924E: C=0;
L924F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9247  12 4D 80 03  BRSET
 * 924B  0D  SEC
 * 924C  20 01  BRA
 * 924E  0C  CLC
 * 924F  39  RTS
 */
