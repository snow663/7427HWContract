/* BMHM $31 — $DFCA–$E117.
 * Preserve MAP, EST and mixture checks and the side effects on associated control state.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_engine_feedback_DFCA() {
LDFCA: write8(0x0018,nzv8(read8(0x0018) & 0xDF));
LDFCD: B=nzv8(read8(0x006F));
LDFCF: B=nzv8(B & 0xBF);
LDFD1: nzv8(B & 0x24);
LDFD3: if (!Z) goto LE001;
LDFD5: A=nzv8(read8(0x4E61));
LDFD8: sub8(A,read8(0x02F4));
LDFDB: if (C || Z) goto LDFE0;
LDFDD: A=nzv8(read8(0x02F4));
LDFE0: sub8(A,read8(0x082E));
LDFE3: if (!C) goto LE001;
LDFE5: A=nzv8(read8(0x0228));
LDFE8: sub8(A,read8(0x4E62));
LDFEB: if (!C && !Z) goto LE006;
LDFED: A=nzv8(read8(0x01D9));
LDFF0: A=sub8(A,read8(0x4E60));
LDFF3: if (!C) goto LE001;
LDFF5: A=nzv8(read8(0x0061));
LDFF7: sub8(A,read8(0x4E63));
LDFFA: if (C) goto LE001;
LDFFC: write8(0x0228,inc8(read8(0x0228)));
LDFFF: goto LE00B;
LE001: clear_memory8(0x0228);
LE004: goto LE00B;
LE006: write8(0x0018,nzv8(read8(0x0018) | 0x20));
LE009: B=nzv8(B | 0x40);
LE00B: write8(0x006F,nzv8(B));
LE00D: if ((read8(0x0044) & 0x04) == 0x04) goto LE041;
LE011: if ((read8(0x0050) & 0x08) == 0x08) goto LE041;
LE015: if ((read8(0x0002) & 0x10) == 0x10) goto LE041;
LE019: if ((read8(0x004F) & 0x40) == 0) goto LE041;
LE01D: B=clear8();
LE01E: X=nzv16(read16(0x3FCA));
LE021: A=nzv8(read8(0x0061));
LE023: sub8(A,read8(0x4E70));
LE026: if (C || Z) goto LE03B;
LE028: sub16(X,read16(0x0205));
LE02B: if (!Z) goto LE03B;
LE02D: B=nzv8(read8(0x022C));
LE030: sub8(B,read8(0x4E73));
LE033: if (!C && !Z) goto LE038;
LE035: B=inc8(B);
LE036: goto LE03B;
LE038: write8(0x0004,nzv8(read8(0x0004) | 0x80));
LE03B: write8(0x022C,nzv8(B));
LE03E: write16(0x0205,nzv16(X));
LE041: write8(0x0019,nzv8(read8(0x0019) & 0xF7));
LE044: A=nzv8(read8(0x4E78));
LE047: sub8(A,read8(0x01D0));
LE04A: if (C || Z) goto LE079;
LE04C: A=nzv8(read8(0x0219));
LE04F: if ((read8(0x0072) & 0x40) == 0) goto LE05E;
LE053: sub8(A,read8(0x4E7A));
LE056: if (!C && !Z) goto LE081;
LE058: if ((read8(0x00FE) & 0x01) == 0x01) goto LE084;
LE05C: goto LE070;
LE05E: sub8(A,read8(0x4E79));
LE061: if (C || Z) goto LE068;
LE063: write8(0x0072,nzv8(read8(0x0072) | 0x40));
LE066: goto LE07C;
LE068: if ((read8(0x003E) & 0x80) == 0) goto LE079;
LE06C: if ((read8(0x0071) & 0x04) == 0x04) goto LE079;
LE070: if ((read8(0x006F) & 0x80) == 0) goto LE084;
LE074: write8(0x0219,inc8(read8(0x0219)));
LE077: goto LE084;
LE079: write8(0x0072,nzv8(read8(0x0072) & 0xBF));
LE07C: clear_memory8(0x0219);
LE07F: goto LE084;
LE081: write8(0x0019,nzv8(read8(0x0019) | 0x08));
LE084: X=nzv16(0x400E);
LE087: if ((read8(X) & 0x20) == 0x20) goto LE08E;
LE08B: write8(0x0019,nzv8(read8(0x0019) & 0xFB));
LE08E: A=nzv8(read8(0x01D0));
LE091: sub8(A,read8(0x4E7D));
LE094: if (C || Z) goto LE0D6;
LE096: X=nzv16(read16(0x021A));
LE099: if ((read8(0x0044) & 0x20) == 0x20) goto LE0AF;
LE09D: A=nzv8(read8(0x022F));
LE0A0: sub8(A,read8(0x4E7C));
LE0A3: if (!C && !Z) goto LE0AC;
LE0A5: sub16(X,read16(0x4E7E));
LE0A8: if (!C && !Z) goto LE0DE;
LE0AA: goto LE0B4;
LE0AC: write8(0x0044,nzv8(read8(0x0044) | 0x20));
LE0AF: sub16(X,read16(0x4E80));
LE0B2: if (!C && !Z) goto LE0DE;
LE0B4: if ((read8(0x003E) & 0x80) == 0) goto LE0D6;
LE0B8: if ((read8(0x0071) & 0x04) == 0x04) goto LE0D6;
LE0BC: A=nzv8(read8(0x01D9));
LE0BF: sub8(A,read8(0x4E82));
LE0C2: if (!C && !Z) goto LE0C9;
LE0C4: sub8(A,read8(0x4E83));
LE0C7: if (!C) goto LE0D6;
LE0C9: if ((read8(0x006F) & 0x80) == 0) goto LE0E1;
LE0CD: X=nzv16(read16(0x021A));
LE0D0: X=inc16_z(X);
LE0D1: write16(0x021A,nzv16(X));
LE0D4: goto LE0E1;
LE0D6: X=nzv16(0x0000);
LE0D9: write16(0x021A,nzv16(X));
LE0DC: goto LE0E1;
LE0DE: write8(0x0019,nzv8(read8(0x0019) | 0x04));
LE0E1: write8(0x0071,nzv8(read8(0x0071) & 0xFB));
LE0E4: B=nzv8(read8(0x400C));
LE0E7: nzv8(B & 0x02);
LE0E9: if (Z) goto LE0F6;
LE0EB: if ((read8(0x0019) & 0x04) == 0x04) goto LE0F3;
LE0EF: if ((read8(0x0072) & 0x40) == 0) goto LE0F6;
LE0F3: call_resident(0xF28E,0xE0F6);
LE0F6: A=nzv8(read8(0x5B03));
LE0F9: nzv8(A & 0x02);
LE0FB: if (Z) transfer(0xE11A);
LE0FD: A=nzv8(read8(0x00A7));
LE0FF: sub8(A,0x5A);
LE101: if (C) transfer(0xE11A);
LE103: if ((read8(0x003D) & 0x02) == 0x02) transfer(0xE11A);
LE107: A=nzv8(read8(0x0856));
LE10A: sub8(A,read8(0x4E84));
LE10D: if (!C && !Z) goto LE117;
LE10F: A=inc8(A);
LE110: if (Z) transfer(0xE11A);
LE112: write8(0x0856,nzv8(A));
LE115: transfer(0xE11A);
LE117: write8(0x0019,nzv8(read8(0x0019) | 0x02));
    transfer(0xE11A); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * DFCA  15 18 20  BCLR
 * DFCD  D6 6F  LDAB
 * DFCF  C4 BF  ANDB
 * DFD1  C5 24  BITB
 * DFD3  26 2C  BNE
 * DFD5  B6 4E 61  LDAA
 * DFD8  B1 02 F4  CMPA
 * DFDB  23 03  BLS
 * DFDD  B6 02 F4  LDAA
 * DFE0  B1 08 2E  CMPA
 * DFE3  24 1C  BCC
 * DFE5  B6 02 28  LDAA
 * DFE8  B1 4E 62  CMPA
 * DFEB  22 19  BHI
 * DFED  B6 01 D9  LDAA
 * DFF0  B0 4E 60  SUBA
 * DFF3  24 0C  BCC
 * DFF5  96 61  LDAA
 * DFF7  B1 4E 63  CMPA
 * DFFA  25 05  BCS
 * DFFC  7C 02 28  INC
 * DFFF  20 0A  BRA
 * E001  7F 02 28  CLR
 * E004  20 05  BRA
 * E006  14 18 20  BSET
 * E009  CA 40  ORAB
 * E00B  D7 6F  STAB
 * E00D  12 44 04 30  BRSET
 * E011  12 50 08 2C  BRSET
 * E015  12 02 10 28  BRSET
 * E019  13 4F 40 24  BRCLR
 * E01D  5F  CLRB
 * E01E  FE 3F CA  LDX
 * E021  96 61  LDAA
 * E023  B1 4E 70  CMPA
 * E026  23 13  BLS
 * E028  BC 02 05  CPX
 * E02B  26 0E  BNE
 * E02D  F6 02 2C  LDAB
 * E030  F1 4E 73  CMPB
 * E033  22 03  BHI
 * E035  5C  INCB
 * E036  20 03  BRA
 * E038  14 04 80  BSET
 * E03B  F7 02 2C  STAB
 * E03E  FF 02 05  STX
 * E041  15 19 08  BCLR
 * E044  B6 4E 78  LDAA
 * E047  B1 01 D0  CMPA
 * E04A  23 2D  BLS
 * E04C  B6 02 19  LDAA
 * E04F  13 72 40 0B  BRCLR
 * E053  B1 4E 7A  CMPA
 * E056  22 29  BHI
 * E058  12 FE 01 28  BRSET
 * E05C  20 12  BRA
 * E05E  B1 4E 79  CMPA
 * E061  23 05  BLS
 * E063  14 72 40  BSET
 * E066  20 14  BRA
 * E068  13 3E 80 0D  BRCLR
 * E06C  12 71 04 09  BRSET
 * E070  13 6F 80 10  BRCLR
 * E074  7C 02 19  INC
 * E077  20 0B  BRA
 * E079  15 72 40  BCLR
 * E07C  7F 02 19  CLR
 * E07F  20 03  BRA
 * E081  14 19 08  BSET
 * E084  CE 40 0E  LDX
 * E087  1E 00 20 03  BRSET
 * E08B  15 19 04  BCLR
 * E08E  B6 01 D0  LDAA
 * E091  B1 4E 7D  CMPA
 * E094  23 40  BLS
 * E096  FE 02 1A  LDX
 * E099  12 44 20 12  BRSET
 * E09D  B6 02 2F  LDAA
 * E0A0  B1 4E 7C  CMPA
 * E0A3  22 07  BHI
 * E0A5  BC 4E 7E  CPX
 * E0A8  22 34  BHI
 * E0AA  20 08  BRA
 * E0AC  14 44 20  BSET
 * E0AF  BC 4E 80  CPX
 * E0B2  22 2A  BHI
 * E0B4  13 3E 80 1E  BRCLR
 * E0B8  12 71 04 1A  BRSET
 * E0BC  B6 01 D9  LDAA
 * E0BF  B1 4E 82  CMPA
 * E0C2  22 05  BHI
 * E0C4  B1 4E 83  CMPA
 * E0C7  24 0D  BCC
 * E0C9  13 6F 80 14  BRCLR
 * E0CD  FE 02 1A  LDX
 * E0D0  08  INX
 * E0D1  FF 02 1A  STX
 * E0D4  20 0B  BRA
 * E0D6  CE 00 00  LDX
 * E0D9  FF 02 1A  STX
 * E0DC  20 03  BRA
 * E0DE  14 19 04  BSET
 * E0E1  15 71 04  BCLR
 * E0E4  F6 40 0C  LDAB
 * E0E7  C5 02  BITB
 * E0E9  27 0B  BEQ
 * E0EB  12 19 04 04  BRSET
 * E0EF  13 72 40 03  BRCLR
 * E0F3  BD F2 8E  JSR
 * E0F6  B6 5B 03  LDAA
 * E0F9  85 02  BITA
 * E0FB  27 1D  BEQ
 * E0FD  96 A7  LDAA
 * E0FF  81 5A  CMPA
 * E101  25 17  BCS
 * E103  12 3D 02 13  BRSET
 * E107  B6 08 56  LDAA
 * E10A  B1 4E 84  CMPA
 * E10D  22 08  BHI
 * E10F  4C  INCA
 * E110  27 08  BEQ
 * E112  B7 08 56  STAA
 * E115  20 03  BRA
 * E117  14 19 02  BSET
 */
