/* BMHM $31 — $8DEF–$8E1A.
 * Refresh TPS and MAP word histories on entry-zero countdown.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_decel_history_8DEF() {
L8DEF: A=nzv8(read8(0x0240));
L8DF2: if (!Z) goto L8E1A;
L8DF4: A=nzv8(read8(0x48C8));
L8DF7: write8(0x0240,nzv8(A));
L8DFA: B=nzv8(read8(0x48C9));
L8DFD: X=nzv16(read16(0x01DE));
L8E00: A=nzv8(read8(0x01D9));
L8E03: call_resident(0xF459,0x8E06);
L8E06: write16(0x01DE,nzv16(D));
L8E09: B=nzv8(read8(0x01CB));
L8E0C: X=nzv16(read16(0x01C7));
L8E0F: A=nzv8(read8(0x01C0));
L8E12: call_resident(0xF459,0x8E15);
L8E15: write16(0x01C7,nzv16(D));
L8E18: transfer(0x8E1D);
L8E1A: write8(0x0240,dec8(read8(0x0240)));
    transfer(0x8E1D); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8DEF  B6 02 40  LDAA
 * 8DF2  26 26  BNE
 * 8DF4  B6 48 C8  LDAA
 * 8DF7  B7 02 40  STAA
 * 8DFA  F6 48 C9  LDAB
 * 8DFD  FE 01 DE  LDX
 * 8E00  B6 01 D9  LDAA
 * 8E03  BD F4 59  JSR
 * 8E06  FD 01 DE  STD
 * 8E09  F6 01 CB  LDAB
 * 8E0C  FE 01 C7  LDX
 * 8E0F  B6 01 C0  LDAA
 * 8E12  BD F4 59  JSR
 * 8E15  FD 01 C7  STD
 * 8E18  20 03  BRA
 * 8E1A  7A 02 40  DEC
 */
