/* BMHM $31 — $F8E6–$F8F2.
 * Write the data register before rereading checksum and updating count.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_send_F8E6() {
LF8E6: write8(0x302F,nzv8(A));
LF8E9: A=add8(A,read8(0x0361));
LF8EC: write8(0x0361,nzv8(A));
LF8EF: write8(0x0360,inc8(read8(0x0360)));
LF8F2: transfer(0xF90A);
}

/* Exact reviewed PC/byte anchors:
 * F8E6  B7 30 2F  STAA
 * F8E9  BB 03 61  ADDA
 * F8EC  B7 03 61  STAA
 * F8EF  7C 03 60  INC
 * F8F2  20 16  BRA
 */
