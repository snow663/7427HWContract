/* BMHM $31 — $A2B0–$A406.
 * Preserve follower and slow decay order. The later phase bit gates learning diagnostics and reset admission only.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_slow_A2B0() {
LA2B0: if ((read8(0x004F) & 0x80) == 0x80) goto LA2B7;
LA2B4: goto LA406;
LA2B7: call_resident(0x9CFD,0xA2BA);
LA2BA: A=nzv8(read8(0x087B));
LA2BD: if (Z) goto LA2DA;
LA2BF: B=nzv8(read8(0x087C));
LA2C2: if (Z) goto LA2C9;
LA2C4: write8(0x087C,dec8(read8(0x087C)));
LA2C7: if (!Z) goto LA2DA;
LA2C9: A=sub8(A,read8(0x4F31));
LA2CC: if (!C) goto LA2CF;
LA2CE: A=clear8();
LA2CF: write8(0x087B,nzv8(A));
LA2D2: if (Z) goto LA2D7;
LA2D4: A=nzv8(read8(0x4F30));
LA2D7: write8(0x087C,nzv8(A));
LA2DA: A=nzv8(read8(0x086B));
LA2DD: if (Z) goto LA2FA;
LA2DF: if ((read8(0x003F) & 0x40) == 0) goto LA2E6;
LA2E3: A=clear8();
LA2E4: goto LA2F7;
LA2E6: B=nzv8(read8(0x086C));
LA2E9: if (Z) goto LA2F0;
LA2EB: write8(0x086C,dec8(read8(0x086C)));
LA2EE: if (!Z) goto LA2FA;
LA2F0: B=nzv8(read8(0x4EB9));
LA2F3: write8(0x086C,nzv8(B));
LA2F6: A=dec8(A);
LA2F7: write8(0x086B,nzv8(A));
LA2FA: A=nzv8(read8(0x085C));
LA2FD: if (Z) goto LA32A;
LA2FF: if ((read8(0x003F) & 0x40) == 0) goto LA306;
LA303: A=clear8();
LA304: goto LA327;
LA306: B=nzv8(read8(0x085E));
LA309: if (Z) goto LA316;
LA30B: B=nzv8(read8(0x0002));
LA30D: nzv8(B & 0xF0);
LA30F: if (!Z) goto LA32A;
LA311: write8(0x085E,dec8(read8(0x085E)));
LA314: goto LA32A;
LA316: B=nzv8(read8(0x085D));
LA319: if (Z) goto LA320;
LA31B: write8(0x085D,dec8(read8(0x085D)));
LA31E: if (!Z) goto LA32A;
LA320: B=nzv8(read8(0x4EBB));
LA323: write8(0x085D,nzv8(B));
LA326: A=dec8(A);
LA327: write8(0x085C,nzv8(A));
LA32A: A=nzv8(read8(0x0036));
LA32C: nzv8(A & 0x02);
LA32E: if (Z) goto LA35C;
LA330: nzv8(A & 0x0C);
LA332: if (!Z) goto LA35C;
LA334: nzv8(A & 0x01);
LA336: if (!Z) goto LA34B;
LA338: A=nzv8(read8(0x02A9));
LA33B: A=add8(A,read8(0x4FC7));
LA33E: if (C) goto LA35C;
LA340: sub8(A,read8(0x02A7));
LA343: if (!C) goto LA35C;
LA345: B=clear8();
LA346: write16(0x02A7,nzv16(D));
LA349: goto LA35C;
LA34B: A=nzv8(read8(0x02AC));
LA34E: A=add8(A,read8(0x4FC8));
LA351: if (C) goto LA35C;
LA353: sub8(A,read8(0x02AA));
LA356: if (!C) goto LA35C;
LA358: B=clear8();
LA359: write16(0x02AA,nzv16(D));
LA35C: A=nzv8(read8(0x4E8F));
LA35F: nzv8(A & 0x04);
LA361: if (Z) goto LA398;
LA363: A=nzv8(read8(0x5B02));
LA366: nzv8(A & 0x04);
LA368: if (Z) goto LA398;
LA36A: if ((read8(0x0039) & 0x04) == 0x04) goto LA398;
LA36E: if ((read8(0x0039) & 0x03) == 0x03) goto LA374;
LA372: goto LA398;
LA374: A=nzv8(read8(0x02B1));
LA377: A=sub8(A,read8(0x02B2));
LA37A: if (C) goto LA381;
LA37C: sub8(A,read8(0x50D6));
LA37F: if (!C) goto LA38F;
LA381: if ((read8(0x0009) & 0x40) == 0x40) goto LA38A;
LA385: write8(0x0009,nzv8(read8(0x0009) | 0x40));
LA388: goto LA395;
LA38A: write8(0x0018,nzv8(read8(0x0018) | 0x04));
LA38D: goto LA395;
LA38F: write8(0x0018,nzv8(read8(0x0018) & 0xFB));
LA392: write8(0x0009,nzv8(read8(0x0009) & 0xBF));
LA395: write8(0x0039,nzv8(read8(0x0039) | 0x04));
LA398: if ((read8(0x0002) & 0x20) == 0x20) goto LA406;
LA39C: A=nzv8(read8(0x5B02));
LA39F: nzv8(A & 0x08);
LA3A1: if (Z) goto LA3E6;
LA3A3: if ((read8(0x0016) & 0x10) == 0x10) goto LA3E0;
LA3A7: if ((read8(0x0016) & 0x01) == 0x01) goto LA3E0;
LA3AB: if ((read8(0x0017) & 0x80) == 0x80) goto LA3E0;
LA3AF: if ((read8(0x003E) & 0x04) == 0x04) goto LA3E0;
LA3B3: if ((read8(0x0036) & 0x08) == 0) goto LA3E0;
LA3B7: if ((read8(0x0009) & 0x40) == 0x40) goto LA3E0;
LA3BB: X=nzv16(read16(0x02AD));
LA3BE: if (!Z) goto LA3E0;
LA3C0: X=nzv16(read16(0x02A3));
LA3C3: if (!Z) goto LA3E0;
LA3C5: B=nzv8(read8(0x0859));
LA3C8: sub8(B,read8(0x50C0));
LA3CB: if (C || Z) goto LA3E0;
LA3CD: B=nzv8(read8(0x088E));
LA3D0: sub8(B,read8(0x50C1));
LA3D3: if (!C && !Z) goto LA3DB;
LA3D5: B=inc8(B);
LA3D6: write8(0x088E,nzv8(B));
LA3D9: goto LA3E6;
LA3DB: write8(0x0018,nzv8(read8(0x0018) | 0x08));
LA3DE: goto LA3E6;
LA3E0: clear_memory8(0x088E);
LA3E3: write8(0x0018,nzv8(read8(0x0018) & 0xF7));
LA3E6: if ((read8(0x0009) & 0x01) == 0x01) goto LA406;
LA3EA: if ((read8(0x0009) & 0x04) == 0x04) goto LA406;
LA3EE: if ((read8(0x0044) & 0x10) == 0x10) goto LA3FA;
LA3F2: A=nzv8(read8(0x0284));
LA3F5: sub8(A,read8(0x4EB7));
LA3F8: if (C) goto LA406;
LA3FA: write8(0x0009,nzv8(read8(0x0009) | 0x01));
LA3FD: write8(0x0036,nzv8(read8(0x0036) & 0xE3));
LA400: A=clear8();
LA401: write8(0x0008,nzv8(A));
LA403: A=dec8(A);
LA404: write8(0x0007,nzv8(A));
LA406: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * A2B0  12 4F 80 03  BRSET
 * A2B4  7E A4 06  JMP
 * A2B7  BD 9C FD  JSR
 * A2BA  B6 08 7B  LDAA
 * A2BD  27 1B  BEQ
 * A2BF  F6 08 7C  LDAB
 * A2C2  27 05  BEQ
 * A2C4  7A 08 7C  DEC
 * A2C7  26 11  BNE
 * A2C9  B0 4F 31  SUBA
 * A2CC  24 01  BCC
 * A2CE  4F  CLRA
 * A2CF  B7 08 7B  STAA
 * A2D2  27 03  BEQ
 * A2D4  B6 4F 30  LDAA
 * A2D7  B7 08 7C  STAA
 * A2DA  B6 08 6B  LDAA
 * A2DD  27 1B  BEQ
 * A2DF  13 3F 40 03  BRCLR
 * A2E3  4F  CLRA
 * A2E4  20 11  BRA
 * A2E6  F6 08 6C  LDAB
 * A2E9  27 05  BEQ
 * A2EB  7A 08 6C  DEC
 * A2EE  26 0A  BNE
 * A2F0  F6 4E B9  LDAB
 * A2F3  F7 08 6C  STAB
 * A2F6  4A  DECA
 * A2F7  B7 08 6B  STAA
 * A2FA  B6 08 5C  LDAA
 * A2FD  27 2B  BEQ
 * A2FF  13 3F 40 03  BRCLR
 * A303  4F  CLRA
 * A304  20 21  BRA
 * A306  F6 08 5E  LDAB
 * A309  27 0B  BEQ
 * A30B  D6 02  LDAB
 * A30D  C5 F0  BITB
 * A30F  26 19  BNE
 * A311  7A 08 5E  DEC
 * A314  20 14  BRA
 * A316  F6 08 5D  LDAB
 * A319  27 05  BEQ
 * A31B  7A 08 5D  DEC
 * A31E  26 0A  BNE
 * A320  F6 4E BB  LDAB
 * A323  F7 08 5D  STAB
 * A326  4A  DECA
 * A327  B7 08 5C  STAA
 * A32A  96 36  LDAA
 * A32C  85 02  BITA
 * A32E  27 2C  BEQ
 * A330  85 0C  BITA
 * A332  26 28  BNE
 * A334  85 01  BITA
 * A336  26 13  BNE
 * A338  B6 02 A9  LDAA
 * A33B  BB 4F C7  ADDA
 * A33E  25 1C  BCS
 * A340  B1 02 A7  CMPA
 * A343  24 17  BCC
 * A345  5F  CLRB
 * A346  FD 02 A7  STD
 * A349  20 11  BRA
 * A34B  B6 02 AC  LDAA
 * A34E  BB 4F C8  ADDA
 * A351  25 09  BCS
 * A353  B1 02 AA  CMPA
 * A356  24 04  BCC
 * A358  5F  CLRB
 * A359  FD 02 AA  STD
 * A35C  B6 4E 8F  LDAA
 * A35F  85 04  BITA
 * A361  27 35  BEQ
 * A363  B6 5B 02  LDAA
 * A366  85 04  BITA
 * A368  27 2E  BEQ
 * A36A  12 39 04 2A  BRSET
 * A36E  12 39 03 02  BRSET
 * A372  20 24  BRA
 * A374  B6 02 B1  LDAA
 * A377  B0 02 B2  SUBA
 * A37A  25 05  BCS
 * A37C  B1 50 D6  CMPA
 * A37F  24 0E  BCC
 * A381  12 09 40 05  BRSET
 * A385  14 09 40  BSET
 * A388  20 0B  BRA
 * A38A  14 18 04  BSET
 * A38D  20 06  BRA
 * A38F  15 18 04  BCLR
 * A392  15 09 40  BCLR
 * A395  14 39 04  BSET
 * A398  12 02 20 6A  BRSET
 * A39C  B6 5B 02  LDAA
 * A39F  85 08  BITA
 * A3A1  27 43  BEQ
 * A3A3  12 16 10 39  BRSET
 * A3A7  12 16 01 35  BRSET
 * A3AB  12 17 80 31  BRSET
 * A3AF  12 3E 04 2D  BRSET
 * A3B3  13 36 08 29  BRCLR
 * A3B7  12 09 40 25  BRSET
 * A3BB  FE 02 AD  LDX
 * A3BE  26 20  BNE
 * A3C0  FE 02 A3  LDX
 * A3C3  26 1B  BNE
 * A3C5  F6 08 59  LDAB
 * A3C8  F1 50 C0  CMPB
 * A3CB  23 13  BLS
 * A3CD  F6 08 8E  LDAB
 * A3D0  F1 50 C1  CMPB
 * A3D3  22 06  BHI
 * A3D5  5C  INCB
 * A3D6  F7 08 8E  STAB
 * A3D9  20 0B  BRA
 * A3DB  14 18 08  BSET
 * A3DE  20 06  BRA
 * A3E0  7F 08 8E  CLR
 * A3E3  15 18 08  BCLR
 * A3E6  12 09 01 1C  BRSET
 * A3EA  12 09 04 18  BRSET
 * A3EE  12 44 10 08  BRSET
 * A3F2  B6 02 84  LDAA
 * A3F5  B1 4E B7  CMPA
 * A3F8  25 0C  BCS
 * A3FA  14 09 01  BSET
 * A3FD  15 36 1C  BCLR
 * A400  4F  CLRA
 * A401  97 08  STAA
 * A403  4A  DECA
 * A404  97 07  STAA
 * A406  39  RTS
 */
