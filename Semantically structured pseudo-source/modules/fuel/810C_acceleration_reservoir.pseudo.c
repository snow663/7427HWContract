/* BMHM $31 — $810C–$8172.
 * Store the wrapped reservoir word after the saturated byte enrichments.
 * Update the activity latch and its independent hold.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state acceleration_reservoir_810C() {
L810C: A=nzv8(read8(0x087F));
L810F: if ((read8(0x003E) & 0x01) == 0) goto L811B;
L8113: write8(0x003E,nzv8(read8(0x003E) & 0xFE));
L8116: A=add8(A,read8(0x48C6));
L8119: if (C) goto L8135;
L811B: if ((read8(0x0041) & 0x10) == 0x10) goto L8124;
L811F: write8(0x0041,nzv8(read8(0x0041) & 0xF7));
L8122: goto L8130;
L8124: if ((read8(0x0041) & 0x08) == 0x08) goto L8130;
L8128: write8(0x0041,nzv8(read8(0x0041) | 0x08));
L812B: A=add8(A,read8(0x48C7));
L812E: if (C) goto L8135;
L8130: A=add8(A,read8(0x023F));
L8133: if (!C) goto L8137;
L8135: A=nzv8(0xFF);
L8137: if (!Z) goto L813F;
L8139: if ((read8(0x0005) & 0x80) == 0x80) goto L814C;
L813D: goto L8164;
L813F: B=nzv8(read8(0x023C));
L8142: D=u16(A*B); C=bit(D,7);
L8143: D=lsrd(D);
L8144: D=lsrd(D);
L8145: D=lsrd(D);
L8146: D=add16(D,read16(0x023A));
L8149: write16(0x023A,nzv16(D));
L814C: if ((read8(0x003D) & 0x40) == 0x40) goto L8153;
L8150: write8(0x006E,nzv8(read8(0x006E) | 0x08));
L8153: write8(0x003D,nzv8(read8(0x003D) | 0xC0));
L8156: write8(0x006E,nzv8(read8(0x006E) | 0x01));
L8159: write8(0x0044,nzv8(read8(0x0044) | 0x02));
L815C: A=nzv8(read8(0x48CA));
L815F: write8(0x081D,nzv8(A));
L8162: transfer(0x8175);
L8164: write8(0x003D,nzv8(read8(0x003D) & 0xBF));
L8167: A=nzv8(read8(0x081D));
L816A: if (Z) goto L8172;
L816C: A=dec8(A);
L816D: write8(0x081D,nzv8(A));
L8170: transfer(0x8175);
L8172: write8(0x0044,nzv8(read8(0x0044) & 0xFD));
    transfer(0x8175); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 810C  B6 08 7F  LDAA
 * 810F  13 3E 01 08  BRCLR
 * 8113  15 3E 01  BCLR
 * 8116  BB 48 C6  ADDA
 * 8119  25 1A  BCS
 * 811B  12 41 10 05  BRSET
 * 811F  15 41 08  BCLR
 * 8122  20 0C  BRA
 * 8124  12 41 08 08  BRSET
 * 8128  14 41 08  BSET
 * 812B  BB 48 C7  ADDA
 * 812E  25 05  BCS
 * 8130  BB 02 3F  ADDA
 * 8133  24 02  BCC
 * 8135  86 FF  LDAA
 * 8137  26 06  BNE
 * 8139  12 05 80 0F  BRSET
 * 813D  20 25  BRA
 * 813F  F6 02 3C  LDAB
 * 8142  3D  MUL
 * 8143  04  LSRD
 * 8144  04  LSRD
 * 8145  04  LSRD
 * 8146  F3 02 3A  ADDD
 * 8149  FD 02 3A  STD
 * 814C  12 3D 40 03  BRSET
 * 8150  14 6E 08  BSET
 * 8153  14 3D C0  BSET
 * 8156  14 6E 01  BSET
 * 8159  14 44 02  BSET
 * 815C  B6 48 CA  LDAA
 * 815F  B7 08 1D  STAA
 * 8162  20 11  BRA
 * 8164  15 3D 40  BCLR
 * 8167  B6 08 1D  LDAA
 * 816A  27 06  BEQ
 * 816C  4A  DECA
 * 816D  B7 08 1D  STAA
 * 8170  20 03  BRA
 * 8172  15 44 02  BCLR
 */
