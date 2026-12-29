/* BMHM $31 — $AE5C–$AE84.
 * The authorization latch can be set here. A nonzero capture difference
 * refreshes the baseline before both inclusive interval checks.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state fuel_authorization_AE5C() {
LAE5C: A=nzv8(read8(0x400D));
LAE5F: nzv8(A & 0x40);
LAE61: if (Z) goto LAE81;
LAE63: if (read8(0x003D) & 0x02) goto LAE84;
LAE67: X=nzv16(read16(0x3012));
LAE6A: push16(X);
LAE6B: A=pull8();
LAE6C: B=pull8();
LAE6D: D=sub16(D,read16(0x0851));
LAE70: if (Z) goto LAE84;
LAE72: write16(0x0851,nzv16(X));
LAE75: sub16(D,read16(0x518B));
LAE79: if (!C && !Z) goto LAE84;
LAE7B: sub16(D,read16(0x518D));
LAE7F: if (C) goto LAE84;
LAE81: write8(0x003D,nzv8(read8(0x003D) | 0x02));
LAE84: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * AE5C  B6 40 0D  LDAA
 * AE5F  85 40  BITA
 * AE61  27 1E  BEQ
 * AE63  12 3D 02 1D  BRSET
 * AE67  FE 30 12  LDX
 * AE6A  3C  PSHX
 * AE6B  32  PULA
 * AE6C  33  PULB
 * AE6D  B3 08 51  SUBD
 * AE70  27 12  BEQ
 * AE72  FF 08 51  STX
 * AE75  1A B3 51 8B  CPD
 * AE79  22 09  BHI
 * AE7B  1A B3 51 8D  CPD
 * AE7F  25 03  BCS
 * AE81  14 3D 02  BSET
 * AE84  39  RTS
 */
