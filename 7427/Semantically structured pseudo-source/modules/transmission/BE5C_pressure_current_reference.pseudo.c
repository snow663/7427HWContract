/* BMHM $31 — $BE5C–$BEBB.
 * Select the current-reference surface with hysteresis. Publish reference first and then reread pressure to update history, including the zero-reference fault path.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_current_reference_BE5C() {
LBE5C: if ((read8(0x0099) & 0x08) == 0) goto LBE64;
LBE60: A=clear8();
LBE61: goto LBEB3;
LBE64: A=nzv8(read8(0x00B5));
LBE66: A=asl8(A);
LBE67: if (C) goto LBE6D;
LBE69: A=add8(A,read8(0x00B5));
LBE6B: if (!C) goto LBE6F;
LBE6D: A=nzv8(0xFF);
LBE6F: X=nzv16(0x70A1);
LBE72: call_resident(0xF4C1,0xBE75);
LBE75: B=nzv8(A);
LBE76: A=nzv8(read8(0x0147));
LBE79: A=sub8(A,B);
LBE7A: if (C) goto LBE80;
LBE7C: sub8(A,read8(0x00E2));
LBE7E: if (!C && !Z) goto LBE98;
LBE80: A=nzv8(read8(0x0147));
LBE83: A=add8(A,B);
LBE84: if (C) goto LBE8A;
LBE86: sub8(A,read8(0x00E2));
LBE88: if (C) goto LBE90;
LBE8A: if ((read8(0x008E) & 0x40) == 0x40) goto LBE90;
LBE8E: goto LBE98;
LBE90: write8(0x008E,nzv8(read8(0x008E) | 0x40));
LBE93: X=nzv16(0x6E59);
LBE96: goto LBE9E;
LBE98: write8(0x008E,nzv8(read8(0x008E) & 0xBF));
LBE9B: X=nzv16(0x6F7D);
LBE9E: A=nzv8(read8(0x00E2));
LBEA0: push8(A);
LBEA1: B=nzv8(0xAA);
LBEA3: D=u16(A*B); C=bit(D,7);
LBEA4: B=pull8();
LBEA5: B=asl8(B);
LBEA6: if (C) goto LBEAB;
LBEA8: A=add8(A,B);
LBEA9: if (!C) goto LBEAD;
LBEAB: A=nzv8(0xFF);
LBEAD: B=nzv8(A);
LBEAE: A=nzv8(read8(0x00B5));
LBEB0: call_resident(0xF4DE,0xBEB3);
LBEB3: write8(0x014D,nzv8(A));
LBEB6: A=nzv8(read8(0x00E2));
LBEB8: write8(0x0147,nzv8(A));
LBEBB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BE5C  13 99 08 04  BRCLR
 * BE60  4F  CLRA
 * BE61  7E BE B3  JMP
 * BE64  96 B5  LDAA
 * BE66  48  ASLA
 * BE67  25 04  BCS
 * BE69  9B B5  ADDA
 * BE6B  24 02  BCC
 * BE6D  86 FF  LDAA
 * BE6F  CE 70 A1  LDX
 * BE72  BD F4 C1  JSR
 * BE75  16  TAB
 * BE76  B6 01 47  LDAA
 * BE79  10  SBA
 * BE7A  25 04  BCS
 * BE7C  91 E2  CMPA
 * BE7E  22 18  BHI
 * BE80  B6 01 47  LDAA
 * BE83  1B  ABA
 * BE84  25 04  BCS
 * BE86  91 E2  CMPA
 * BE88  25 06  BCS
 * BE8A  12 8E 40 02  BRSET
 * BE8E  20 08  BRA
 * BE90  14 8E 40  BSET
 * BE93  CE 6E 59  LDX
 * BE96  20 06  BRA
 * BE98  15 8E 40  BCLR
 * BE9B  CE 6F 7D  LDX
 * BE9E  96 E2  LDAA
 * BEA0  36  PSHA
 * BEA1  C6 AA  LDAB
 * BEA3  3D  MUL
 * BEA4  33  PULB
 * BEA5  58  ASLB
 * BEA6  25 03  BCS
 * BEA8  1B  ABA
 * BEA9  24 02  BCC
 * BEAB  86 FF  LDAA
 * BEAD  16  TAB
 * BEAE  96 B5  LDAA
 * BEB0  BD F4 DE  JSR
 * BEB3  B7 01 4D  STAA
 * BEB6  96 E2  LDAA
 * BEB8  B7 01 47  STAA
 * BEBB  39  RTS
 */
