/* BMHM $31 — $D8F0–$D8FD.
 * Read the selected fault descriptor scalar or return literal zero after the carry-set exit.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_fault_threshold_D8F0() {
LD8F0: push8(B);
LD8F1: A=nzv8(read8(0x0080));
LD8F3: bsr_resident(0xD8FE,0xD8F5);
LD8F5: if (!C) goto LD8FA;
LD8F7: A=clear8();
LD8F8: goto LD8FC;
LD8FA: A=nzv8(read8(X));
LD8FC: B=pull8();
LD8FD: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D8F0  37  PSHB
 * D8F1  96 80  LDAA
 * D8F3  8D 09  BSR
 * D8F5  24 03  BCC
 * D8F7  4F  CLRA
 * D8F8  20 02  BRA
 * D8FA  A6 00  LDAA
 * D8FC  33  PULB
 * D8FD  39  RTS
 */
