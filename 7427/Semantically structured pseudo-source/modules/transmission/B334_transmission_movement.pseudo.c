/* BMHM $31 — $B334–$B366.
 * Treat any of three word threshold equalities as movement. With all below and entry latch set, wrap the delay byte before comparison.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_movement_B334() {
LB334: D=nzv16(read16(0x01AC));
LB337: sub16(D,read16(0x5D23));
LB33B: if (!C) goto LB360;
LB33D: D=nzv16(read16(0x00D3));
LB33F: sub16(D,read16(0x5D25));
LB343: if (!C) goto LB360;
LB345: D=nzv16(read16(0x00C6));
LB347: sub16(D,read16(0x5D27));
LB34B: if (!C) goto LB360;
LB34D: if ((read8(0x0086) & 0x80) == 0) goto LB366;
LB351: write8(0x00FF,inc8(read8(0x00FF)));
LB354: A=nzv8(read8(0x5D0E));
LB357: sub8(A,read8(0x00FF));
LB359: if (!C) goto LB366;
LB35B: write8(0x0086,nzv8(read8(0x0086) & 0x7F));
LB35E: goto LB366;
LB360: clear_memory8(0x00FF);
LB363: write8(0x0086,nzv8(read8(0x0086) | 0x80));
LB366: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B334  FC 01 AC  LDD
 * B337  1A B3 5D 23  CPD
 * B33B  24 23  BCC
 * B33D  DC D3  LDD
 * B33F  1A B3 5D 25  CPD
 * B343  24 1B  BCC
 * B345  DC C6  LDD
 * B347  1A B3 5D 27  CPD
 * B34B  24 13  BCC
 * B34D  13 86 80 15  BRCLR
 * B351  7C 00 FF  INC
 * B354  B6 5D 0E  LDAA
 * B357  91 FF  CMPA
 * B359  24 0B  BCC
 * B35B  15 86 80  BCLR
 * B35E  20 06  BRA
 * B360  7F 00 FF  CLR
 * B363  14 86 80  BSET
 * B366  39  RTS
 */
