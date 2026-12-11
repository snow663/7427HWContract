/* BMHM $31 — $CDE2–$CDF6.
 * Test the live option and publish the nonelectronic TCC command word from the live request.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_nonelectronic_output_CDE2() {
LCDE2: X=nzv16(0x400F);
LCDE5: if ((read8(X) & 0x40) == 0) goto LCDF6;
LCDE9: D=nzv16(0x7FFF);
LCDEC: if ((read8(0x0089) & 0x20) == 0x20) goto LCDF3;
LCDF0: D=nzv16(0x7F00);
LCDF3: write16(0x306A,nzv16(D));
LCDF6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CDE2  CE 40 0F  LDX
 * CDE5  1F 00 40 0D  BRCLR
 * CDE9  CC 7F FF  LDD
 * CDEC  12 89 20 03  BRSET
 * CDF0  CC 7F 00  LDD
 * CDF3  FD 30 6A  STD
 * CDF6  39  RTS
 */
