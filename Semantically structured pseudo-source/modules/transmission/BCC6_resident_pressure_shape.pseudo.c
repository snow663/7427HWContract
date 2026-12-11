/* BMHM $31 — $BCC6–$BD07.
 * Respect range/fault priority and native up-event reset. Qualify retained shaping by gear and observation age.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_pressure_shape_BCC6() {
LBCC6: if ((read8(0x0098) & 0x04) == 0x04) goto LBCCE;
LBCCA: if ((read8(0x00A2) & 0x70) == 0) goto LBCD6;
LBCCE: write8(0x008E,nzv8(read8(0x008E) & 0xFE));
LBCD1: A=clear8();
LBCD2: B=clear8();
LBCD3: transfer(0xBE33);
LBCD6: if ((read8(0x0083) & 0x01) == 0x01) goto LBCE1;
LBCDA: if ((read8(0x0083) & 0x08) == 0) goto LBCF3;
LBCDE: transfer(0xBE19);
LBCE1: write8(0x008E,nzv8(read8(0x008E) | 0x01));
LBCE4: write8(0x008F,nzv8(read8(0x008F) & 0xFE));
LBCE7: D=nzv16(0x0000);
LBCEA: write8(0x013D,nzv8(A));
LBCED: write8(0x013C,nzv8(A));
LBCF0: transfer(0xBE33);
LBCF3: if ((read8(0x008E) & 0x01) == 0x01) goto LBCFA;
LBCF7: transfer(0xBE19);
LBCFA: B=nzv8(read8(0x00D9));
LBCFC: B=dec8(B);
LBCFD: if (N) transfer(0xBD71);
LBCFF: X=nzv16(0x5F2D);
LBD02: X=u16(X+B);
LBD03: A=nzv8(read8(0x00DB));
LBD05: sub8(A,read8(X));
LBD07: if (!C) transfer(0xBD71);
    transfer(0xBD09); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * BCC6  12 98 04 04  BRSET
 * BCCA  13 A2 70 08  BRCLR
 * BCCE  15 8E 01  BCLR
 * BCD1  4F  CLRA
 * BCD2  5F  CLRB
 * BCD3  7E BE 33  JMP
 * BCD6  12 83 01 07  BRSET
 * BCDA  13 83 08 15  BRCLR
 * BCDE  7E BE 19  JMP
 * BCE1  14 8E 01  BSET
 * BCE4  15 8F 01  BCLR
 * BCE7  CC 00 00  LDD
 * BCEA  B7 01 3D  STAA
 * BCED  B7 01 3C  STAA
 * BCF0  7E BE 33  JMP
 * BCF3  12 8E 01 03  BRSET
 * BCF7  7E BE 19  JMP
 * BCFA  D6 D9  LDAB
 * BCFC  5A  DECB
 * BCFD  2B 72  BMI
 * BCFF  CE 5F 2D  LDX
 * BD02  3A  ABX
 * BD03  96 DB  LDAA
 * BD05  A1 00  CMPA
 * BD07  24 68  BCC
 */
