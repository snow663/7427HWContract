/* BMHM $31 — $E664–$E673.
 * Scan mask $E729 and set or clear $0098.5.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_gate_664_E664() {
LE664: X=nzv16(0xE728);
LE667: call_resident(0xE6BC,0xE66A);
LE66A: if (!Z) goto LE670;
LE66C: write8(0x0098,nzv8(read8(0x0098) & 0xDF));
LE66F: PC=pull16(); transfer(PC);
LE670: write8(0x0098,nzv8(read8(0x0098) | 0x20));
LE673: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E664  CE E7 28  LDX
 * E667  BD E6 BC  JSR
 * E66A  26 04  BNE
 * E66C  15 98 20  BCLR
 * E66F  39  RTS
 * E670  14 98 20  BSET
 * E673  39  RTS
 */
