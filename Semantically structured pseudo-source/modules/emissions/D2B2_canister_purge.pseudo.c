/* BMHM $31 — $D2B2–$D3AF.
 * Use phase-bit early return and hot-start priority. Preserve the retained multiplier, delay, repeated load samples and duty publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state canister_purge_D2B2() {
LD2B2: if ((read8(0x0002) & 0x10) == 0) goto LD2B9;
LD2B6: goto LD3AF;
LD2B9: A=nzv8(read8(0x400C));
LD2BC: nzv8(A & 0x80);
LD2BE: if (Z) goto LD2F3;
LD2C0: A=nzv8(read8(0x0006));
LD2C2: sub8(A,read8(0x402C));
LD2C5: if (C || Z) goto LD2D7;
LD2C7: D=nzv16(read16(0x00FD));
LD2C9: sub16(D,read16(0x402D));
LD2CD: if (!C && !Z) goto LD2D7;
LD2CF: A=nzv8(0xFF);
LD2D1: write8(0x01D6,nzv8(A));
LD2D4: goto LD3A4;
LD2D7: if ((read8(0x0046) & 0x08) == 0x08) goto LD2F3;
LD2DB: A=nzv8(read8(0x0006));
LD2DD: sub8(A,read8(0x402B));
LD2E0: if (C || Z) goto LD2F3;
LD2E2: X=nzv16(0x4030);
LD2E5: if ((read8(0x0041) & 0x80) == 0) goto LD2EC;
LD2E9: X=nzv16(0x4033);
LD2EC: B=nzv8(read8(0x0284));
LD2EF: sub8(B,read8(X));
LD2F1: if (!C) goto LD307;
LD2F3: clear_memory8(0x01D6);
LD2F6: clear_memory8(0x01D8);
LD2F9: A=nzv8(read8(0x0284));
LD2FC: sub8(A,read8(0x402F));
LD2FF: if (!C) goto LD304;
LD301: clear_memory8(0x01D7);
LD304: goto LD3A4;
LD307: B=nzv8(read8(0x01D9));
LD30A: sub8(B,read8(u16(X+0x02)));
LD30C: if (C) goto LD2F3;
LD30E: B=nzv8(read8(0x0257));
LD311: sub8(B,read8(u16(X+0x01)));
LD313: if (C) goto LD2F3;
LD315: X=nzv16(0x4058);
LD318: B=nzv8(read8(0x0247));
LD31B: X=u16(X+B);
LD31C: A=nzv8(read8(X));
LD31E: if (Z) goto LD2F3;
LD320: if ((read8(0x003E) & 0x80) == 0) goto LD366;
LD324: B=nzv8(read8(0x01C9));
LD327: sub8(B,read8(0x4024));
LD32A: if (!C && !Z) goto LD361;
LD32C: A=nzv8(read8(0x0005));
LD32E: nzv8(A & 0xC0);
LD330: if (!Z) goto LD361;
LD332: B=nzv8(read8(0x01D8));
LD335: sub8(B,read8(0x4025));
LD338: if (!C) goto LD33F;
LD33A: write8(0x01D8,inc8(read8(0x01D8)));
LD33D: goto LD381;
LD33F: A=nzv8(read8(0x01D7));
LD342: B=nzv8(read8(0x020F));
LD345: sub8(B,read8(0x4026));
LD348: if (!C) goto LD357;
LD34A: sub8(B,read8(0x4027));
LD34D: if (!C) goto LD361;
LD34F: A=sub8(A,read8(0x402A));
LD352: if (!C) goto LD35E;
LD354: A=clear8();
LD355: goto LD35E;
LD357: A=add8(A,read8(0x4029));
LD35A: if (!C) goto LD35E;
LD35C: A=nzv8(0xFF);
LD35E: write8(0x01D7,nzv8(A));
LD361: clear_memory8(0x01D8);
LD364: goto LD381;
LD366: X=nzv16(0x4047);
LD369: A=nzv8(read8(0x0232));
LD36C: call_resident(0xF4C1,0xD36F);
LD36F: B=nzv8(read8(0x4028));
LD372: D=u16(A*B); C=bit(D,7);
LD373: D=add16(D,0x0040);
LD376: D=asld(D);
LD377: if (!C) goto LD37C;
LD379: D=nzv16(0xFFFF);
LD37C: write8(0x01D6,nzv8(A));
LD37F: goto LD3A4;
LD381: X=nzv16(0x4036);
LD384: A=nzv8(read8(0x0232));
LD387: call_resident(0xF4C1,0xD38A);
LD38A: B=nzv8(read8(0x01D7));
LD38D: D=u16(A*B); C=bit(D,7);
LD38E: A=add8(A,0x00,C);
LD390: write8(0x01D6,nzv8(A));
LD393: X=nzv16(0x4047);
LD396: A=nzv8(read8(0x0232));
LD399: call_resident(0xF4C1,0xD39C);
LD39C: sub8(A,read8(0x01D6));
LD39F: if (C || Z) goto LD3A4;
LD3A1: write8(0x01D6,nzv8(A));
LD3A4: write8(0x0041,nzv8(read8(0x0041) & 0x7F));
LD3A7: A=nzv8(read8(0x01D6));
LD3AA: if (Z) goto LD3AF;
LD3AC: write8(0x0041,nzv8(read8(0x0041) | 0x80));
LD3AF: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D2B2  13 02 10 03  BRCLR
 * D2B6  7E D3 AF  JMP
 * D2B9  B6 40 0C  LDAA
 * D2BC  85 80  BITA
 * D2BE  27 33  BEQ
 * D2C0  96 06  LDAA
 * D2C2  B1 40 2C  CMPA
 * D2C5  23 10  BLS
 * D2C7  DC FD  LDD
 * D2C9  1A B3 40 2D  CPD
 * D2CD  22 08  BHI
 * D2CF  86 FF  LDAA
 * D2D1  B7 01 D6  STAA
 * D2D4  7E D3 A4  JMP
 * D2D7  12 46 08 18  BRSET
 * D2DB  96 06  LDAA
 * D2DD  B1 40 2B  CMPA
 * D2E0  23 11  BLS
 * D2E2  CE 40 30  LDX
 * D2E5  13 41 80 03  BRCLR
 * D2E9  CE 40 33  LDX
 * D2EC  F6 02 84  LDAB
 * D2EF  E1 00  CMPB
 * D2F1  24 14  BCC
 * D2F3  7F 01 D6  CLR
 * D2F6  7F 01 D8  CLR
 * D2F9  B6 02 84  LDAA
 * D2FC  B1 40 2F  CMPA
 * D2FF  24 03  BCC
 * D301  7F 01 D7  CLR
 * D304  7E D3 A4  JMP
 * D307  F6 01 D9  LDAB
 * D30A  E1 02  CMPB
 * D30C  25 E5  BCS
 * D30E  F6 02 57  LDAB
 * D311  E1 01  CMPB
 * D313  25 DE  BCS
 * D315  CE 40 58  LDX
 * D318  F6 02 47  LDAB
 * D31B  3A  ABX
 * D31C  A6 00  LDAA
 * D31E  27 D3  BEQ
 * D320  13 3E 80 42  BRCLR
 * D324  F6 01 C9  LDAB
 * D327  F1 40 24  CMPB
 * D32A  22 35  BHI
 * D32C  96 05  LDAA
 * D32E  85 C0  BITA
 * D330  26 2F  BNE
 * D332  F6 01 D8  LDAB
 * D335  F1 40 25  CMPB
 * D338  24 05  BCC
 * D33A  7C 01 D8  INC
 * D33D  20 42  BRA
 * D33F  B6 01 D7  LDAA
 * D342  F6 02 0F  LDAB
 * D345  F1 40 26  CMPB
 * D348  24 0D  BCC
 * D34A  F1 40 27  CMPB
 * D34D  24 12  BCC
 * D34F  B0 40 2A  SUBA
 * D352  24 0A  BCC
 * D354  4F  CLRA
 * D355  20 07  BRA
 * D357  BB 40 29  ADDA
 * D35A  24 02  BCC
 * D35C  86 FF  LDAA
 * D35E  B7 01 D7  STAA
 * D361  7F 01 D8  CLR
 * D364  20 1B  BRA
 * D366  CE 40 47  LDX
 * D369  B6 02 32  LDAA
 * D36C  BD F4 C1  JSR
 * D36F  F6 40 28  LDAB
 * D372  3D  MUL
 * D373  C3 00 40  ADDD
 * D376  05  ASLD
 * D377  24 03  BCC
 * D379  CC FF FF  LDD
 * D37C  B7 01 D6  STAA
 * D37F  20 23  BRA
 * D381  CE 40 36  LDX
 * D384  B6 02 32  LDAA
 * D387  BD F4 C1  JSR
 * D38A  F6 01 D7  LDAB
 * D38D  3D  MUL
 * D38E  89 00  ADCA
 * D390  B7 01 D6  STAA
 * D393  CE 40 47  LDX
 * D396  B6 02 32  LDAA
 * D399  BD F4 C1  JSR
 * D39C  B1 01 D6  CMPA
 * D39F  23 03  BLS
 * D3A1  B7 01 D6  STAA
 * D3A4  15 41 80  BCLR
 * D3A7  B6 01 D6  LDAA
 * D3AA  27 03  BEQ
 * D3AC  14 41 80  BSET
 * D3AF  39  RTS
 */
