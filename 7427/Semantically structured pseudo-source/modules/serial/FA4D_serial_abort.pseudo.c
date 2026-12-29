/* BMHM $31 — $FA4D–$FA5A.
 * Reset the descriptor and count/checksum words. Keep prior buffer writes, session bits, and accepted ID.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_abort_FA4D() {
LFA4D: A=clear8();
LFA4E: B=clear8();
LFA4F: write16(0x0362,nzv16(D));
LFA52: write16(0x0360,nzv16(D));
LFA55: A=nzv8(0x26);
LFA57: write8(0x302D,nzv8(A));
LFA5A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * FA4D  4F  CLRA
 * FA4E  5F  CLRB
 * FA4F  FD 03 62  STD
 * FA52  FD 03 60  STD
 * FA55  86 26  LDAA
 * FA57  B7 30 2D  STAA
 * FA5A  39  RTS
 */
