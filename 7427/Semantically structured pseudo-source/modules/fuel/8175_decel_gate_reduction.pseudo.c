/* BMHM $31 — $8175–$824A.
 * Preserve the qualified delay, recovery additions and direct $821D
 * reduction entry that bypasses these gates.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state decel_gate_reduction_8175() {
L8175: A=nzv8(read8(0x0006));
L8177: sub8(A,read8(0x4944));
L817A: if (!C) goto L817F;
L817C: transfer(0x824D);
L817F: if ((read8(0x0041) & 0x20) == 0x20) goto L81E7;
L8183: B=nzv8(read8(0x006F));
L8185: nzv8(B & 0x24);
L8187: if (!Z) goto L81A1;
L8189: B=nzv8(0x20);
L818B: A=nzv8(read8(0x0062));
L818D: X=nzv16(0x4C94);
L8190: call_resident(0xF49A,0x8193);
L8193: sub8(A,read8(0x01D9));
L8196: if (!C && !Z) goto L81A1;
L8198: if ((read8(0x0046) & 0x08) == 0) goto L81FD;
L819C: write8(0x003E,nzv8(read8(0x003E) | 0x01));
L819F: goto L81FD;
L81A1: A=nzv8(read8(0x0065));
L81A3: A=sub8(A,read8(0x0063));
L81A5: if (C || Z) goto L81AC;
L81A7: sub8(A,read8(0x4945));
L81AA: if (!C && !Z) goto L81E7;
L81AC: B=nzv8(read8(0x006F));
L81AE: nzv8(B & 0x48);
L81B0: if (!Z) goto L81D5;
L81B2: A=nzv8(read8(0x01CA));
L81B5: sub8(A,read8(0x4946));
L81B8: if (!C && !Z) goto L81E7;
L81BA: A=nzv8(read8(0x01CF));
L81BD: B=nzv8(read8(0x400E));
L81C0: nzv8(B & 0x02);
L81C2: if (!Z) goto L81C7;
L81C4: A=nzv8(read8(0x01C0));
L81C7: sub8(A,read8(0x493D));
L81CA: if (C) goto L81D5;
L81CC: if ((read8(0x0046) & 0x08) == 0) goto L8200;
L81D0: sub8(A,read8(0x493E));
L81D3: if (!C) goto L8200;
L81D5: A=nzv8(read8(0x0243));
L81D8: if ((read8(0x0046) & 0x08) == 0x08) goto L81E3;
L81DC: A=add8(A,read8(0x493A));
L81DF: if (!C) goto L81E3;
L81E1: A=nzv8(0xFF);
L81E3: sub8(A,read8(0x0062));
L81E5: if (C) goto L8205;
L81E7: A=nzv8(read8(0x0245));
L81EA: if (Z) goto L81FD;
L81EC: D=nzv16(read16(0x023A));
L81EF: D=add16(D,read16(0x493F));
L81F2: if (!C) goto L81F7;
L81F4: D=nzv16(0x7FFF);
L81F7: write16(0x023A,nzv16(D));
L81FA: write8(0x003D,nzv8(read8(0x003D) | 0x80));
L81FD: clear_memory8(0x0245);
L8200: A=nzv8(read8(0x4941));
L8203: goto L8242;
L8205: if ((read8(0x0016) & 0x10) == 0x10) goto L8218;
L8209: A=nzv8(read8(0x493B));
L820C: if ((read8(0x0046) & 0x08) == 0) goto L8213;
L8210: A=nzv8(read8(0x493C));
L8213: sub8(A,read8(0x0284));
L8216: if (!C && !Z) goto L81E7;
L8218: A=nzv8(read8(0x0246));
L821B: if (!Z) goto L823B;

L821D: write8(0x0046,nzv8(read8(0x0046) | 0x08));
L8220: A=nzv8(read8(0x4942));
L8223: write8(0x0245,nzv8(A));
L8226: write8(0x003D,nzv8(read8(0x003D) | 0x10));
L8229: A=nzv8(read8(0x0244));
L822C: A=sub8(A,read8(0x4943));
L822F: if (!C) goto L8232;
L8231: A=clear8();
L8232: write8(0x0244,nzv8(A));
L8235: call_resident(0x80FC,0x8238);
L8238: transfer(0x82ED);
L823B: B=nzv8(read8(0x0002));
L823D: B=nzv8(B & 0x0E);
L823F: if (!Z) goto L8242;
L8241: A=dec8(A);
L8242: write8(0x0246,nzv8(A));
L8245: A=nzv8(read8(0x0245));
L8248: if (Z) transfer(0x824D);
L824A: write8(0x0245,dec8(read8(0x0245)));
    transfer(0x824D); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8175  96 06  LDAA
 * 8177  B1 49 44  CMPA
 * 817A  24 03  BCC
 * 817C  7E 82 4D  JMP
 * 817F  12 41 20 64  BRSET
 * 8183  D6 6F  LDAB
 * 8185  C5 24  BITB
 * 8187  26 18  BNE
 * 8189  C6 20  LDAB
 * 818B  96 62  LDAA
 * 818D  CE 4C 94  LDX
 * 8190  BD F4 9A  JSR
 * 8193  B1 01 D9  CMPA
 * 8196  22 09  BHI
 * 8198  13 46 08 61  BRCLR
 * 819C  14 3E 01  BSET
 * 819F  20 5C  BRA
 * 81A1  96 65  LDAA
 * 81A3  90 63  SUBA
 * 81A5  23 05  BLS
 * 81A7  B1 49 45  CMPA
 * 81AA  22 3B  BHI
 * 81AC  D6 6F  LDAB
 * 81AE  C5 48  BITB
 * 81B0  26 23  BNE
 * 81B2  B6 01 CA  LDAA
 * 81B5  B1 49 46  CMPA
 * 81B8  22 2D  BHI
 * 81BA  B6 01 CF  LDAA
 * 81BD  F6 40 0E  LDAB
 * 81C0  C5 02  BITB
 * 81C2  26 03  BNE
 * 81C4  B6 01 C0  LDAA
 * 81C7  B1 49 3D  CMPA
 * 81CA  25 09  BCS
 * 81CC  13 46 08 30  BRCLR
 * 81D0  B1 49 3E  CMPA
 * 81D3  24 2B  BCC
 * 81D5  B6 02 43  LDAA
 * 81D8  12 46 08 07  BRSET
 * 81DC  BB 49 3A  ADDA
 * 81DF  24 02  BCC
 * 81E1  86 FF  LDAA
 * 81E3  91 62  CMPA
 * 81E5  25 1E  BCS
 * 81E7  B6 02 45  LDAA
 * 81EA  27 11  BEQ
 * 81EC  FC 02 3A  LDD
 * 81EF  F3 49 3F  ADDD
 * 81F2  24 03  BCC
 * 81F4  CC 7F FF  LDD
 * 81F7  FD 02 3A  STD
 * 81FA  14 3D 80  BSET
 * 81FD  7F 02 45  CLR
 * 8200  B6 49 41  LDAA
 * 8203  20 3D  BRA
 * 8205  12 16 10 0F  BRSET
 * 8209  B6 49 3B  LDAA
 * 820C  13 46 08 03  BRCLR
 * 8210  B6 49 3C  LDAA
 * 8213  B1 02 84  CMPA
 * 8216  22 CF  BHI
 * 8218  B6 02 46  LDAA
 * 821B  26 1E  BNE
 * 821D  14 46 08  BSET
 * 8220  B6 49 42  LDAA
 * 8223  B7 02 45  STAA
 * 8226  14 3D 10  BSET
 * 8229  B6 02 44  LDAA
 * 822C  B0 49 43  SUBA
 * 822F  24 01  BCC
 * 8231  4F  CLRA
 * 8232  B7 02 44  STAA
 * 8235  BD 80 FC  JSR
 * 8238  7E 82 ED  JMP
 * 823B  D6 02  LDAB
 * 823D  C4 0E  ANDB
 * 823F  26 01  BNE
 * 8241  4A  DECA
 * 8242  B7 02 46  STAA
 * 8245  B6 02 45  LDAA
 * 8248  27 03  BEQ
 * 824A  7A 02 45  DEC
 */
