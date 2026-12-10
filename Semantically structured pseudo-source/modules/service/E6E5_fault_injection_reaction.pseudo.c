/* BMHM $31 — $E6E5–$E6F4.
 * Scan mask $E756 and set or clear $0099.4 without changing the other producers in that byte.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_injection_reaction_E6E5() {
LE6E5: X=nzv16(0xE755);
LE6E8: call_resident(0xE6BC,0xE6EB);
LE6EB: if (!Z) goto LE6F1;
LE6ED: write8(0x0099,nzv8(read8(0x0099) & 0xEF));
LE6F0: PC=pull16(); transfer(PC);
LE6F1: write8(0x0099,nzv8(read8(0x0099) | 0x10));
LE6F4: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E6E5  CE E7 55  LDX
 * E6E8  BD E6 BC  JSR
 * E6EB  26 04  BNE
 * E6ED  15 99 10  BCLR
 * E6F0  39  RTS
 * E6F1  14 99 10  BSET
 * E6F4  39  RTS
 */
