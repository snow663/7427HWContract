/* BMHM $31 — $CDF7–$CE0F.
 * Apply inhibit first, then running duty or stopped diagnostic force. Publish the complete F0 command word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state egr_output_CDF7() {
LCDF7: B=clear8();
LCDF8: if ((read8(0x0051) & 0x10) == 0x10) goto LCE0A;
LCDFC: if ((read8(0x004F) & 0x80) == 0x80) goto LCE07;
LCE00: if ((read8(0x0071) & 0x80) == 0) goto LCE0A;
LCE04: B=dec8(B);
LCE05: goto LCE0A;
LCE07: B=nzv8(read8(0x01AF));
LCE0A: A=nzv8(0xF0);
LCE0C: write16(0x3FD8,nzv16(D));
LCE0F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CDF7  5F  CLRB
 * CDF8  12 51 10 0E  BRSET
 * CDFC  12 4F 80 07  BRSET
 * CE00  13 71 80 06  BRCLR
 * CE04  5A  DECB
 * CE05  20 03  BRA
 * CE07  F6 01 AF  LDAB
 * CE0A  86 F0  LDAA
 * CE0C  FD 3F D8  STD
 * CE0F  39  RTS
 */
