/* BMHM $31 — shared port and shadow publication, $F400–$F41F.
 * Normal entry falls through $F3FD under I mask. $F411 publishes the
 * whole shared shadow, including the IAC bits set by $91A3.
 */
machine_state board_ports_F400() {
LF400: A=nzv8(read8(0x3060));
LF403: A=nzv8(A & 0x6F);
LF405: B=nzv8(read8(0x004B));
LF407: B=nzv8(B & 0x90);
LF409: write8(0x3060,nzv8(B));
LF40C: A=add8(A,B);
LF40D: write8(0x004B,nzv8(A));
LF40F: A=nzv8(read8(0x004C));
LF411: write8(0x3062,nzv8(A));
LF414: A=nzv8(read8(0x3064));
LF417: write8(0x004D,nzv8(A));
LF419: A=nzv8(read8(0x004E));
LF41B: write8(0x3067,nzv8(A));
LF41E: cli_with_admission_rule();
LF41F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F400  B6 30 60  LDAA
 * F403  84 6F  ANDA
 * F405  D6 4B  LDAB
 * F407  C4 90  ANDB
 * F409  F7 30 60  STAB
 * F40C  1B  ABA
 * F40D  97 4B  STAA
 * F40F  96 4C  LDAA
 * F411  B7 30 62  STAA
 * F414  B6 30 64  LDAA
 * F417  97 4D  STAA
 * F419  96 4E  LDAA
 * F41B  B7 30 67  STAA
 * F41E  0E  CLI
 * F41F  39  RTS
 */
