/* BMHM $31 — $B2C9–$B2EC.
 * Select filtered speeds by gear and TCC. Swap D and X before FDIV when the shifted numerator is zero.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_speed_ratio_B2C9() {
LB2C9: write8(0x009A,nzv8(read8(0x009A) & 0xFD));
LB2CC: A=nzv8(read8(0x00D9));
LB2CE: sub8(A,0x03);
LB2D0: if (C) goto LB2E0;
LB2D2: if ((read8(0x0089) & 0x20) == 0) goto LB2DD;
LB2D6: D=nzv16(read16(0x01AC));
LB2D9: X=nzv16(read16(0x00C2));
LB2DB: goto LB2E4;
LB2DD: write8(0x009A,nzv8(read8(0x009A) | 0x02));
LB2E0: D=nzv16(read16(0x00C2));
LB2E2: X=nzv16(read16(0x00D3));
LB2E4: D=lsrd(D);
LB2E5: D=lsrd(D);
LB2E6: if (!Z) goto LB2E9;
LB2E8: swap(D,X);
LB2E9: fdiv();
LB2EA: write16(0x00F9,nzv16(X));
LB2EC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B2C9  15 9A 02  BCLR
 * B2CC  96 D9  LDAA
 * B2CE  81 03  CMPA
 * B2D0  25 0E  BCS
 * B2D2  13 89 20 07  BRCLR
 * B2D6  FC 01 AC  LDD
 * B2D9  DE C2  LDX
 * B2DB  20 07  BRA
 * B2DD  14 9A 02  BSET
 * B2E0  DC C2  LDD
 * B2E2  DE D3  LDX
 * B2E4  04  LSRD
 * B2E5  04  LSRD
 * B2E6  26 01  BNE
 * B2E8  8F  XGDX
 * B2E9  03  FDIV
 * B2EA  DF F9  STX
 * B2EC  39  RTS
 */
