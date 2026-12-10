/* BMHM $31 — $E654–$E663.
 * Scan mask $E720 and set or clear $0098.4.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_654_E654() {
LE654: X=nzv16(0xE71F);
LE657: call_resident(0xE6BC,0xE65A);
LE65A: if (!Z) goto LE660;
LE65C: write8(0x0098,nzv8(read8(0x0098) & 0xEF));
LE65F: PC=pull16(); transfer(PC);
LE660: write8(0x0098,nzv8(read8(0x0098) | 0x10));
LE663: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E654  CE E7 1F  LDX
 * E657  BD E6 BC  JSR
 * E65A  26 04  BNE
 * E65C  15 98 10  BCLR
 * E65F  39  RTS
 * E660  14 98 10  BSET
 * E663  39  RTS
 */
