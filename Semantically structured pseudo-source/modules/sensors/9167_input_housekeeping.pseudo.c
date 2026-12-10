/* BMHM $31 — watchdog prefix and switch mirrors. Each option/input test
 * samples at its own instruction. The paired A/C writes remain ordered.
 */
machine_state input_housekeeping_9167() {
L9167: B=nzv8(0xAA);
L9169: write8(0x303A,nzv8(B));
L916C: A=nzv8(read8(0x400F));
L916F: nzv8(A & 0x04);
L9171: if (!Z) goto L9185;
L9173: if (read8(0x004D) & 1) goto L917F;
L9177: write8(0x0052,nzv8(read8(0x0052) & 0xDF));
L917A: write8(0x0041,nzv8(read8(0x0041) & 0xEF));
L917D: goto L9185;
L917F: write8(0x0052,nzv8(read8(0x0052) | 0x20));
L9182: write8(0x0041,nzv8(read8(0x0041) | 0x10));
L9185: write8(0x0041,nzv8(read8(0x0041) & 0xDF));
L9188: X=nzv16(0x400F);
L918B: if (read8(X) & 0x40) goto L9199;
L918F: A=nzv8(read8(0x004D));
L9191: A=nzv8(A & 0x1C);
L9193: sub8(A,0x14);
L9195: if (!Z) goto L91A2;
L9197: goto L919F;
L9199: A=nzv8(read8(0x004D));
L919B: nzv8(A & 0x10);
L919D: if (!Z) goto L91A2;
L919F: write8(0x0041,nzv8(read8(0x0041) | 0x20));
L91A2: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9167  C6 AA  LDAB
 * 9169  F7 30 3A  STAB
 * 916C  B6 40 0F  LDAA
 * 916F  85 04  BITA
 * 9171  26 12  BNE
 * 9173  12 4D 01 08  BRSET
 * 9177  15 52 20  BCLR
 * 917A  15 41 10  BCLR
 * 917D  20 06  BRA
 * 917F  14 52 20  BSET
 * 9182  14 41 10  BSET
 * 9185  15 41 20  BCLR
 * 9188  CE 40 0F  LDX
 * 918B  1E 00 40 0A  BRSET
 * 918F  96 4D  LDAA
 * 9191  84 1C  ANDA
 * 9193  81 14  CMPA
 * 9195  26 0B  BNE
 * 9197  20 06  BRA
 * 9199  96 4D  LDAA
 * 919B  85 10  BITA
 * 919D  26 03  BNE
 * 919F  14 41 20  BSET
 * 91A2  39  RTS
 */
