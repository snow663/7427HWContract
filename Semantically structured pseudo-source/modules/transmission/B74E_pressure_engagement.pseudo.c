/* BMHM $31 — $B74E–$B833.
 * Keep entry/retention latches, deadband, wrapping hold additions and the separate surface inputs and stores.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_engagement_B74E() {
LB74E: B=nzv8(read8(0x00D7));
LB750: if ((read8(0x00A2) & 0x50) == 0) goto LB76A;
LB754: write8(0x008E,nzv8(read8(0x008E) & 0xCF));
LB757: sub8(B,read8(0x5F11));
LB75A: if (C) goto LB75F;
LB75C: transfer(0xB835);
LB75F: write8(0x008E,nzv8(read8(0x008E) & 0xFD));
LB762: X=nzv16(0x5FB8);
LB765: B=nzv8(read8(0x5F13));
LB768: goto LB7B6;
LB76A: sub8(B,read8(0x5F12));
LB76D: if (!C) goto LB779;
LB76F: if ((read8(0x00A2) & 0x0F) == 0) goto LB77E;
LB773: if ((read8(0x00A3) & 0x0F) == 0) goto LB789;
LB777: goto LB782;
LB779: write8(0x008E,nzv8(read8(0x008E) & 0xCF));
LB77C: goto LB75C;
LB77E: if ((read8(0x00A3) & 0x20) == 0) goto LB789;
LB782: if ((read8(0x008E) & 0x02) == 0x02) goto LB7E0;
LB786: transfer(0xB83B);
LB789: write8(0x008E,nzv8(read8(0x008E) | 0x02));
LB78C: if ((read8(0x00A2) & 0x20) == 0x20) goto LB7A4;
LB790: write8(0x008E,nzv8(read8(0x008E) & 0xEF));
LB793: write8(0x008E,nzv8(read8(0x008E) | 0x20));
LB796: A=nzv8(read8(0x5F0D));
LB799: write8(0x0141,nzv8(A));
LB79C: X=nzv16(0x5FB8);
LB79F: B=nzv8(read8(0x5F14));
LB7A2: goto LB7B6;
LB7A4: write8(0x008E,nzv8(read8(0x008E) | 0x10));
LB7A7: write8(0x008E,nzv8(read8(0x008E) & 0xDF));
LB7AA: A=nzv8(read8(0x5F0F));
LB7AD: write8(0x0141,nzv8(A));
LB7B0: X=nzv16(0x6043);
LB7B3: B=nzv8(read8(0x5F15));
LB7B6: write8(0x0140,nzv8(B));
LB7B9: D=nzv16(read16(0x00C2));
LB7BC: D=asld(D);
LB7BD: if (C) goto LB7C2;
LB7BF: D=asld(D);
LB7C0: if (!C) goto LB7C4;
LB7C2: A=nzv8(0xFF);
LB7C4: D=add16(D,0x0080);
LB7C7: A=sub8_with_borrow(A,0x00,C);
LB7C9: push8(A);
LB7CA: A=nzv8(read8(0x00B5));
LB7CC: B=nzv8(0x9A);
LB7CE: D=u16(A*B); C=bit(D,7);
LB7CF: A=add8(A,0x00,C);
LB7D1: sub8(A,0x70);
LB7D3: if (C || Z) goto LB7D7;
LB7D5: A=nzv8(0x70);
LB7D7: B=pull8();
LB7D8: call_resident(0xF4DE,0xB7DB);
LB7DB: A=sub8(A,0x80);
LB7DD: write8(0x0146,nzv8(A));
LB7E0: X=nzv16(0x60CE);
LB7E3: A=nzv8(read8(0x00B2));
LB7E5: B=nzv8(read8(0x00D7));
LB7E7: sub8(B,0x20);
LB7E9: if (C || Z) goto LB7ED;
LB7EB: B=nzv8(0x20);
LB7ED: B=asl8(B);
LB7EE: call_resident(0xF4DE,0xB7F1);
LB7F1: A=sub8(A,0x80);
LB7F3: A=add8(A,read8(0x0146));
LB7F6: if (!V) goto LB7FC;
LB7F8: A=nzv8(0x7F);
LB7FA: A=add8(A,0x00,C);
LB7FC: A=add8(A,0x80);
LB7FE: B=nzv8(read8(0x0141));
LB801: if (Z) goto LB81C;
LB803: if ((read8(0x008E) & 0x20) == 0) goto LB80C;
LB807: A=add8(A,read8(0x5F0E));
LB80A: goto LB813;
LB80C: if ((read8(0x008E) & 0x10) == 0) goto LB813;
LB810: A=add8(A,read8(0x5F10));
LB813: B=dec8(B);
LB814: write8(0x0141,nzv8(B));
LB817: write8(0x0144,nzv8(A));
LB81A: goto LB822;
LB81C: write8(0x0144,nzv8(A));
LB81F: write8(0x008E,nzv8(read8(0x008E) & 0xCF));
LB822: B=nzv8(read8(0x0144));
LB825: A=nzv8(read8(0x0145));
LB828: B=add8(B,read8(0x0140));
LB82B: if (C) goto LB830;
LB82D: sub8(A,B);
LB82E: if (N == V) transfer(0xB835);
LB830: A=nzv8(read8(0x0144));
LB833: transfer(0xB83B);
}

/* Exact reviewed PC/byte anchors:
 * B74E  D6 D7  LDAB
 * B750  13 A2 50 16  BRCLR
 * B754  15 8E 30  BCLR
 * B757  F1 5F 11  CMPB
 * B75A  25 03  BCS
 * B75C  7E B8 35  JMP
 * B75F  15 8E 02  BCLR
 * B762  CE 5F B8  LDX
 * B765  F6 5F 13  LDAB
 * B768  20 4C  BRA
 * B76A  F1 5F 12  CMPB
 * B76D  24 0A  BCC
 * B76F  13 A2 0F 0B  BRCLR
 * B773  13 A3 0F 12  BRCLR
 * B777  20 09  BRA
 * B779  15 8E 30  BCLR
 * B77C  20 DE  BRA
 * B77E  13 A3 20 07  BRCLR
 * B782  12 8E 02 5A  BRSET
 * B786  7E B8 3B  JMP
 * B789  14 8E 02  BSET
 * B78C  12 A2 20 14  BRSET
 * B790  15 8E 10  BCLR
 * B793  14 8E 20  BSET
 * B796  B6 5F 0D  LDAA
 * B799  B7 01 41  STAA
 * B79C  CE 5F B8  LDX
 * B79F  F6 5F 14  LDAB
 * B7A2  20 12  BRA
 * B7A4  14 8E 10  BSET
 * B7A7  15 8E 20  BCLR
 * B7AA  B6 5F 0F  LDAA
 * B7AD  B7 01 41  STAA
 * B7B0  CE 60 43  LDX
 * B7B3  F6 5F 15  LDAB
 * B7B6  F7 01 40  STAB
 * B7B9  FC 00 C2  LDD
 * B7BC  05  ASLD
 * B7BD  25 03  BCS
 * B7BF  05  ASLD
 * B7C0  24 02  BCC
 * B7C2  86 FF  LDAA
 * B7C4  C3 00 80  ADDD
 * B7C7  82 00  SBCA
 * B7C9  36  PSHA
 * B7CA  96 B5  LDAA
 * B7CC  C6 9A  LDAB
 * B7CE  3D  MUL
 * B7CF  89 00  ADCA
 * B7D1  81 70  CMPA
 * B7D3  23 02  BLS
 * B7D5  86 70  LDAA
 * B7D7  33  PULB
 * B7D8  BD F4 DE  JSR
 * B7DB  80 80  SUBA
 * B7DD  B7 01 46  STAA
 * B7E0  CE 60 CE  LDX
 * B7E3  96 B2  LDAA
 * B7E5  D6 D7  LDAB
 * B7E7  C1 20  CMPB
 * B7E9  23 02  BLS
 * B7EB  C6 20  LDAB
 * B7ED  58  ASLB
 * B7EE  BD F4 DE  JSR
 * B7F1  80 80  SUBA
 * B7F3  BB 01 46  ADDA
 * B7F6  28 04  BVC
 * B7F8  86 7F  LDAA
 * B7FA  89 00  ADCA
 * B7FC  8B 80  ADDA
 * B7FE  F6 01 41  LDAB
 * B801  27 19  BEQ
 * B803  13 8E 20 05  BRCLR
 * B807  BB 5F 0E  ADDA
 * B80A  20 07  BRA
 * B80C  13 8E 10 03  BRCLR
 * B810  BB 5F 10  ADDA
 * B813  5A  DECB
 * B814  F7 01 41  STAB
 * B817  B7 01 44  STAA
 * B81A  20 06  BRA
 * B81C  B7 01 44  STAA
 * B81F  15 8E 30  BCLR
 * B822  F6 01 44  LDAB
 * B825  B6 01 45  LDAA
 * B828  FB 01 40  ADDB
 * B82B  25 03  BCS
 * B82D  11  CBA
 * B82E  2C 05  BGE
 * B830  B6 01 44  LDAA
 * B833  20 06  BRA
 */
