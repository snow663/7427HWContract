/* BMHM $31 — $CD90–$CDDF.
 * Select the shared analog command and publish the option-gated shift-lamp word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shared_and_lamp_publication_CD90() {
LCD90: X=nzv16(0x0393);
LCD93: if ((read8(X) & 0x38) == 0) goto LCDA4;
LCD97: A=clear8();
LCD98: B=nzv8(read8(0x0394));
LCD9B: D=asld(D);
LCD9C: D=asld(D);
LCD9D: D=asld(D);
LCD9E: D=asld(D);
LCD9F: A=nzv8(A | 0x70);
LCDA1: swap(D,X);
LCDA2: goto LCDCB;
LCDA4: X=nzv16(0x7FFF);
LCDA7: Y=nzv16(0x400F);
LCDAB: if ((read8(Y) & 0x01) == 0) goto LCDB9;
LCDB0: A=nzv8(read8(0x0062));
LCDB2: sub8(A,read8(0x50DC));
LCDB5: if (!C) goto LCDCB;
LCDB7: goto LCDC8;
LCDB9: if ((read8(0x0052) & 0x08) == 0x08) goto LCDCB;
LCDBD: A=nzv8(read8(0x400F));
LCDC0: nzv8(A & 0x04);
LCDC2: if (Z) goto LCDC8;
LCDC4: if ((read8(0x0041) & 0x10) == 0) goto LCDCB;
LCDC8: X=nzv16(0x7000);
LCDCB: write16(0x3FD4,nzv16(X));
LCDCE: X=nzv16(0x400E);
LCDD1: if ((read8(X) & 0x04) == 0) transfer(0xCDE2);
LCDD5: D=nzv16(0x1FFF);
LCDD8: if ((read8(0x0053) & 0x04) == 0x04) goto LCDDF;
LCDDC: D=nzv16(0x1F00);
LCDDF: write16(0x306C,nzv16(D));
    transfer(0xCDE2); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * CD90  CE 03 93  LDX
 * CD93  1F 00 38 0D  BRCLR
 * CD97  4F  CLRA
 * CD98  F6 03 94  LDAB
 * CD9B  05  ASLD
 * CD9C  05  ASLD
 * CD9D  05  ASLD
 * CD9E  05  ASLD
 * CD9F  8A 70  ORAA
 * CDA1  8F  XGDX
 * CDA2  20 27  BRA
 * CDA4  CE 7F FF  LDX
 * CDA7  18 CE 40 0F  LDY
 * CDAB  18 1F 00 01 09  BRCLR
 * CDB0  96 62  LDAA
 * CDB2  B1 50 DC  CMPA
 * CDB5  24 14  BCC
 * CDB7  20 0F  BRA
 * CDB9  12 52 08 0E  BRSET
 * CDBD  B6 40 0F  LDAA
 * CDC0  85 04  BITA
 * CDC2  27 04  BEQ
 * CDC4  13 41 10 03  BRCLR
 * CDC8  CE 70 00  LDX
 * CDCB  FF 3F D4  STX
 * CDCE  CE 40 0E  LDX
 * CDD1  1F 00 04 0D  BRCLR
 * CDD5  CC 1F FF  LDD
 * CDD8  12 53 04 03  BRSET
 * CDDC  CC 1F 00  LDD
 * CDDF  FD 30 6C  STD
 */
