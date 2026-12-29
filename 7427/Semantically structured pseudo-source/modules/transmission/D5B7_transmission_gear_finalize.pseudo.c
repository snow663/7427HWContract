/* BMHM $31 — $D5B7–$D69E.
 * Preserve candidate overrides, downshift holds and the live reload, range cap, and late service path with distinct event publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_gear_finalize_D5B7() {
LD5B7: if ((read8(0x0099) & 0x08) == 0) goto LD5BD;
LD5BB: B=nzv8(0x01);
LD5BD: if ((read8(0x0099) & 0x01) == 0) goto LD5D5;
LD5C1: sub8(B,read8(0x00D9));
LD5C3: if (C || Z) goto LD5CB;
LD5C5: sub8(B,0x01);
LD5C7: if (C || Z) goto LD5D5;
LD5C9: goto LD5D3;
LD5CB: sub8(B,read8(0x00D9));
LD5CD: if (!C) goto LD5D5;
LD5CF: sub8(B,0x01);
LD5D1: if (!C) goto LD5D5;
LD5D3: B=nzv8(read8(0x00D9));
LD5D5: if ((read8(0x0099) & 0x01) == 0) goto LD5E6;
LD5D9: sub8(B,0x01);
LD5DB: if (!Z) goto LD5E6;
LD5DD: A=nzv8(read8(0x00D7));
LD5DF: sub8(A,read8(0x5D39));
LD5E2: if (C) goto LD5E6;
LD5E4: B=nzv8(0x03);
LD5E6: if ((read8(0x0098) & 0x08) == 0x08) goto LD5EE;
LD5EA: if ((read8(0x0099) & 0x02) == 0) goto LD5F0;
LD5EE: B=nzv8(0x01);
LD5F0: write8(0x0083,nzv8(read8(0x0083) & 0xDB));
LD5F3: sub8(B,read8(0x00D9));
LD5F5: if (Z) goto LD601;
LD5F7: if (C) goto LD5FE;
LD5F9: write8(0x0083,nzv8(read8(0x0083) | 0x04));
LD5FC: goto LD601;
LD5FE: write8(0x0083,nzv8(read8(0x0083) | 0x20));
LD601: if ((read8(0x0083) & 0x20) == 0) goto LD617;
LD605: A=nzv8(read8(0x00D9));
LD607: sub8(A,0x02);
LD609: if (!Z) goto LD617;
LD60B: if ((read8(0x0083) & 0x40) == 0x40) goto LD623;
LD60F: write8(0x0083,nzv8(read8(0x0083) | 0x40));
LD612: write8(0x0083,nzv8(read8(0x0083) & 0x7F));
LD615: goto LD623;
LD617: write8(0x0083,nzv8(read8(0x0083) & 0xBF));
LD61A: A=nzv8(read8(0x0135));
LD61D: A=inc8(A);
LD61E: if (Z) goto LD623;
LD620: write8(0x0135,nzv8(A));
LD623: if ((read8(0x0083) & 0x04) == 0x04) goto LD65C;
LD627: if ((read8(0x0083) & 0x20) == 0) goto LD65C;
LD62B: A=nzv8(read8(0x00D9));
LD62D: sub8(A,0x03);
LD62F: if (!Z) goto LD634;
LD631: clear_memory8(0x0135);
LD634: if ((read8(0x0083) & 0x40) == 0) goto LD652;
LD638: A=nzv8(read8(0x0135));
LD63B: sub8(A,read8(0x5D32));
LD63E: if (C || Z) goto LD652;
LD640: sub8(A,read8(0x5D33));
LD643: if (!C) goto LD652;
LD645: A=nzv8(read8(0x0118));
LD648: if (!Z) goto LD652;
LD64A: A=nzv8(read8(0x0134));
LD64D: sub8(A,read8(0x5D31));
LD650: if (C) goto LD65A;
LD652: A=nzv8(read8(0x0125));
LD655: sub8(A,read8(0x5D30));
LD658: if (!C) goto LD65C;
LD65A: B=nzv8(read8(0x00D9));
LD65C: A=nzv8(B);
LD65D: write8(0x0085,nzv8(read8(0x0085) & 0xDF));
LD660: if ((read8(0x00A2) & 0x04) == 0) goto LD670;
LD664: sub8(B,0x03);
LD666: if (!Z) goto LD670;
LD668: test8(read8(0x0197));
LD66B: if (Z) goto LD670;
LD66D: write8(0x0085,nzv8(read8(0x0085) | 0x20));
LD670: call_resident(0xE562,0xD673);
LD673: write8(0x0083,nzv8(read8(0x0083) & 0xF6));
LD676: B=nzv8(read8(0x0103));
LD679: if (Z) goto LD68E;
LD67B: B=dec8(B);
LD67C: sub8(B,0x03);
LD67E: if (C || Z) goto LD686;
LD680: B=nzv8(0x04);
LD682: write8(0x0103,nzv8(B));
LD685: B=dec8(B);
LD686: A=nzv8(0xFF);
LD688: write8(0x0187,nzv8(A));
LD68B: A=nzv8(B);
LD68C: goto LD69C;
LD68E: sub8(A,read8(0x00D9));
LD690: if (Z) goto LD69E;
LD692: if (C) goto LD699;
LD694: write8(0x0083,nzv8(read8(0x0083) | 0x01));
LD697: goto LD69C;
LD699: write8(0x0083,nzv8(read8(0x0083) | 0x08));
LD69C: write8(0x00D9,nzv8(A));
LD69E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D5B7  13 99 08 02  BRCLR
 * D5BB  C6 01  LDAB
 * D5BD  13 99 01 14  BRCLR
 * D5C1  D1 D9  CMPB
 * D5C3  23 06  BLS
 * D5C5  C1 01  CMPB
 * D5C7  23 0C  BLS
 * D5C9  20 08  BRA
 * D5CB  D1 D9  CMPB
 * D5CD  24 06  BCC
 * D5CF  C1 01  CMPB
 * D5D1  24 02  BCC
 * D5D3  D6 D9  LDAB
 * D5D5  13 99 01 0D  BRCLR
 * D5D9  C1 01  CMPB
 * D5DB  26 09  BNE
 * D5DD  96 D7  LDAA
 * D5DF  B1 5D 39  CMPA
 * D5E2  25 02  BCS
 * D5E4  C6 03  LDAB
 * D5E6  12 98 08 04  BRSET
 * D5EA  13 99 02 02  BRCLR
 * D5EE  C6 01  LDAB
 * D5F0  15 83 24  BCLR
 * D5F3  D1 D9  CMPB
 * D5F5  27 0A  BEQ
 * D5F7  25 05  BCS
 * D5F9  14 83 04  BSET
 * D5FC  20 03  BRA
 * D5FE  14 83 20  BSET
 * D601  13 83 20 12  BRCLR
 * D605  96 D9  LDAA
 * D607  81 02  CMPA
 * D609  26 0C  BNE
 * D60B  12 83 40 14  BRSET
 * D60F  14 83 40  BSET
 * D612  15 83 80  BCLR
 * D615  20 0C  BRA
 * D617  15 83 40  BCLR
 * D61A  B6 01 35  LDAA
 * D61D  4C  INCA
 * D61E  27 03  BEQ
 * D620  B7 01 35  STAA
 * D623  12 83 04 35  BRSET
 * D627  13 83 20 31  BRCLR
 * D62B  96 D9  LDAA
 * D62D  81 03  CMPA
 * D62F  26 03  BNE
 * D631  7F 01 35  CLR
 * D634  13 83 40 1A  BRCLR
 * D638  B6 01 35  LDAA
 * D63B  B1 5D 32  CMPA
 * D63E  23 12  BLS
 * D640  B1 5D 33  CMPA
 * D643  24 0D  BCC
 * D645  B6 01 18  LDAA
 * D648  26 08  BNE
 * D64A  B6 01 34  LDAA
 * D64D  B1 5D 31  CMPA
 * D650  25 08  BCS
 * D652  B6 01 25  LDAA
 * D655  B1 5D 30  CMPA
 * D658  24 02  BCC
 * D65A  D6 D9  LDAB
 * D65C  17  TBA
 * D65D  15 85 20  BCLR
 * D660  13 A2 04 0C  BRCLR
 * D664  C1 03  CMPB
 * D666  26 08  BNE
 * D668  7D 01 97  TST
 * D66B  27 03  BEQ
 * D66D  14 85 20  BSET
 * D670  BD E5 62  JSR
 * D673  15 83 09  BCLR
 * D676  F6 01 03  LDAB
 * D679  27 13  BEQ
 * D67B  5A  DECB
 * D67C  C1 03  CMPB
 * D67E  23 06  BLS
 * D680  C6 04  LDAB
 * D682  F7 01 03  STAB
 * D685  5A  DECB
 * D686  86 FF  LDAA
 * D688  B7 01 87  STAA
 * D68B  17  TBA
 * D68C  20 0E  BRA
 * D68E  91 D9  CMPA
 * D690  27 0C  BEQ
 * D692  25 05  BCS
 * D694  14 83 01  BSET
 * D697  20 03  BRA
 * D699  14 83 08  BSET
 * D69C  97 D9  STAA
 * D69E  39  RTS
 */
