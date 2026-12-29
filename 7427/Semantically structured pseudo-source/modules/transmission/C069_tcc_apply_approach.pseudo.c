/* BMHM $31 — $C069–$C100.
 * Choose the base and rate, preserve the extra low-byte step, and admit convergence by slip timer or upper limit.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_apply_approach_C069() {
LC069: if ((read8(0x0089) & 0x20) == 0x20) goto LC0DE;
LC06D: X=nzv16(0xC35E);
LC070: A=nzv8(read8(0x007F));
LC072: B=nzv8(read8(0x00D9));
LC074: call_resident(0xD8FE,0xC077);
LC077: if (!C) goto LC07C;
LC079: X=nzv16(0x6DB3);
LC07C: Y=nzv16(0x010B);
LC080: call_resident(0xC271,0xC083);
LC083: A=nzv8(read8(0x0110));
LC086: if (!Z) goto LC09C;
LC088: X=nzv16(0xC3A2);
LC08B: B=nzv8(read8(0x00D9));
LC08D: A=nzv8(read8(0x007F));
LC08F: call_resident(0xD8FE,0xC092);
LC092: if (!C) goto LC097;
LC094: X=nzv16(0x6E08);
LC097: A=nzv8(read8(0x00B2));
LC099: call_resident(0xF4C1,0xC09C);
LC09C: B=nzv8(0x08);
LC09E: D=u16(A*B); C=bit(D,7);
LC09F: write8(0x018F,nzv8(A));
LC0A2: B=add8(B,read8(0x018F));
LC0A5: B=add8(B,read8(0x0127));
LC0A8: if (!C) goto LC0AB;
LC0AA: B=inc8(B);
LC0AB: A=add8(A,read8(0x0126),C);
LC0AE: if (!C) goto LC0B3;
LC0B0: D=nzv16(0xFFFF);
LC0B3: sub16(D,read16(0x00F1));
LC0B6: if (!C) goto LC0BA;
LC0B8: D=nzv16(read16(0x00F1));
LC0BA: write16(0x00F3,nzv16(D));
LC0BC: X=nzv16(read16(0x00ED));
LC0BE: sub16(X,read16(0x6AD9));
LC0C1: if (C || Z) goto LC0C9;
LC0C3: A=nzv8(0x01);
LC0C5: write8(0x00E7,nzv8(A));
LC0C7: goto LC0D3;
LC0C9: sub16(X,read16(0x6ADB));
LC0CC: if (!C) goto LC0D3;
LC0CE: write8(0x00E7,dec8(read8(0x00E7)));
LC0D1: if (Z) goto LC0E0;
LC0D3: D=nzv16(read16(0x00F3));
LC0D5: sub16(D,read16(0x0129));
LC0D9: if (!C) goto LC0E0;
LC0DB: transfer(0xC23F);
LC0DE: transfer(0xC103);
LC0E0: A=nzv8(read8(0x012D));
LC0E3: write8(0x00E6,nzv8(A));
LC0E5: write8(0x0089,nzv8(read8(0x0089) | 0x20));
LC0E8: X=nzv16(0x6E3B);
LC0EB: Y=nzv16(0x010F);
LC0EF: call_resident(0xC271,0xC0F2);
LC0F2: A=clear8();
LC0F3: write8(0x00F6,nzv8(A));
LC0F5: write8(0x012D,nzv8(A));
LC0F8: A=nzv8(read8(u16(X+0x11)));
LC0FA: write8(0x00EA,nzv8(A));
LC0FC: A=nzv8(read8(u16(X+0x16)));
LC0FE: write8(0x00F5,nzv8(A));
LC100: transfer(0xC23F);
}

/* Exact reviewed PC/byte anchors:
 * C069  12 89 20 71  BRSET
 * C06D  CE C3 5E  LDX
 * C070  96 7F  LDAA
 * C072  D6 D9  LDAB
 * C074  BD D8 FE  JSR
 * C077  24 03  BCC
 * C079  CE 6D B3  LDX
 * C07C  18 CE 01 0B  LDY
 * C080  BD C2 71  JSR
 * C083  B6 01 10  LDAA
 * C086  26 14  BNE
 * C088  CE C3 A2  LDX
 * C08B  D6 D9  LDAB
 * C08D  96 7F  LDAA
 * C08F  BD D8 FE  JSR
 * C092  24 03  BCC
 * C094  CE 6E 08  LDX
 * C097  96 B2  LDAA
 * C099  BD F4 C1  JSR
 * C09C  C6 08  LDAB
 * C09E  3D  MUL
 * C09F  B7 01 8F  STAA
 * C0A2  FB 01 8F  ADDB
 * C0A5  FB 01 27  ADDB
 * C0A8  24 01  BCC
 * C0AA  5C  INCB
 * C0AB  B9 01 26  ADCA
 * C0AE  24 03  BCC
 * C0B0  CC FF FF  LDD
 * C0B3  1A 93 F1  CPD
 * C0B6  24 02  BCC
 * C0B8  DC F1  LDD
 * C0BA  DD F3  STD
 * C0BC  DE ED  LDX
 * C0BE  BC 6A D9  CPX
 * C0C1  23 06  BLS
 * C0C3  86 01  LDAA
 * C0C5  97 E7  STAA
 * C0C7  20 0A  BRA
 * C0C9  BC 6A DB  CPX
 * C0CC  24 05  BCC
 * C0CE  7A 00 E7  DEC
 * C0D1  27 0D  BEQ
 * C0D3  DC F3  LDD
 * C0D5  1A B3 01 29  CPD
 * C0D9  24 05  BCC
 * C0DB  7E C2 3F  JMP
 * C0DE  20 23  BRA
 * C0E0  B6 01 2D  LDAA
 * C0E3  97 E6  STAA
 * C0E5  14 89 20  BSET
 * C0E8  CE 6E 3B  LDX
 * C0EB  18 CE 01 0F  LDY
 * C0EF  BD C2 71  JSR
 * C0F2  4F  CLRA
 * C0F3  97 F6  STAA
 * C0F5  B7 01 2D  STAA
 * C0F8  A6 11  LDAA
 * C0FA  97 EA  STAA
 * C0FC  A6 16  LDAA
 * C0FE  97 F5  STAA
 * C100  7E C2 3F  JMP
 */
