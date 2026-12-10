/* BMHM $31 — $E306–$E30A.
 * Test live phase bit 4 after the byte and word publications. Preserve the native RTS.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slow_fuel_phase_E306() {
LE306: if ((read8(0x0002) & 0x10) == 0) transfer(0xE30B);
LE30A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E306  13 02 10 01  BRCLR
 * E30A  39  RTS
 */
