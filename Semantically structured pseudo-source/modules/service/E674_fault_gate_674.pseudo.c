/* BMHM $31 — $E674–$E683.
 * Scan mask $E732 and set or clear $0098.6.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_674_E674() {
LE674: X=nzv16(0xE731);
LE677: call_resident(0xE6BC,0xE67A);
LE67A: if (!Z) goto LE680;
LE67C: write8(0x0098,nzv8(read8(0x0098) & 0xBF));
LE67F: PC=pull16(); transfer(PC);
LE680: write8(0x0098,nzv8(read8(0x0098) | 0x40));
LE683: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E674  CE E7 31  LDX
 * E677  BD E6 BC  JSR
 * E67A  26 04  BNE
 * E67C  15 98 40  BCLR
 * E67F  39  RTS
 * E680  14 98 40  BSET
 * E683  39  RTS
 */
