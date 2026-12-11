/* BMHM $31 — $F9B6–$F9BC.
 * At the checksum position take the accepted path only with the accumulated checksum byte equal to zero.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_checksum_F9B6() {
LF9B6: transfer(0xFA4D);
LF9B9: B=nzv8(read8(0x0361));
LF9BC: if (!Z) goto LF9B6;
    transfer(0xF9BE); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F9B6  7E FA 4D  JMP
 * F9B9  F6 03 61  LDAB
 * F9BC  26 F8  BNE
 */
