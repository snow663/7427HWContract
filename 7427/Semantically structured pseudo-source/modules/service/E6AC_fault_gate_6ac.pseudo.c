/* BMHM $31 — $E6AC–$E6BB.
 * Scan mask $E744 and set or clear $0099.1.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_6ac_E6AC() {
LE6AC: X=nzv16(0xE743);
LE6AF: call_resident(0xE6BC,0xE6B2);
LE6B2: if (!Z) goto LE6B8;
LE6B4: write8(0x0099,nzv8(read8(0x0099) & 0xFD));
LE6B7: PC=pull16(); transfer(PC);
LE6B8: write8(0x0099,nzv8(read8(0x0099) | 0x02));
LE6BB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E6AC  CE E7 43  LDX
 * E6AF  BD E6 BC  JSR
 * E6B2  26 04  BNE
 * E6B4  15 99 02  BCLR
 * E6B7  39  RTS
 * E6B8  14 99 02  BSET
 * E6BB  39  RTS
 */
