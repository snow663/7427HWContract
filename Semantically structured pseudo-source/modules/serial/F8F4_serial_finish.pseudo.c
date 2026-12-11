/* BMHM $31 — $F8F4–$F90A.
 * Clear pending transmit state, read status and data, then enable transmit-complete service. Driver release is a later interrupt.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_finish_F8F4() {
LF8F4: A=clear8();
LF8F5: B=clear8();
LF8F6: write8(0x003B,nzv8(read8(0x003B) & 0x7F));
LF8F9: write16(0x0360,nzv16(D));
LF8FC: write16(0x0362,nzv16(D));
LF8FF: A=nzv8(read8(0x302E));
LF902: A=nzv8(read8(0x302F));
LF905: A=nzv8(0x40);
LF907: write8(0x302D,nzv8(A));
LF90A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F8F4  4F  CLRA
 * F8F5  5F  CLRB
 * F8F6  15 3B 80  BCLR
 * F8F9  FD 03 60  STD
 * F8FC  FD 03 62  STD
 * F8FF  B6 30 2E  LDAA
 * F902  B6 30 2F  LDAA
 * F905  86 40  LDAA
 * F907  B7 30 2D  STAA
 * F90A  39  RTS
 */
