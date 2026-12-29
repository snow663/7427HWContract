/* BMHM $31 — $F5CF–$F5DB.
 * Sample the hook-enable latch, call supplied code if enabled and publish the marker after return.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_03_hook_F5CF() {
LF5CF: if ((read8(0x0086) & 0x40) == 0) goto LF5D6;
LF5D3: call_external(0x1806,0xF5D6);
LF5D6: A=nzv8(0xF7);
LF5D8: write8(0x0F00,nzv8(A));
LF5DB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F5CF  13 86 40 03  BRCLR
 * F5D3  BD 18 06  JSR
 * F5D6  86 F7  LDAA
 * F5D8  B7 0F 00  STAA
 * F5DB  39  RTS
 */
