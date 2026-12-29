/* BMHM $31 — $F76A–$F780.
 * Clear the active engine selector on session loss or cooldown after processing the clear edges.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state service_cleanup_F76A() {
LF76A: if ((read8(0x003B) & 0x10) == 0) goto LF780;
LF76E: if ((read8(0x0042) & 0x01) == 0) goto LF777;
LF772: D=nzv16(read16(0x036A));
LF775: if (Z) goto LF780;
LF777: write8(0x003B,nzv8(read8(0x003B) & 0xEF));
LF77A: clear_memory8(0x038E);
LF77D: write8(0x0044,nzv8(read8(0x0044) & 0xFB));
LF780: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F76A  13 3B 10 12  BRCLR
 * F76E  13 42 01 05  BRCLR
 * F772  FC 03 6A  LDD
 * F775  27 09  BEQ
 * F777  15 3B 10  BCLR
 * F77A  7F 03 8E  CLR
 * F77D  15 44 04  BCLR
 * F780  39  RTS
 */
