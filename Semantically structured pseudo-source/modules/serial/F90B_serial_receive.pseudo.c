/* BMHM $31 — $F90B–$F925.
 * Capture status and data in order, clear receive age, and add only an admitted byte to the checksum.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_receive_F90B() {
LF90B: B=nzv8(read8(0x302E));
LF90E: A=nzv8(read8(0x302F));
LF911: X=nzv16(read16(0x0362));
LF914: clear_memory8(0x0367);
LF917: nzv8(B & 0x0E);
LF919: if (!Z) transfer(0xF939);
LF91B: B=nzv8(A);
LF91C: B=add8(B,read8(0x0361));
LF91F: write8(0x0361,nzv8(B));
LF922: B=nzv8(read8(0x0360));
LF925: if (!Z) transfer(0xF955);
    transfer(0xF927); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F90B  F6 30 2E  LDAB
 * F90E  B6 30 2F  LDAA
 * F911  FE 03 62  LDX
 * F914  7F 03 67  CLR
 * F917  C5 0E  BITB
 * F919  26 1E  BNE
 * F91B  16  TAB
 * F91C  FB 03 61  ADDB
 * F91F  F7 03 61  STAB
 * F922  F6 03 60  LDAB
 * F925  26 2E  BNE
 */
