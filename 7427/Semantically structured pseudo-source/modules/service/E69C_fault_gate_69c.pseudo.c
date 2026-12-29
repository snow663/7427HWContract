/* BMHM $31 — $E69C–$E6AB.
 * Scan mask $E73B and set or clear $0099.0.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_69c_E69C() {
LE69C: X=nzv16(0xE73A);
LE69F: call_resident(0xE6BC,0xE6A2);
LE6A2: if (!Z) goto LE6A8;
LE6A4: write8(0x0099,nzv8(read8(0x0099) & 0xFE));
LE6A7: PC=pull16(); transfer(PC);
LE6A8: write8(0x0099,nzv8(read8(0x0099) | 0x01));
LE6AB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E69C  CE E7 3A  LDX
 * E69F  BD E6 BC  JSR
 * E6A2  26 04  BNE
 * E6A4  15 99 01  BCLR
 * E6A7  39  RTS
 * E6A8  14 99 01  BSET
 * E6AB  39  RTS
 */
