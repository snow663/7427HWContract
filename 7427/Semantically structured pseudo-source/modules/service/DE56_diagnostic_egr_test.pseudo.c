/* BMHM $31 — $DE56–$DFC7.
 * Preserve EGR admission, integrator/feedback history and fault publication with native continuations.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_egr_test_DE56() {
LDE56: X=nzv16(0x5B02);
LDE59: if ((read8(X) & 0x40) == 0) goto LDE64;
LDE5D: write8(0x0018,nzv8(read8(0x0018) & 0xBF));
LDE60: if ((read8(0x0070) & 0x08) == 0) goto LDE67;
LDE64: goto LDF54;
LDE67: X=nzv16(0x400D);
LDE6A: if ((read8(X) & 0x02) == 0) goto LDE75;
LDE6E: if ((read8(0x0070) & 0x01) == 0) goto LDE75;
LDE72: goto LDF4D;
LDE75: if ((read8(0x003E) & 0x80) == 0x80) goto LDE7C;
LDE79: goto LDF3D;
LDE7C: if ((read8(0x0046) & 0x08) == 0x08) goto LDE79;
LDE80: A=nzv8(read8(0x021F));
LDE83: if (Z) goto LDE92;
LDE85: if ((read8(0x006F) & 0x80) == 0x80) goto LDE8B;
LDE89: goto LDE8F;
LDE8B: A=dec8(A);
LDE8C: write8(0x021F,nzv8(A));
LDE8F: goto LDF43;
LDE92: A=nzv8(read8(0x01AE));
LDE95: sub8(A,read8(0x4E51));
LDE98: if (C) goto LDECE;
LDE9A: A=nzv8(read8(0x01C9));
LDE9D: sub8(A,read8(0x4E4D));
LDEA0: if (C || Z) goto LDECE;
LDEA2: sub8(A,read8(0x4E4E));
LDEA5: if (!C && !Z) goto LDECE;
LDEA7: A=nzv8(read8(0x01D9));
LDEAA: sub8(A,read8(0x4E4F));
LDEAD: if (C || Z) goto LDECE;
LDEAF: sub8(A,read8(0x4E50));
LDEB2: if (!C && !Z) goto LDECE;
LDEB4: A=sub8(A,read8(0x01DE));
LDEB7: if (!C) goto LDEBA;
LDEB9: A=neg8(A);
LDEBA: sub8(A,read8(0x4E54));
LDEBD: if (!C && !Z) goto LDECE;
LDEBF: A=nzv8(read8(0x0284));
LDEC2: sub8(A,read8(0x4E57));
LDEC5: if (C) goto LDF43;
LDEC7: if ((read8(0x006E) & 0x01) == 0) goto LDED0;
LDECB: write8(0x006E,nzv8(read8(0x006E) & 0xFE));
LDECE: goto LDF43;
LDED0: A=nzv8(read8(0x020F));
LDED3: if ((read8(0x0070) & 0x04) == 0x04) goto LDEFB;
LDED7: A=sub8(A,0x80);
LDED9: if (!C) goto LDEDC;
LDEDB: A=neg8(A);
LDEDC: sub8(A,read8(0x48F7));
LDEDF: if (!C && !Z) goto LDF43;
LDEE1: A=nzv8(read8(0x0220));
LDEE4: sub8(A,read8(0x4E52));
LDEE7: if (!C && !Z) goto LDEEC;
LDEE9: A=inc8(A);
LDEEA: goto LDEF6;
LDEEC: write8(0x0070,nzv8(read8(0x0070) | 0x04));
LDEEF: A=nzv8(read8(0x020F));
LDEF2: write8(0x0222,nzv8(A));
LDEF5: A=clear8();
LDEF6: write8(0x0220,nzv8(A));
LDEF9: goto LDF4D;
LDEFB: A=sub8(A,read8(0x0222));
LDEFE: if (C) goto LDF05;
LDF00: sub8(A,read8(0x4E56));
LDF03: if (!C) goto LDF25;
LDF05: A=nzv8(read8(0x0221));
LDF08: sub8(A,read8(0x4E55));
LDF0B: if (!C) goto LDF13;
LDF0D: A=inc8(A);
LDF0E: write8(0x0221,nzv8(A));
LDF11: goto LDF4D;
LDF13: A=nzv8(read8(0x0223));
LDF16: A=inc8(A);
LDF17: sub8(A,read8(0x4E53));
LDF1A: if (C) goto LDF20;
LDF1C: write8(0x0070,nzv8(read8(0x0070) | 0x01));
LDF1F: A=dec8(A);
LDF20: write8(0x0223,nzv8(A));
LDF23: goto LDF3D;
LDF25: A=nzv8(read8(0x0223));
LDF28: if (Z) goto LDF2B;
LDF2A: A=dec8(A);
LDF2B: if (!Z) goto LDF20;
LDF2D: write8(0x0070,nzv8(read8(0x0070) & 0xFE));
LDF30: write8(0x0223,nzv8(A));
LDF33: X=nzv16(0x400D);
LDF36: if ((read8(X) & 0x80) == 0) goto LDF3D;
LDF3A: write8(0x0070,nzv8(read8(0x0070) | 0x08));
LDF3D: A=nzv8(read8(0x4E4C));
LDF40: write8(0x021F,nzv8(A));
LDF43: A=clear8();
LDF44: write8(0x0220,nzv8(A));
LDF47: write8(0x0221,nzv8(A));
LDF4A: write8(0x0070,nzv8(read8(0x0070) & 0xFB));
LDF4D: if ((read8(0x0070) & 0x01) == 0) goto LDF54;
LDF51: write8(0x0018,nzv8(read8(0x0018) | 0x40));
LDF54: X=nzv16(0x400D);
LDF57: if ((read8(X) & 0x02) == 0) transfer(0xDFCA);
LDF5B: X=nzv16(0x5B02);
LDF5E: if ((read8(X) & 0x40) == 0) transfer(0xDFCA);
LDF62: if ((read8(0x0070) & 0x01) == 0x01) goto LDFBE;
LDF66: A=nzv8(read8(0x01B4));
LDF69: sub8(A,read8(0x4E59));
LDF6C: if (!C) goto LDF81;
LDF6E: A=nzv8(read8(0x0227));
LDF71: sub8(A,read8(0x4E5F));
LDF74: if (C) goto LDF7B;
LDF76: write8(0x0072,nzv8(read8(0x0072) | 0x20));
LDF79: goto LDFBB;
LDF7B: A=inc8(A);
LDF7C: write8(0x0227,nzv8(A));
LDF7F: goto LDF84;
LDF81: clear_memory8(0x0227);
LDF84: if ((read8(0x0070) & 0x08) == 0) goto LDF99;
LDF88: X=nzv16(read16(0x0225));
LDF8B: sub16(X,read16(0x4E5D));
LDF8E: if (!C) goto LDF96;
LDF90: X=inc16_z(X);
LDF91: write16(0x0225,nzv16(X));
LDF94: transfer(0xDFCA);
LDF96: write8(0x0072,nzv8(read8(0x0072) & 0xDF));
LDF99: A=nzv8(read8(0x01AE));
LDF9C: sub8(A,read8(0x4E5C));
LDF9F: if (!C && !Z) goto LDFC6;
LDFA1: A=nzv8(read8(0x01BA));
LDFA4: sub8(A,read8(0x4E5A));
LDFA7: if (C || Z) goto LDFC6;
LDFA9: B=nzv8(read8(0x0224));
LDFAC: sub8(B,read8(0x4E5B));
LDFAF: if (!C) goto LDFB4;
LDFB1: B=inc8(B);
LDFB2: goto LDFC7;
LDFB4: write8(0x0072,nzv8(read8(0x0072) | 0x20));
LDFB7: if ((read8(0x0070) & 0x08) == 0) goto LDFC3;
LDFBB: write8(0x0070,nzv8(read8(0x0070) | 0x01));
LDFBE: write8(0x0018,nzv8(read8(0x0018) | 0x40));
LDFC1: transfer(0xDFCA);
LDFC3: write8(0x0070,nzv8(read8(0x0070) | 0x08));
LDFC6: B=clear8();
LDFC7: write8(0x0224,nzv8(B));
    transfer(0xDFCA); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * DE56  CE 5B 02  LDX
 * DE59  1F 00 40 07  BRCLR
 * DE5D  15 18 40  BCLR
 * DE60  13 70 08 03  BRCLR
 * DE64  7E DF 54  JMP
 * DE67  CE 40 0D  LDX
 * DE6A  1F 00 02 07  BRCLR
 * DE6E  13 70 01 03  BRCLR
 * DE72  7E DF 4D  JMP
 * DE75  12 3E 80 03  BRSET
 * DE79  7E DF 3D  JMP
 * DE7C  12 46 08 F9  BRSET
 * DE80  B6 02 1F  LDAA
 * DE83  27 0D  BEQ
 * DE85  12 6F 80 02  BRSET
 * DE89  20 04  BRA
 * DE8B  4A  DECA
 * DE8C  B7 02 1F  STAA
 * DE8F  7E DF 43  JMP
 * DE92  B6 01 AE  LDAA
 * DE95  B1 4E 51  CMPA
 * DE98  25 34  BCS
 * DE9A  B6 01 C9  LDAA
 * DE9D  B1 4E 4D  CMPA
 * DEA0  23 2C  BLS
 * DEA2  B1 4E 4E  CMPA
 * DEA5  22 27  BHI
 * DEA7  B6 01 D9  LDAA
 * DEAA  B1 4E 4F  CMPA
 * DEAD  23 1F  BLS
 * DEAF  B1 4E 50  CMPA
 * DEB2  22 1A  BHI
 * DEB4  B0 01 DE  SUBA
 * DEB7  24 01  BCC
 * DEB9  40  NEGA
 * DEBA  B1 4E 54  CMPA
 * DEBD  22 0F  BHI
 * DEBF  B6 02 84  LDAA
 * DEC2  B1 4E 57  CMPA
 * DEC5  25 7C  BCS
 * DEC7  13 6E 01 05  BRCLR
 * DECB  15 6E 01  BCLR
 * DECE  20 73  BRA
 * DED0  B6 02 0F  LDAA
 * DED3  12 70 04 24  BRSET
 * DED7  80 80  SUBA
 * DED9  24 01  BCC
 * DEDB  40  NEGA
 * DEDC  B1 48 F7  CMPA
 * DEDF  22 62  BHI
 * DEE1  B6 02 20  LDAA
 * DEE4  B1 4E 52  CMPA
 * DEE7  22 03  BHI
 * DEE9  4C  INCA
 * DEEA  20 0A  BRA
 * DEEC  14 70 04  BSET
 * DEEF  B6 02 0F  LDAA
 * DEF2  B7 02 22  STAA
 * DEF5  4F  CLRA
 * DEF6  B7 02 20  STAA
 * DEF9  20 52  BRA
 * DEFB  B0 02 22  SUBA
 * DEFE  25 05  BCS
 * DF00  B1 4E 56  CMPA
 * DF03  24 20  BCC
 * DF05  B6 02 21  LDAA
 * DF08  B1 4E 55  CMPA
 * DF0B  24 06  BCC
 * DF0D  4C  INCA
 * DF0E  B7 02 21  STAA
 * DF11  20 3A  BRA
 * DF13  B6 02 23  LDAA
 * DF16  4C  INCA
 * DF17  B1 4E 53  CMPA
 * DF1A  25 04  BCS
 * DF1C  14 70 01  BSET
 * DF1F  4A  DECA
 * DF20  B7 02 23  STAA
 * DF23  20 18  BRA
 * DF25  B6 02 23  LDAA
 * DF28  27 01  BEQ
 * DF2A  4A  DECA
 * DF2B  26 F3  BNE
 * DF2D  15 70 01  BCLR
 * DF30  B7 02 23  STAA
 * DF33  CE 40 0D  LDX
 * DF36  1F 00 80 03  BRCLR
 * DF3A  14 70 08  BSET
 * DF3D  B6 4E 4C  LDAA
 * DF40  B7 02 1F  STAA
 * DF43  4F  CLRA
 * DF44  B7 02 20  STAA
 * DF47  B7 02 21  STAA
 * DF4A  15 70 04  BCLR
 * DF4D  13 70 01 03  BRCLR
 * DF51  14 18 40  BSET
 * DF54  CE 40 0D  LDX
 * DF57  1F 00 02 6F  BRCLR
 * DF5B  CE 5B 02  LDX
 * DF5E  1F 00 40 68  BRCLR
 * DF62  12 70 01 58  BRSET
 * DF66  B6 01 B4  LDAA
 * DF69  B1 4E 59  CMPA
 * DF6C  24 13  BCC
 * DF6E  B6 02 27  LDAA
 * DF71  B1 4E 5F  CMPA
 * DF74  25 05  BCS
 * DF76  14 72 20  BSET
 * DF79  20 40  BRA
 * DF7B  4C  INCA
 * DF7C  B7 02 27  STAA
 * DF7F  20 03  BRA
 * DF81  7F 02 27  CLR
 * DF84  13 70 08 11  BRCLR
 * DF88  FE 02 25  LDX
 * DF8B  BC 4E 5D  CPX
 * DF8E  24 06  BCC
 * DF90  08  INX
 * DF91  FF 02 25  STX
 * DF94  20 34  BRA
 * DF96  15 72 20  BCLR
 * DF99  B6 01 AE  LDAA
 * DF9C  B1 4E 5C  CMPA
 * DF9F  22 25  BHI
 * DFA1  B6 01 BA  LDAA
 * DFA4  B1 4E 5A  CMPA
 * DFA7  23 1D  BLS
 * DFA9  F6 02 24  LDAB
 * DFAC  F1 4E 5B  CMPB
 * DFAF  24 03  BCC
 * DFB1  5C  INCB
 * DFB2  20 13  BRA
 * DFB4  14 72 20  BSET
 * DFB7  13 70 08 08  BRCLR
 * DFBB  14 70 01  BSET
 * DFBE  14 18 40  BSET
 * DFC1  20 07  BRA
 * DFC3  14 70 08  BSET
 * DFC6  5F  CLRB
 * DFC7  F7 02 24  STAB
 */
