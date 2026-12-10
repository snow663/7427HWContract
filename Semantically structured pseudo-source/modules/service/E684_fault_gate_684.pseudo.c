/* BMHM $31 — $E684–$E69B.
 * Live $001D.7 sets the result directly. Otherwise $0087.1 controls whether to scan $E74D.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_684_E684() {
LE684: if ((read8(0x001D) & 0x80) == 0x80) goto LE698;
LE688: if ((read8(0x0087) & 0x02) == 0) goto LE694;
LE68C: X=nzv16(0xE74C);
LE68F: call_resident(0xE6BC,0xE692);
LE692: if (!Z) goto LE698;
LE694: write8(0x0098,nzv8(read8(0x0098) & 0x7F));
LE697: PC=pull16(); transfer(PC);
LE698: write8(0x0098,nzv8(read8(0x0098) | 0x80));
LE69B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E684  12 1D 80 10  BRSET
 * E688  13 87 02 08  BRCLR
 * E68C  CE E7 4C  LDX
 * E68F  BD E6 BC  JSR
 * E692  26 04  BNE
 * E694  15 98 80  BCLR
 * E697  39  RTS
 * E698  14 98 80  BSET
 * E69B  39  RTS
 */
