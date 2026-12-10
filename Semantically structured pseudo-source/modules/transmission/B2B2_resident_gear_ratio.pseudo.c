/* BMHM $31 — $B2B2–$B2C8.
 * Read the reverse ratio first. Forward gear uses the wrapped doubled index, forced to one before doubling on range fault.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_gear_ratio_B2B2() {
LB2B2: X=nzv16(read16(0x5B43));
LB2B5: if ((read8(0x00A2) & 0x20) == 0x20) goto LB2C8;
LB2B9: X=nzv16(0x5B49);
LB2BC: B=nzv8(read8(0x00D9));
LB2BE: if ((read8(0x0098) & 0x04) == 0) goto LB2C4;
LB2C2: B=nzv8(0x01);
LB2C4: B=asl8(B);
LB2C5: X=u16(X+B);
LB2C6: X=nzv16(read16(X));
LB2C8: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B2B2  FE 5B 43  LDX
 * B2B5  12 A2 20 0F  BRSET
 * B2B9  CE 5B 49  LDX
 * B2BC  D6 D9  LDAB
 * B2BE  13 98 04 02  BRCLR
 * B2C2  C6 01  LDAB
 * B2C4  58  ASLB
 * B2C5  3A  ABX
 * B2C6  EE 00  LDX
 * B2C8  39  RTS
 */
