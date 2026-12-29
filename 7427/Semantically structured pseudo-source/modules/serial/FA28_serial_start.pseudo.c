/* BMHM $31 — $FA28–$FA4B.
 * Write the reply ID, initialize checksum and count, and assert the driver before enabling TX-empty.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_start_FA28() {
LFA28: write16(0x0362,nzv16(X));
LFA2B: B=nzv8(read8(0x302E));
LFA2E: A=nzv8(read8(u16(X+0x02)));
LFA30: write8(0x302F,nzv8(A));
LFA33: write8(0x0361,nzv8(A));
LFA36: B=nzv8(0x01);
LFA38: write8(0x0360,nzv8(B));
LFA3B: D=nzv16(read16(0x3FFC));
LFA3E: call_resident(0xF3ED,0xFA41);
LFA41: B=nzv8(B | 0x04);
LFA43: write16(0x3FFC,nzv16(D));
LFA46: A=nzv8(0x88);
LFA48: write8(0x302D,nzv8(A));
LFA4B: transfer(0xFA5A);
}

/* Exact reviewed PC/byte anchors:
 * FA28  FF 03 62  STX
 * FA2B  F6 30 2E  LDAB
 * FA2E  A6 02  LDAA
 * FA30  B7 30 2F  STAA
 * FA33  B7 03 61  STAA
 * FA36  C6 01  LDAB
 * FA38  F7 03 60  STAB
 * FA3B  FC 3F FC  LDD
 * FA3E  BD F3 ED  JSR
 * FA41  CA 04  ORAB
 * FA43  FD 3F FC  STD
 * FA46  86 88  LDAA
 * FA48  B7 30 2D  STAA
 * FA4B  20 0D  BRA
 */
