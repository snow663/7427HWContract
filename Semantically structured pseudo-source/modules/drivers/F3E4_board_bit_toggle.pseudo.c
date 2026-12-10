/* BMHM $31 — the gated board-bit toggle. Physical pin role is unresolved. */
machine_state board_bit_toggle_F3E4() {
LF3E4: A=nzv8(read8(0x3066));
LF3E7: A=nzv8(A ^ 0x80);
LF3E9: write8(0x3066,nzv8(A));
LF3EC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F3E4  B6 30 66  LDAA
 * F3E7  88 80  EORA
 * F3E9  B7 30 66  STAA
 * F3EC  39  RTS
 */
