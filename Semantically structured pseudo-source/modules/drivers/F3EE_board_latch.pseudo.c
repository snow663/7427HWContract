/* BMHM $31 — masked board-control word update, $F3EE–$F3FF.
 * The actual delay leaf is the separately reviewed RTS at $F3ED.
 * Continue into $F400 on the original caller frame, with I still set.
 */
machine_state board_latch_F3EE() {
LF3EE: I=1;
LF3EF: D=nzv16(read16(0x3FFC));
LF3F2: call_resident(0xF3ED,0xF3F5);
LF3F5: B=nzv8(B | 0x08);
LF3F7: if (!(read8(0x0072) & 0x80)) goto LF3FD;
LF3FB: B=nzv8(B & 0xF7);
LF3FD: write16(0x3FFC,nzv16(D));
    transfer(0xF400); // Native fall-through; no instruction or stack push.
}

/* Exact reviewed PC/byte anchors:
 * F3EE  0F  SEI
 * F3EF  FC 3F FC  LDD
 * F3F2  BD F3 ED  JSR
 * F3F5  CA 08  ORAB
 * F3F7  13 72 80 02  BRCLR
 * F3FB  C4 F7  ANDB
 * F3FD  FD 3F FC  STD
 */
