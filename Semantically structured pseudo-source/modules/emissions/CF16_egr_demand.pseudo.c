/* BMHM $31 — $CF16–$D03D.
 * Preserve sequential hysteresis, doubled-surface saturation, and demand publication before the option-gated module site and final service override.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state egr_demand_CF16() {
LCF16: X=nzv16(0x46F9);
LCF19: A=nzv8(read8(0x400B));
LCF1C: nzv8(A & 0x40);
LCF1E: if (Z) goto LCF2E;
LCF20: A=nzv8(read8(0x0230));
LCF23: B=nzv8(read8(u16(X+0x04)));
LCF25: if ((read8(0x006E) & 0x80) == 0x80) goto LCF2B;
LCF29: B=nzv8(read8(u16(X+0x03)));
LCF2B: sub8(A,B);
LCF2C: if (C || Z) goto LCF89;
LCF2E: A=nzv8(read8(0x0282));
LCF31: sub8(A,read8(X));
LCF33: if (C || Z) goto LCF3D;
LCF35: A=nzv8(read8(u16(X+0x02)));
LCF37: sub8(A,read8(0x0006));
LCF39: if (!C && !Z) goto LCF89;
LCF3B: goto LCF43;
LCF3D: A=nzv8(read8(u16(X+0x01)));
LCF3F: sub8(A,read8(0x0006));
LCF41: if (!C && !Z) goto LCF89;
LCF43: if ((read8(0x0018) & 0x30) == 0) goto LCF49;
LCF47: goto LCF89;
LCF49: A=nzv8(read8(u16(X+0x0A)));
LCF4B: if ((read8(0x006E) & 0x10) == 0) goto LCF51;
LCF4F: A=nzv8(read8(u16(X+0x0B)));
LCF51: sub8(A,read8(0x01C0));
LCF54: if (C) goto LCF5B;
LCF56: write8(0x006E,nzv8(read8(0x006E) & 0xEF));
LCF59: goto LCF89;
LCF5B: write8(0x006E,nzv8(read8(0x006E) | 0x10));
LCF5E: A=nzv8(read8(0x006F));
LCF60: nzv8(A & 0x24);
LCF62: if (!Z) goto LCF79;
LCF64: A=nzv8(read8(u16(X+0x08)));
LCF66: if ((read8(0x006E) & 0x20) == 0) goto LCF6C;
LCF6A: A=nzv8(read8(u16(X+0x09)));
LCF6C: sub8(A,read8(0x01D9));
LCF6F: if (C) goto LCF76;
LCF71: write8(0x006E,nzv8(read8(0x006E) & 0xDF));
LCF74: goto LCF89;
LCF76: write8(0x006E,nzv8(read8(0x006E) | 0x20));
LCF79: B=nzv8(read8(0x0062));
LCF7B: A=nzv8(read8(u16(X+0x06)));
LCF7D: if ((read8(0x006E) & 0x40) == 0) goto LCF83;
LCF81: A=nzv8(read8(u16(X+0x07)));
LCF83: sub8(A,B);
LCF84: if (C || Z) goto LCF8D;
LCF86: write8(0x006E,nzv8(read8(0x006E) & 0xBF));
LCF89: A=clear8();
LCF8A: goto LD010;
LCF8D: write8(0x006E,nzv8(read8(0x006E) | 0x40));
LCF90: if ((read8(0x0016) & 0x10) == 0x10) goto LCF9C;
LCF94: A=nzv8(read8(0x0284));
LCF97: sub8(A,read8(0x46FE));
LCF9A: if (C) goto LCF89;
LCF9C: A=nzv8(read8(u16(X+0x0C)));
LCF9E: if ((read8(0x006E) & 0x04) == 0x04) goto LCFA4;
LCFA2: A=nzv8(read8(u16(X+0x0D)));
LCFA4: sub8(A,read8(0x01C9));
LCFA7: if (!C) goto LCFAE;
LCFA9: write8(0x006E,nzv8(read8(0x006E) & 0xFB));
LCFAC: goto LCF89;
LCFAE: write8(0x006E,nzv8(read8(0x006E) | 0x04));
LCFB1: A=nzv8(read8(u16(X+0x0E)));
LCFB3: sub8(A,read8(0x01D9));
LCFB6: if (C) goto LCF89;
LCFB8: A=nzv8(read8(u16(X+0x0F)));
LCFBA: sub8(A,read8(0x024A));
LCFBD: if (!C && !Z) goto LCF89;
LCFBF: if ((read8(0x0046) & 0x08) == 0x08) goto LCF89;
LCFC3: A=nzv8(read8(0x400D));
LCFC6: nzv8(A & 0x08);
LCFC8: if (Z) goto LCFCE;
LCFCA: if ((read8(0x003E) & 0x80) == 0) goto LCF89;
LCFCE: X=nzv16(0x470A);
LCFD1: B=nzv8(read8(0x01CF));
LCFD4: A=nzv8(read8(X));
LCFD6: sub8(A,0x02);
LCFD8: if (Z) goto LCFE4;
LCFDA: B=nzv8(read8(0x01C9));
LCFDD: A=nzv8(read8(X));
LCFDF: if (Z) goto LCFE4;
LCFE1: B=nzv8(read8(0x01C0));
LCFE4: X=inc16_z(X);
LCFE5: B=lsr8(B);
LCFE6: A=nzv8(read8(0x0062));
LCFE8: sub8(A,0xA0);
LCFEA: if (C || Z) goto LCFEE;
LCFEC: A=nzv8(0xA0);
LCFEE: call_resident(0xF4DE,0xCFF1);
LCFF1: B=nzv8(A);
LCFF2: A=nzv8(read8(0x01BB));
LCFF5: D=u16(A*B); C=bit(D,7);
LCFF6: D=asld(D);
LCFF7: if (!C) goto LCFFB;
LCFF9: A=nzv8(0xFF);
LCFFB: push8(A);
LCFFC: X=nzv16(0x4767);
LCFFF: B=nzv8(read8(0x01CC));
LD002: A=nzv8(read8(0x01C0));
LD005: A=lsr8(A);
LD006: call_resident(0xF4DE,0xD009);
LD009: B=pull8();
LD00A: D=u16(A*B); C=bit(D,7);
LD00B: D=asld(D);
LD00C: if (!C) goto LD010;
LD00E: A=nzv8(0xFF);
LD010: sub8(A,read8(0x4709));
LD013: if (!C) goto LD017;
LD015: goto LD021;
LD017: if ((read8(0x0051) & 0x10) == 0x10) goto LD021;
LD01B: if ((read8(0x0072) & 0x20) == 0x20) goto LD021;
LD01F: goto LD022;
LD021: A=clear8();
LD022: write8(0x01AE,nzv8(A));
LD025: if ((read8(0x0086) & 0x40) == 0) goto LD02C;
LD029: call_external(0x1815,0xD02C);
LD02C: if ((read8(0x003B) & 0x10) == 0) goto LD03D;
LD030: A=nzv8(read8(0x0393));
LD033: nzv8(A & 0x02);
LD035: if (Z) goto LD03D;
LD037: A=nzv8(read8(0x0394));
LD03A: write8(0x01AE,nzv8(A));
LD03D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CF16  CE 46 F9  LDX
 * CF19  B6 40 0B  LDAA
 * CF1C  85 40  BITA
 * CF1E  27 0E  BEQ
 * CF20  B6 02 30  LDAA
 * CF23  E6 04  LDAB
 * CF25  12 6E 80 02  BRSET
 * CF29  E6 03  LDAB
 * CF2B  11  CBA
 * CF2C  23 5B  BLS
 * CF2E  B6 02 82  LDAA
 * CF31  A1 00  CMPA
 * CF33  23 08  BLS
 * CF35  A6 02  LDAA
 * CF37  91 06  CMPA
 * CF39  22 4E  BHI
 * CF3B  20 06  BRA
 * CF3D  A6 01  LDAA
 * CF3F  91 06  CMPA
 * CF41  22 46  BHI
 * CF43  13 18 30 02  BRCLR
 * CF47  20 40  BRA
 * CF49  A6 0A  LDAA
 * CF4B  13 6E 10 02  BRCLR
 * CF4F  A6 0B  LDAA
 * CF51  B1 01 C0  CMPA
 * CF54  25 05  BCS
 * CF56  15 6E 10  BCLR
 * CF59  20 2E  BRA
 * CF5B  14 6E 10  BSET
 * CF5E  96 6F  LDAA
 * CF60  85 24  BITA
 * CF62  26 15  BNE
 * CF64  A6 08  LDAA
 * CF66  13 6E 20 02  BRCLR
 * CF6A  A6 09  LDAA
 * CF6C  B1 01 D9  CMPA
 * CF6F  25 05  BCS
 * CF71  15 6E 20  BCLR
 * CF74  20 13  BRA
 * CF76  14 6E 20  BSET
 * CF79  D6 62  LDAB
 * CF7B  A6 06  LDAA
 * CF7D  13 6E 40 02  BRCLR
 * CF81  A6 07  LDAA
 * CF83  11  CBA
 * CF84  23 07  BLS
 * CF86  15 6E 40  BCLR
 * CF89  4F  CLRA
 * CF8A  7E D0 10  JMP
 * CF8D  14 6E 40  BSET
 * CF90  12 16 10 08  BRSET
 * CF94  B6 02 84  LDAA
 * CF97  B1 46 FE  CMPA
 * CF9A  25 ED  BCS
 * CF9C  A6 0C  LDAA
 * CF9E  12 6E 04 02  BRSET
 * CFA2  A6 0D  LDAA
 * CFA4  B1 01 C9  CMPA
 * CFA7  24 05  BCC
 * CFA9  15 6E 04  BCLR
 * CFAC  20 DB  BRA
 * CFAE  14 6E 04  BSET
 * CFB1  A6 0E  LDAA
 * CFB3  B1 01 D9  CMPA
 * CFB6  25 D1  BCS
 * CFB8  A6 0F  LDAA
 * CFBA  B1 02 4A  CMPA
 * CFBD  22 CA  BHI
 * CFBF  12 46 08 C6  BRSET
 * CFC3  B6 40 0D  LDAA
 * CFC6  85 08  BITA
 * CFC8  27 04  BEQ
 * CFCA  13 3E 80 BB  BRCLR
 * CFCE  CE 47 0A  LDX
 * CFD1  F6 01 CF  LDAB
 * CFD4  A6 00  LDAA
 * CFD6  81 02  CMPA
 * CFD8  27 0A  BEQ
 * CFDA  F6 01 C9  LDAB
 * CFDD  A6 00  LDAA
 * CFDF  27 03  BEQ
 * CFE1  F6 01 C0  LDAB
 * CFE4  08  INX
 * CFE5  54  LSRB
 * CFE6  96 62  LDAA
 * CFE8  81 A0  CMPA
 * CFEA  23 02  BLS
 * CFEC  86 A0  LDAA
 * CFEE  BD F4 DE  JSR
 * CFF1  16  TAB
 * CFF2  B6 01 BB  LDAA
 * CFF5  3D  MUL
 * CFF6  05  ASLD
 * CFF7  24 02  BCC
 * CFF9  86 FF  LDAA
 * CFFB  36  PSHA
 * CFFC  CE 47 67  LDX
 * CFFF  F6 01 CC  LDAB
 * D002  B6 01 C0  LDAA
 * D005  44  LSRA
 * D006  BD F4 DE  JSR
 * D009  33  PULB
 * D00A  3D  MUL
 * D00B  05  ASLD
 * D00C  24 02  BCC
 * D00E  86 FF  LDAA
 * D010  B1 47 09  CMPA
 * D013  24 02  BCC
 * D015  20 0A  BRA
 * D017  12 51 10 06  BRSET
 * D01B  12 72 20 02  BRSET
 * D01F  20 01  BRA
 * D021  4F  CLRA
 * D022  B7 01 AE  STAA
 * D025  13 86 40 03  BRCLR
 * D029  BD 18 15  JSR
 * D02C  13 3B 10 0D  BRCLR
 * D030  B6 03 93  LDAA
 * D033  85 02  BITA
 * D035  27 06  BEQ
 * D037  B6 03 94  LDAA
 * D03A  B7 01 AE  STAA
 * D03D  39  RTS
 */
