/* BMHM $31 — $F380–$F3DA.
 * Apply the two-bank mask and distinct counter reset footprint. Preserve the literal holes and then recompute the checksum.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_clear_transmission_F380() {
LF380: X=nzv16(0x0009);
LF383: Y=nzv16(0xF3E3);
LF387: A=nzv8(read8(u16(X+0x0A)));
LF389: A=nzv8(A & read8(Y));
LF38C: write8(u16(X+0x0A),nzv8(A));
LF38E: A=nzv8(read8(u16(X+0x15)));
LF390: A=nzv8(A & read8(Y));
LF393: write8(u16(X+0x15),nzv8(A));
LF395: Y=dec16_z(Y);
LF397: X=dec16_z(X);
LF398: if (!Z) goto LF387;
LF39A: write8(0x0094,nzv8(read8(0x0094) & 0x0F));
LF39D: write8(0x008E,nzv8(read8(0x008E) & 0x7F));
LF3A0: A=clear8();
LF3A1: write8(0x001F,nzv8(A));
LF3A3: write8(0x0020,nzv8(A));
LF3A5: write8(0x0021,nzv8(A));
LF3A7: write8(0x0022,nzv8(A));
LF3A9: write8(0x0023,nzv8(A));
LF3AB: write8(0x0024,nzv8(A));
LF3AD: write8(0x0026,nzv8(A));
LF3AF: write8(0x0027,nzv8(A));
LF3B1: write8(0x0028,nzv8(A));
LF3B3: write8(0x0029,nzv8(A));
LF3B5: write8(0x002A,nzv8(A));
LF3B7: write8(0x002B,nzv8(A));
LF3B9: write8(0x002C,nzv8(A));
LF3BB: write8(0x002D,nzv8(A));
LF3BD: write8(0x002F,nzv8(A));
LF3BF: write8(0x0030,nzv8(A));
LF3C1: write8(0x0031,nzv8(A));
LF3C3: write8(0x0182,nzv8(A));
LF3C6: write8(0x0183,nzv8(A));
LF3C9: write8(0x0184,nzv8(A));
LF3CC: write8(0x0185,nzv8(A));
LF3CF: write8(0x0032,nzv8(A));
LF3D1: write8(0x0033,nzv8(A));
LF3D3: write8(0x0034,nzv8(A));
LF3D5: call_resident(0xF326,0xF3D8);
LF3D8: write8(0x0015,nzv8(A));
LF3DA: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F380  CE 00 09  LDX
 * F383  18 CE F3 E3  LDY
 * F387  A6 0A  LDAA
 * F389  18 A4 00  ANDA
 * F38C  A7 0A  STAA
 * F38E  A6 15  LDAA
 * F390  18 A4 00  ANDA
 * F393  A7 15  STAA
 * F395  18 09  DEY
 * F397  09  DEX
 * F398  26 ED  BNE
 * F39A  15 94 F0  BCLR
 * F39D  15 8E 80  BCLR
 * F3A0  4F  CLRA
 * F3A1  97 1F  STAA
 * F3A3  97 20  STAA
 * F3A5  97 21  STAA
 * F3A7  97 22  STAA
 * F3A9  97 23  STAA
 * F3AB  97 24  STAA
 * F3AD  97 26  STAA
 * F3AF  97 27  STAA
 * F3B1  97 28  STAA
 * F3B3  97 29  STAA
 * F3B5  97 2A  STAA
 * F3B7  97 2B  STAA
 * F3B9  97 2C  STAA
 * F3BB  97 2D  STAA
 * F3BD  97 2F  STAA
 * F3BF  97 30  STAA
 * F3C1  97 31  STAA
 * F3C3  B7 01 82  STAA
 * F3C6  B7 01 83  STAA
 * F3C9  B7 01 84  STAA
 * F3CC  B7 01 85  STAA
 * F3CF  97 32  STAA
 * F3D1  97 33  STAA
 * F3D3  97 34  STAA
 * F3D5  BD F3 26  JSR
 * F3D8  97 15  STAA
 * F3DA  39  RTS
 */
