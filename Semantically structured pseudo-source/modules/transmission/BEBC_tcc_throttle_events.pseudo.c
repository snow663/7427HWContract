/* BMHM $31 — $BEBC–$BF61.
 * Preserve wrapped throttle deltas, separate delay handling, and slip and speed hysteresis.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_throttle_events_BEBC() {
LBEBC: X=nzv16(0x6AB4);
LBEBF: B=nzv8(read8(0x018E));
LBEC2: if (Z) goto LBEC8;
LBEC4: B=dec8(B);
LBEC5: write8(0x018E,nzv8(B));
LBEC8: D=nzv16(read16(0x00B2));
LBECA: write8(0x00B3,nzv8(A));
LBECC: A=sub8(A,B);
LBECD: if (!C) goto LBED7;
LBECF: sub8(A,read8(u16(X+0x1A)));
LBED1: if (!C && !Z) goto LBEE0;
LBED3: A=nzv8(read8(u16(X+0x1D)));
LBED5: goto LBEE6;
LBED7: sub8(A,read8(u16(X+0x1B)));
LBED9: if (C) goto LBEE0;
LBEDB: B=nzv8(read8(u16(X+0x1C)));
LBEDD: write8(0x018E,nzv8(B));
LBEE0: A=nzv8(read8(0x018D));
LBEE3: if (Z) goto LBEE9;
LBEE5: A=dec8(A);
LBEE6: write8(0x018D,nzv8(A));
LBEE9: D=nzv16(read16(0x00EB));
LBEEB: sub16(D,read16(u16(X+0x10)));
LBEEE: if (N == V) goto LBEF5;
LBEF0: write8(0x0089,nzv8(read8(0x0089) | 0x80));
LBEF3: goto LBEFC;
LBEF5: D=sub16(D,read16(u16(X+0x12)));
LBEF7: if (Z || N != V) goto LBEFC;
LBEF9: write8(0x0089,nzv8(read8(0x0089) & 0x7F));
LBEFC: B=nzv8(read8(u16(X+0x16)));
LBEFE: if ((read8(0x0089) & 0x40) == 0x40) goto LBF08;
LBF02: if ((read8(0x0089) & 0x10) == 0x10) goto LBF08;
LBF06: B=nzv8(read8(u16(X+0x17)));
LBF08: A=nzv8(read8(u16(X+0x14)));
LBF0A: if ((read8(0x0089) & 0x08) == 0) goto LBF10;
LBF0E: A=nzv8(read8(u16(X+0x15)));
LBF10: write8(0x0089,nzv8(read8(0x0089) & 0xF7));
LBF13: sub8(A,read8(0x00D7));
LBF15: if (!C && !Z) goto LBF26;
LBF17: B=nzv8(read8(u16(X+0x18)));
LBF19: if ((read8(0x0089) & 0x40) == 0x40) goto LBF23;
LBF1D: if ((read8(0x0089) & 0x10) == 0x10) goto LBF23;
LBF21: B=nzv8(read8(u16(X+0x19)));
LBF23: write8(0x0089,nzv8(read8(0x0089) | 0x08));
LBF26: if ((read8(X) & 0x04) == 0) goto LBF61;
LBF2A: sub8(B,read8(0x00B2));
LBF2C: if (C || Z) goto LBF61;
LBF2E: write8(0x008B,nzv8(read8(0x008B) | 0x08));
LBF31: if ((read8(0x0089) & 0x40) == 0x40) goto LBF3B;
LBF35: if ((read8(0x008B) & 0x20) == 0x20) goto LBF3B;
LBF39: goto LBF61;
LBF3B: if ((read8(0x008B) & 0x10) == 0) goto LBF61;
LBF3F: write8(0x008B,nzv8(read8(0x008B) | 0x80));
LBF42: write8(0x008B,nzv8(read8(0x008B) & 0xEF));
LBF45: D=nzv16(read16(0x011B));
LBF48: sub16(D,read16(0x6AE3));
LBF4C: if (!C && !Z) goto LBF5C;
LBF4E: D=nzv16(read16(0x0121));
LBF51: D=add16(D,read16(0x6AE7));
LBF54: if (!C) goto LBF59;
LBF56: D=nzv16(0xFFFF);
LBF59: write16(0x0121,nzv16(D));
LBF5C: A=clear8();
LBF5D: B=clear8();
LBF5E: write16(0x011B,nzv16(D));
LBF61: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BEBC  CE 6A B4  LDX
 * BEBF  F6 01 8E  LDAB
 * BEC2  27 04  BEQ
 * BEC4  5A  DECB
 * BEC5  F7 01 8E  STAB
 * BEC8  DC B2  LDD
 * BECA  97 B3  STAA
 * BECC  10  SBA
 * BECD  24 08  BCC
 * BECF  A1 1A  CMPA
 * BED1  22 0D  BHI
 * BED3  A6 1D  LDAA
 * BED5  20 0F  BRA
 * BED7  A1 1B  CMPA
 * BED9  25 05  BCS
 * BEDB  E6 1C  LDAB
 * BEDD  F7 01 8E  STAB
 * BEE0  B6 01 8D  LDAA
 * BEE3  27 04  BEQ
 * BEE5  4A  DECA
 * BEE6  B7 01 8D  STAA
 * BEE9  DC EB  LDD
 * BEEB  1A A3 10  CPD
 * BEEE  2C 05  BGE
 * BEF0  14 89 80  BSET
 * BEF3  20 07  BRA
 * BEF5  A3 12  SUBD
 * BEF7  2F 03  BLE
 * BEF9  15 89 80  BCLR
 * BEFC  E6 16  LDAB
 * BEFE  12 89 40 06  BRSET
 * BF02  12 89 10 02  BRSET
 * BF06  E6 17  LDAB
 * BF08  A6 14  LDAA
 * BF0A  13 89 08 02  BRCLR
 * BF0E  A6 15  LDAA
 * BF10  15 89 08  BCLR
 * BF13  91 D7  CMPA
 * BF15  22 0F  BHI
 * BF17  E6 18  LDAB
 * BF19  12 89 40 06  BRSET
 * BF1D  12 89 10 02  BRSET
 * BF21  E6 19  LDAB
 * BF23  14 89 08  BSET
 * BF26  1F 00 04 37  BRCLR
 * BF2A  D1 B2  CMPB
 * BF2C  23 33  BLS
 * BF2E  14 8B 08  BSET
 * BF31  12 89 40 06  BRSET
 * BF35  12 8B 20 02  BRSET
 * BF39  20 26  BRA
 * BF3B  13 8B 10 22  BRCLR
 * BF3F  14 8B 80  BSET
 * BF42  15 8B 10  BCLR
 * BF45  FC 01 1B  LDD
 * BF48  1A B3 6A E3  CPD
 * BF4C  22 0E  BHI
 * BF4E  FC 01 21  LDD
 * BF51  F3 6A E7  ADDD
 * BF54  24 03  BCC
 * BF56  CC FF FF  LDD
 * BF59  FD 01 21  STD
 * BF5C  4F  CLRA
 * BF5D  5F  CLRB
 * BF5E  FD 01 1B  STD
 * BF61  39  RTS
 */
