/* BMHM $31 — $B6E8–$B74B.
 * Publish the corrected pressure, manage slip hold, sample the gear/range speed floor, and publish the engagement baseline.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_speed_floor_B6E8() {
LB6E8: write8(0x0142,nzv8(A));
LB6EB: write8(0x008E,nzv8(read8(0x008E) & 0xFB));
LB6EE: if ((read8(0x0083) & 0x09) == 0) goto LB701;
LB6F2: clear_memory8(0x00E8);
LB6F5: X=nzv16(read16(0x00EF));
LB6F7: sub16(X,read16(0x5F26));
LB6FA: if (N != V) goto LB70A;
LB6FC: B=nzv8(read8(0x5F25));
LB6FF: write8(0x00E8,nzv8(B));
LB701: B=nzv8(read8(0x00E8));
LB703: if (Z) goto LB70A;
LB705: B=dec8(B);
LB706: write8(0x00E8,nzv8(B));
LB708: goto LB747;
LB70A: if ((read8(0x0098) & 0x04) == 0) goto LB713;
LB70E: X=nzv16(0x5F96);
LB711: goto LB735;
LB713: B=nzv8(read8(0x00D9));
LB715: sub8(B,0x03);
LB717: if (Z) goto LB747;
LB719: if ((read8(0x00A2) & 0x07) == 0) goto LB747;
LB71D: X=nzv16(0x5FA7);
LB720: sub8(B,0x02);
LB722: if (Z) goto LB735;
LB724: if ((read8(0x00A2) & 0x03) == 0) goto LB747;
LB728: X=nzv16(0x5F96);
LB72B: test8(B);
LB72C: if (!Z) goto LB735;
LB72E: if ((read8(0x00A2) & 0x01) == 0) goto LB747;
LB732: X=nzv16(0x5F85);
LB735: B=nzv8(A);
LB736: A=nzv8(read8(0x00D7));
LB738: call_resident(0xF4C1,0xB73B);
LB73B: write8(0x0143,nzv8(A));
LB73E: sub8(A,B);
LB73F: if (C) goto LB746;
LB741: write8(0x008E,nzv8(read8(0x008E) | 0x04));
LB744: goto LB747;
LB746: A=nzv8(B);
LB747: X=nzv16(read16(0x00EB));
LB749: write16(0x00EF,nzv16(X));
LB74B: write8(0x0145,nzv8(A));
    transfer(0xB74E); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * B6E8  B7 01 42  STAA
 * B6EB  15 8E 04  BCLR
 * B6EE  13 83 09 0F  BRCLR
 * B6F2  7F 00 E8  CLR
 * B6F5  DE EF  LDX
 * B6F7  BC 5F 26  CPX
 * B6FA  2D 0E  BLT
 * B6FC  F6 5F 25  LDAB
 * B6FF  D7 E8  STAB
 * B701  D6 E8  LDAB
 * B703  27 05  BEQ
 * B705  5A  DECB
 * B706  D7 E8  STAB
 * B708  20 3D  BRA
 * B70A  13 98 04 05  BRCLR
 * B70E  CE 5F 96  LDX
 * B711  20 22  BRA
 * B713  D6 D9  LDAB
 * B715  C1 03  CMPB
 * B717  27 2E  BEQ
 * B719  13 A2 07 2A  BRCLR
 * B71D  CE 5F A7  LDX
 * B720  C1 02  CMPB
 * B722  27 11  BEQ
 * B724  13 A2 03 1F  BRCLR
 * B728  CE 5F 96  LDX
 * B72B  5D  TSTB
 * B72C  26 07  BNE
 * B72E  13 A2 01 15  BRCLR
 * B732  CE 5F 85  LDX
 * B735  16  TAB
 * B736  96 D7  LDAA
 * B738  BD F4 C1  JSR
 * B73B  B7 01 43  STAA
 * B73E  11  CBA
 * B73F  25 05  BCS
 * B741  14 8E 04  BSET
 * B744  20 01  BRA
 * B746  17  TBA
 * B747  DE EB  LDX
 * B749  DF EF  STX
 * B74B  B7 01 45  STAA
 */
