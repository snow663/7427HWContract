/* BMHM $31 — $B4B2–$B56A.
 * Accumulate qualifier reasons in existing flags, including the separate reaction call and the reverse/hot reasons.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_learning_reasons_B4B2() {
LB4B2: A=nzv8(read8(0x0090));
LB4B4: X=nzv16(0x68B8);
LB4B7: B=nzv8(read8(0x00D9));
LB4B9: B=dec8(B);
LB4BA: X=u16(X+B);
LB4BB: if ((read8(0x008E) & 0x04) == 0) goto LB4C1;
LB4BF: A=nzv8(A | 0x08);
LB4C1: Y=nzv16(0x68A8);
LB4C5: if ((read8(Y) & 0x01) == 0) goto LB4D3;
LB4CA: B=nzv8(read8(0x00DA));
LB4CC: sub8(B,read8(u16(X+0xEF)));
LB4CE: if (C || Z) goto LB4D3;
LB4D0: write8(0x0091,nzv8(read8(0x0091) | 0x80));
LB4D3: B=nzv8(read8(0x00DC));
LB4D5: sub8(B,read8(u16(X+0x16)));
LB4D7: if (C || Z) goto LB4DB;
LB4D9: A=nzv8(A | 0x20);
LB4DB: B=nzv8(read8(0x00B2));
LB4DD: sub8(B,read8(u16(X+0x03)));
LB4DF: if (C || Z) goto LB4E5;
LB4E1: sub8(B,read8(u16(X+0x06)));
LB4E3: if (C || Z) goto LB4E7;
LB4E5: A=nzv8(A | 0x04);
LB4E7: X=nzv16(0x68B8);
LB4EA: B=sub8(B,read8(0x0195));
LB4ED: if (!C) goto LB4F0;
LB4EF: B=neg8(B);
LB4F0: sub8(B,read8(u16(X+0x09)));
LB4F2: if (C) goto LB4F6;
LB4F4: A=nzv8(A | 0x80);
LB4F6: if ((read8(0x009F) & 0x04) == 0x04) goto LB507;
LB4FA: Y=nzv16(0x68A8);
LB4FE: if ((read8(Y) & 0x04) == 0) goto LB509;
LB503: if ((read8(0x009F) & 0x02) == 0) goto LB509;
LB507: A=nzv8(A | 0x01);
LB509: B=nzv8(read8(0x00B5));
LB50B: sub8(B,read8(u16(X+0x01)));
LB50D: if (C || Z) goto LB513;
LB50F: sub8(B,read8(u16(X+0x02)));
LB511: if (C) goto LB515;
LB513: A=nzv8(A | 0x02);
LB515: if ((read8(0x00A2) & 0x03) == 0) goto LB51B;
LB519: A=nzv8(A | 0x10);
LB51B: B=nzv8(read8(X));
LB51D: sub8(B,read8(0x00DB));
LB51F: if (!Z) goto LB527;
LB521: sub8(B,read8(0x00DA));
LB523: if (C || Z) goto LB527;
LB525: A=nzv8(A | 0x40);
LB527: write8(0x0090,nzv8(A));
LB529: push16(X);
LB52A: call_resident(0xE654,0xB52D);
LB52D: X=pull16();
LB52E: A=nzv8(read8(0x0091));
LB530: if ((read8(0x0098) & 0x10) == 0) goto LB536;
LB534: A=nzv8(A | 0x08);
LB536: B=nzv8(read8(0x00D9));
LB538: B=dec8(B);
LB539: X=u16(X+B);
LB53A: B=nzv8(read8(0x0188));
LB53D: sub8(B,read8(u16(X+0x0A)));
LB53F: if (!C) goto LB543;
LB541: A=nzv8(A | 0x01);
LB543: B=nzv8(read8(0x00A1));
LB545: sub8(B,read8(u16(X+0x0D)));
LB547: if (!C) goto LB54B;
LB549: A=nzv8(A | 0x02);
LB54B: B=nzv8(read8(0x00D7));
LB54D: B=sub8(B,read8(0x0187));
LB550: if (!N) goto LB553;
LB552: B=neg8(B);
LB553: sub8(B,read8(u16(X+0x10)));
LB555: if (C || Z) goto LB559;
LB557: A=nzv8(A | 0x04);
LB559: write8(0x0091,nzv8(A));
LB55B: A=clear8();
LB55C: if ((read8(0x009C) & 0x20) == 0) goto LB562;
LB560: A=nzv8(A | 0x01);
LB562: if ((read8(0x0087) & 0x02) == 0) goto LB568;
LB566: A=nzv8(A | 0x02);
LB568: write8(0x0092,nzv8(A));
LB56A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B4B2  96 90  LDAA
 * B4B4  CE 68 B8  LDX
 * B4B7  D6 D9  LDAB
 * B4B9  5A  DECB
 * B4BA  3A  ABX
 * B4BB  13 8E 04 02  BRCLR
 * B4BF  8A 08  ORAA
 * B4C1  18 CE 68 A8  LDY
 * B4C5  18 1F 00 01 09  BRCLR
 * B4CA  D6 DA  LDAB
 * B4CC  E1 EF  CMPB
 * B4CE  23 03  BLS
 * B4D0  14 91 80  BSET
 * B4D3  D6 DC  LDAB
 * B4D5  E1 16  CMPB
 * B4D7  23 02  BLS
 * B4D9  8A 20  ORAA
 * B4DB  D6 B2  LDAB
 * B4DD  E1 03  CMPB
 * B4DF  23 04  BLS
 * B4E1  E1 06  CMPB
 * B4E3  23 02  BLS
 * B4E5  8A 04  ORAA
 * B4E7  CE 68 B8  LDX
 * B4EA  F0 01 95  SUBB
 * B4ED  24 01  BCC
 * B4EF  50  NEGB
 * B4F0  E1 09  CMPB
 * B4F2  25 02  BCS
 * B4F4  8A 80  ORAA
 * B4F6  12 9F 04 0D  BRSET
 * B4FA  18 CE 68 A8  LDY
 * B4FE  18 1F 00 04 06  BRCLR
 * B503  13 9F 02 02  BRCLR
 * B507  8A 01  ORAA
 * B509  D6 B5  LDAB
 * B50B  E1 01  CMPB
 * B50D  23 04  BLS
 * B50F  E1 02  CMPB
 * B511  25 02  BCS
 * B513  8A 02  ORAA
 * B515  13 A2 03 02  BRCLR
 * B519  8A 10  ORAA
 * B51B  E6 00  LDAB
 * B51D  D1 DB  CMPB
 * B51F  26 06  BNE
 * B521  D1 DA  CMPB
 * B523  23 02  BLS
 * B525  8A 40  ORAA
 * B527  97 90  STAA
 * B529  3C  PSHX
 * B52A  BD E6 54  JSR
 * B52D  38  PULX
 * B52E  96 91  LDAA
 * B530  13 98 10 02  BRCLR
 * B534  8A 08  ORAA
 * B536  D6 D9  LDAB
 * B538  5A  DECB
 * B539  3A  ABX
 * B53A  F6 01 88  LDAB
 * B53D  E1 0A  CMPB
 * B53F  24 02  BCC
 * B541  8A 01  ORAA
 * B543  D6 A1  LDAB
 * B545  E1 0D  CMPB
 * B547  24 02  BCC
 * B549  8A 02  ORAA
 * B54B  D6 D7  LDAB
 * B54D  F0 01 87  SUBB
 * B550  2A 01  BPL
 * B552  50  NEGB
 * B553  E1 10  CMPB
 * B555  23 02  BLS
 * B557  8A 04  ORAA
 * B559  97 91  STAA
 * B55B  4F  CLRA
 * B55C  13 9C 20 02  BRCLR
 * B560  8A 01  ORAA
 * B562  13 87 02 02  BRCLR
 * B566  8A 02  ORAA
 * B568  97 92  STAA
 * B56A  39  RTS
 */
