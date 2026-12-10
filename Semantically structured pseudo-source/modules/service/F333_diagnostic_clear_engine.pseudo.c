/* BMHM $31 — $F333–$F376.
 * Reread the keep mask for each bank write, clear selected counters, and recompute the retained checksum.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_clear_engine_F333() {
LF333: X=nzv16(0x0009);
LF336: Y=nzv16(0xF37F);
LF33A: A=nzv8(read8(u16(X+0x0A)));
LF33C: A=nzv8(A & read8(Y));
LF33F: write8(u16(X+0x0A),nzv8(A));
LF341: A=nzv8(read8(u16(X+0x15)));
LF343: A=nzv8(A & read8(Y));
LF346: write8(u16(X+0x15),nzv8(A));
LF348: A=nzv8(read8(u16(X+0x55)));
LF34A: A=nzv8(A & read8(Y));
LF34D: write8(u16(X+0x55),nzv8(A));
LF34F: Y=dec16_z(Y);
LF351: X=dec16_z(X);
LF352: if (!Z) goto LF33A;
LF354: write8(0x0004,nzv8(read8(0x0004) & 0x7F));
LF357: write8(0x0044,nzv8(read8(0x0044) & 0x7F));
LF35A: write8(0x0072,nzv8(read8(0x0072) & 0xFE));
LF35D: write8(0x006F,nzv8(read8(0x006F) & 0xEF));
LF360: write8(0x0070,nzv8(read8(0x0070) & 0xFE));
LF363: A=clear8();
LF364: write8(0x001F,nzv8(A));
LF366: write8(0x0020,nzv8(A));
LF368: write8(0x0817,nzv8(A));
LF36B: write8(0x021C,nzv8(A));
LF36E: write8(0x081C,nzv8(A));
LF371: call_resident(0xF326,0xF374);
LF374: write8(0x0015,nzv8(A));
LF376: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F333  CE 00 09  LDX
 * F336  18 CE F3 7F  LDY
 * F33A  A6 0A  LDAA
 * F33C  18 A4 00  ANDA
 * F33F  A7 0A  STAA
 * F341  A6 15  LDAA
 * F343  18 A4 00  ANDA
 * F346  A7 15  STAA
 * F348  A6 55  LDAA
 * F34A  18 A4 00  ANDA
 * F34D  A7 55  STAA
 * F34F  18 09  DEY
 * F351  09  DEX
 * F352  26 E6  BNE
 * F354  15 04 80  BCLR
 * F357  15 44 80  BCLR
 * F35A  15 72 01  BCLR
 * F35D  15 6F 10  BCLR
 * F360  15 70 01  BCLR
 * F363  4F  CLRA
 * F364  97 1F  STAA
 * F366  97 20  STAA
 * F368  B7 08 17  STAA
 * F36B  B7 02 1C  STAA
 * F36E  B7 08 1C  STAA
 * F371  BD F3 26  JSR
 * F374  97 15  STAA
 * F376  39  RTS
 */
