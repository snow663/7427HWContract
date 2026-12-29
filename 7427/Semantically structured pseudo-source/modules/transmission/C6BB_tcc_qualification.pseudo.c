/* BMHM $31 — $C6BB–$C8B0.
 * Build both reason bytes and publish the limits before service dispatch. Preserve branch priority, descriptor fallback, and request-bit order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_qualification_C6BB() {
LC6BB: X=nzv16(0x6AB4);
LC6BE: D=nzv16(0x0000);
LC6C1: write16(0x008C,nzv16(D));
LC6C3: if ((read8(X) & 0x08) == 0) goto LC6D2;
LC6C7: if ((read8(0x00A2) & 0x03) == 0) goto LC6D2;
LC6CB: if ((read8(0x0087) & 0x02) == 0x02) goto LC6D2;
LC6CF: write8(0x008C,nzv8(read8(0x008C) | 0x01));
LC6D2: if ((read8(u16(X+0x01)) & 0x20) == 0) goto LC6DD;
LC6D6: if ((read8(0x00A2) & 0x04) == 0) goto LC6DD;
LC6DA: write8(0x008D,nzv8(read8(0x008D) | 0x10));
LC6DD: if ((read8(u16(X+0x01)) & 0x40) == 0) goto LC6E8;
LC6E1: if ((read8(0x00A2) & 0x08) == 0) goto LC6E8;
LC6E5: write8(0x008D,nzv8(read8(0x008D) | 0x20));
LC6E8: if ((read8(X) & 0x20) == 0) goto LC6FB;
LC6EC: A=nzv8(read8(u16(X+0x04)));
LC6EE: if ((read8(0x008B) & 0x01) == 0) goto LC6F4;
LC6F2: A=nzv8(read8(u16(X+0x05)));
LC6F4: sub8(A,read8(0x00B5));
LC6F6: if (C || Z) goto LC6FB;
LC6F8: write8(0x008C,nzv8(read8(0x008C) | 0x02));
LC6FB: if ((read8(X) & 0x40) == 0) goto LC70E;
LC6FF: A=nzv8(read8(u16(X+0x02)));
LC701: if ((read8(0x008B) & 0x01) == 0) goto LC707;
LC705: A=nzv8(read8(u16(X+0x03)));
LC707: sub8(A,read8(0x00A9));
LC709: if (C || Z) goto LC70E;
LC70B: write8(0x008C,nzv8(read8(0x008C) | 0x04));
LC70E: if ((read8(0x009C) & 0x01) == 0) goto LC715;
LC712: write8(0x008C,nzv8(read8(0x008C) | 0x08));
LC715: if ((read8(X) & 0x02) == 0) goto LC728;
LC719: A=nzv8(read8(0x018D));
LC71C: if (Z) goto LC728;
LC71E: if ((read8(0x0089) & 0x40) == 0) goto LC725;
LC722: write8(0x008B,nzv8(read8(0x008B) | 0x20));
LC725: write8(0x008C,nzv8(read8(0x008C) | 0x10));
LC728: if ((read8(X) & 0x01) == 0) goto LC734;
LC72C: A=nzv8(read8(0x018C));
LC72F: if (Z) goto LC734;
LC731: write8(0x008C,nzv8(read8(0x008C) | 0x20));
LC734: if ((read8(u16(X+0x01)) & 0x10) == 0) goto LC740;
LC738: A=nzv8(read8(0x0124));
LC73B: if (Z) goto LC740;
LC73D: write8(0x008D,nzv8(read8(0x008D) | 0x01));
LC740: if ((read8(u16(X+0x01)) & 0x02) == 0) goto LC760;
LC744: if ((read8(0x0087) & 0x02) == 0x02) goto LC760;
LC748: if ((read8(0x009C) & 0x02) == 0) goto LC760;
LC74C: B=nzv8(read8(0x00D9));
LC74E: if (Z) goto LC760;
LC750: X=u16(X+B);
LC751: A=nzv8(read8(u16(X+0x07)));
LC753: if ((read8(0x008B) & 0x01) == 0x01) goto LC759;
LC757: A=nzv8(read8(u16(X+0x0A)));
LC759: sub8(A,read8(0x00D7));
LC75B: if (C || Z) goto LC760;
LC75D: write8(0x008C,nzv8(read8(0x008C) | 0x40));
LC760: X=nzv16(0x6AB4);
LC763: if ((read8(u16(X+0x01)) & 0x01) == 0) goto LC76E;
LC767: if ((read8(0x0089) & 0x80) == 0) goto LC76E;
LC76B: write8(0x008C,nzv8(read8(0x008C) | 0x80));
LC76E: if ((read8(u16(X+0x01)) & 0x04) == 0) goto LC77C;
LC772: if ((read8(0x008B) & 0x08) == 0) goto LC77C;
LC776: write8(0x008B,nzv8(read8(0x008B) & 0xF7));
LC779: write8(0x008D,nzv8(read8(0x008D) | 0x02));
LC77C: if ((read8(u16(X+0x01)) & 0x04) == 0) goto LC7AD;
LC780: call_resident(0xE674,0xC783);
LC783: if ((read8(0x0098) & 0x40) == 0) goto LC7A0;
LC787: X=nzv16(0x6AC2);
LC78A: if ((read8(0x0089) & 0x04) == 0x04) goto LC78F;
LC78E: X=inc16_z(X);
LC78F: A=nzv8(read8(0x00B5));
LC791: sub8(A,read8(X));
LC793: if (!C && !Z) goto LC79D;
LC795: write8(0x0089,nzv8(read8(0x0089) & 0xFB));
LC798: write8(0x008D,nzv8(read8(0x008D) | 0x04));
LC79B: goto LC7A0;
LC79D: write8(0x0089,nzv8(read8(0x0089) | 0x04));
LC7A0: if ((read8(0x0099) & 0x04) == 0) goto LC7AD;
LC7A4: A=nzv8(read8(0x00D9));
LC7A6: sub8(A,0x03);
LC7A8: if (Z) goto LC7AD;
LC7AA: write8(0x008D,nzv8(read8(0x008D) | 0x08));
LC7AD: X=nzv16(0x6D5E);
LC7B0: A=nzv8(read8(0x00E2));
LC7B2: A=asl8(A);
LC7B3: if (!C) goto LC7B7;
LC7B5: A=nzv8(0xFF);
LC7B7: call_resident(0xF4C1,0xC7BA);
LC7BA: B=clear8();
LC7BB: write16(0x0129,nzv16(D));
LC7BE: X=nzv16(0x6D6F);
LC7C1: A=nzv8(read8(0x00E2));
LC7C3: A=asl8(A);
LC7C4: if (!C) goto LC7C8;
LC7C6: A=nzv8(0xFF);
LC7C8: call_resident(0xF4C1,0xC7CB);
LC7CB: B=clear8();
LC7CC: write16(0x012B,nzv16(D));
LC7CF: A=nzv8(read8(0x010A));
LC7D2: if (Z) goto LC7FE;
LC7D4: sub8(A,0xC8);
LC7D6: if (C || Z) goto LC7E2;
LC7D8: if ((read8(0x008A) & 0x10) == 0) goto LC7DF;
LC7DC: write8(0x008A,nzv8(read8(0x008A) & 0xEB));
LC7DF: goto LC8AA;
LC7E2: sub8(A,0x64);
LC7E4: if (C || Z) goto LC7F0;
LC7E6: if ((read8(0x008A) & 0x10) == 0) goto LC7ED;
LC7EA: write8(0x008A,nzv8(read8(0x008A) & 0xEB));
LC7ED: goto LC8A2;
LC7F0: B=nzv8(0xA3);
LC7F2: D=u16(A*B); C=bit(D,7);
LC7F3: D=asld(D);
LC7F4: D=asld(D);
LC7F5: write16(0x0126,nzv16(D));
LC7F8: write8(0x008A,nzv8(read8(0x008A) | 0x14));
LC7FB: goto LC8B0;
LC7FE: if ((read8(0x0099) & 0x08) == 0) goto LC80A;
LC802: A=clear8();
LC803: B=clear8();
LC804: write16(0x0126,nzv16(D));
LC807: goto LC89D;
LC80A: if ((read8(0x008A) & 0x10) == 0) goto LC811;
LC80E: write8(0x008A,nzv8(read8(0x008A) & 0xEB));
LC811: if ((read8(0x008C) & 0x08) == 0x08) goto LC826;
LC815: if ((read8(0x008C) & 0x20) == 0x20) goto LC826;
LC819: if ((read8(0x0099) & 0x04) == 0) goto LC826;
LC81D: A=nzv8(read8(0x00D9));
LC81F: sub8(A,0x03);
LC821: if (!Z) goto LC826;
LC823: goto LC8A2;
LC826: D=nzv16(read16(0x008C));
LC828: if (!Z) goto LC89D;
LC82A: A=nzv8(read8(0x018E));
LC82D: if (!Z) goto LC8AA;
LC82F: X=nzv16(0x5B2B);
LC832: if ((read8(0x0018) & 0x30) == 0) goto LC83A;
LC836: if ((read8(u16(X+0x02)) & 0x30) == 0x30) goto LC849;
LC83A: B=nzv8(read8(0x6AEC));
LC83D: if ((read8(0x0089) & 0x40) == 0x40) goto LC844;
LC841: B=nzv8(read8(0x6AED));
LC844: sub8(B,read8(0x01C0));
LC847: if (!C && !Z) goto LC8AA;
LC849: X=nzv16(0xC2D6);
LC84C: if ((read8(0x0089) & 0x40) == 0) goto LC853;
LC850: B=nzv8(0x44);
LC852: X=u16(X+B);
LC853: push16(X);
LC854: if ((read8(0x009C) & 0x10) == 0) goto LC86D;
LC858: B=nzv8(0x22);
LC85A: X=u16(X+B);
LC85B: B=nzv8(read8(0x00D9));
LC85D: A=nzv8(read8(0x007F));
LC85F: call_resident(0xD8FE,0xC862);
LC862: if (C) goto LC86D;
LC864: Y=pull16();
LC866: A=nzv8(read8(X));
LC868: write8(0x0128,nzv8(A));
LC86B: goto LC881;
LC86D: X=pull16();
LC86E: A=nzv8(read8(0x007F));
LC870: B=nzv8(read8(0x00D9));
LC872: call_resident(0xD8FE,0xC875);
LC875: if (C) goto LC89D;
LC877: A=nzv8(read8(X));
LC879: write8(0x0128,nzv8(A));
LC87C: A=nzv8(read8(0x00B2));
LC87E: call_resident(0xF4C1,0xC881);
LC881: X=nzv16(0xC3E6);
LC884: if ((read8(0x009C) & 0x10) == 0) goto LC88B;
LC888: B=nzv8(0x12);
LC88A: X=u16(X+B);
LC88B: B=clear8();
LC88C: call_resident(0xD92E,0xC88F);
LC88F: sub8(A,read8(0x0128));
LC892: if (!C) goto LC897;
LC894: A=nzv8(read8(0x0128));
LC897: sub8(A,read8(0x00D7));
LC899: if (!C && !Z) goto LC8AA;
LC89B: goto LC8A2;
LC89D: write8(0x008B,nzv8(read8(0x008B) & 0xF9));
LC8A0: goto LC8B0;
LC8A2: write8(0x008B,nzv8(read8(0x008B) & 0xFD));
LC8A5: write8(0x008B,nzv8(read8(0x008B) | 0x04));
LC8A8: goto LC8B0;
LC8AA: write8(0x008B,nzv8(read8(0x008B) | 0x02));
LC8AD: write8(0x008B,nzv8(read8(0x008B) & 0xFB));
LC8B0: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C6BB  CE 6A B4  LDX
 * C6BE  CC 00 00  LDD
 * C6C1  DD 8C  STD
 * C6C3  1F 00 08 0B  BRCLR
 * C6C7  13 A2 03 07  BRCLR
 * C6CB  12 87 02 03  BRSET
 * C6CF  14 8C 01  BSET
 * C6D2  1F 01 20 07  BRCLR
 * C6D6  13 A2 04 03  BRCLR
 * C6DA  14 8D 10  BSET
 * C6DD  1F 01 40 07  BRCLR
 * C6E1  13 A2 08 03  BRCLR
 * C6E5  14 8D 20  BSET
 * C6E8  1F 00 20 0F  BRCLR
 * C6EC  A6 04  LDAA
 * C6EE  13 8B 01 02  BRCLR
 * C6F2  A6 05  LDAA
 * C6F4  91 B5  CMPA
 * C6F6  23 03  BLS
 * C6F8  14 8C 02  BSET
 * C6FB  1F 00 40 0F  BRCLR
 * C6FF  A6 02  LDAA
 * C701  13 8B 01 02  BRCLR
 * C705  A6 03  LDAA
 * C707  91 A9  CMPA
 * C709  23 03  BLS
 * C70B  14 8C 04  BSET
 * C70E  13 9C 01 03  BRCLR
 * C712  14 8C 08  BSET
 * C715  1F 00 02 0F  BRCLR
 * C719  B6 01 8D  LDAA
 * C71C  27 0A  BEQ
 * C71E  13 89 40 03  BRCLR
 * C722  14 8B 20  BSET
 * C725  14 8C 10  BSET
 * C728  1F 00 01 08  BRCLR
 * C72C  B6 01 8C  LDAA
 * C72F  27 03  BEQ
 * C731  14 8C 20  BSET
 * C734  1F 01 10 08  BRCLR
 * C738  B6 01 24  LDAA
 * C73B  27 03  BEQ
 * C73D  14 8D 01  BSET
 * C740  1F 01 02 1C  BRCLR
 * C744  12 87 02 18  BRSET
 * C748  13 9C 02 14  BRCLR
 * C74C  D6 D9  LDAB
 * C74E  27 10  BEQ
 * C750  3A  ABX
 * C751  A6 07  LDAA
 * C753  12 8B 01 02  BRSET
 * C757  A6 0A  LDAA
 * C759  91 D7  CMPA
 * C75B  23 03  BLS
 * C75D  14 8C 40  BSET
 * C760  CE 6A B4  LDX
 * C763  1F 01 01 07  BRCLR
 * C767  13 89 80 03  BRCLR
 * C76B  14 8C 80  BSET
 * C76E  1F 01 04 0A  BRCLR
 * C772  13 8B 08 06  BRCLR
 * C776  15 8B 08  BCLR
 * C779  14 8D 02  BSET
 * C77C  1F 01 04 2D  BRCLR
 * C780  BD E6 74  JSR
 * C783  13 98 40 19  BRCLR
 * C787  CE 6A C2  LDX
 * C78A  12 89 04 01  BRSET
 * C78E  08  INX
 * C78F  96 B5  LDAA
 * C791  A1 00  CMPA
 * C793  22 08  BHI
 * C795  15 89 04  BCLR
 * C798  14 8D 04  BSET
 * C79B  20 03  BRA
 * C79D  14 89 04  BSET
 * C7A0  13 99 04 09  BRCLR
 * C7A4  96 D9  LDAA
 * C7A6  81 03  CMPA
 * C7A8  27 03  BEQ
 * C7AA  14 8D 08  BSET
 * C7AD  CE 6D 5E  LDX
 * C7B0  96 E2  LDAA
 * C7B2  48  ASLA
 * C7B3  24 02  BCC
 * C7B5  86 FF  LDAA
 * C7B7  BD F4 C1  JSR
 * C7BA  5F  CLRB
 * C7BB  FD 01 29  STD
 * C7BE  CE 6D 6F  LDX
 * C7C1  96 E2  LDAA
 * C7C3  48  ASLA
 * C7C4  24 02  BCC
 * C7C6  86 FF  LDAA
 * C7C8  BD F4 C1  JSR
 * C7CB  5F  CLRB
 * C7CC  FD 01 2B  STD
 * C7CF  B6 01 0A  LDAA
 * C7D2  27 2A  BEQ
 * C7D4  81 C8  CMPA
 * C7D6  23 0A  BLS
 * C7D8  13 8A 10 03  BRCLR
 * C7DC  15 8A 14  BCLR
 * C7DF  7E C8 AA  JMP
 * C7E2  81 64  CMPA
 * C7E4  23 0A  BLS
 * C7E6  13 8A 10 03  BRCLR
 * C7EA  15 8A 14  BCLR
 * C7ED  7E C8 A2  JMP
 * C7F0  C6 A3  LDAB
 * C7F2  3D  MUL
 * C7F3  05  ASLD
 * C7F4  05  ASLD
 * C7F5  FD 01 26  STD
 * C7F8  14 8A 14  BSET
 * C7FB  7E C8 B0  JMP
 * C7FE  13 99 08 08  BRCLR
 * C802  4F  CLRA
 * C803  5F  CLRB
 * C804  FD 01 26  STD
 * C807  7E C8 9D  JMP
 * C80A  13 8A 10 03  BRCLR
 * C80E  15 8A 14  BCLR
 * C811  12 8C 08 11  BRSET
 * C815  12 8C 20 0D  BRSET
 * C819  13 99 04 09  BRCLR
 * C81D  96 D9  LDAA
 * C81F  81 03  CMPA
 * C821  26 03  BNE
 * C823  7E C8 A2  JMP
 * C826  DC 8C  LDD
 * C828  26 73  BNE
 * C82A  B6 01 8E  LDAA
 * C82D  26 7B  BNE
 * C82F  CE 5B 2B  LDX
 * C832  13 18 30 04  BRCLR
 * C836  1E 02 30 0F  BRSET
 * C83A  F6 6A EC  LDAB
 * C83D  12 89 40 03  BRSET
 * C841  F6 6A ED  LDAB
 * C844  F1 01 C0  CMPB
 * C847  22 61  BHI
 * C849  CE C2 D6  LDX
 * C84C  13 89 40 03  BRCLR
 * C850  C6 44  LDAB
 * C852  3A  ABX
 * C853  3C  PSHX
 * C854  13 9C 10 15  BRCLR
 * C858  C6 22  LDAB
 * C85A  3A  ABX
 * C85B  D6 D9  LDAB
 * C85D  96 7F  LDAA
 * C85F  BD D8 FE  JSR
 * C862  25 09  BCS
 * C864  18 38  PULY
 * C866  A6 00  LDAA
 * C868  B7 01 28  STAA
 * C86B  20 14  BRA
 * C86D  38  PULX
 * C86E  96 7F  LDAA
 * C870  D6 D9  LDAB
 * C872  BD D8 FE  JSR
 * C875  25 26  BCS
 * C877  A6 00  LDAA
 * C879  B7 01 28  STAA
 * C87C  96 B2  LDAA
 * C87E  BD F4 C1  JSR
 * C881  CE C3 E6  LDX
 * C884  13 9C 10 03  BRCLR
 * C888  C6 12  LDAB
 * C88A  3A  ABX
 * C88B  5F  CLRB
 * C88C  BD D9 2E  JSR
 * C88F  B1 01 28  CMPA
 * C892  24 03  BCC
 * C894  B6 01 28  LDAA
 * C897  91 D7  CMPA
 * C899  22 0F  BHI
 * C89B  20 05  BRA
 * C89D  15 8B 06  BCLR
 * C8A0  20 0E  BRA
 * C8A2  15 8B 02  BCLR
 * C8A5  14 8B 04  BSET
 * C8A8  20 06  BRA
 * C8AA  14 8B 02  BSET
 * C8AD  15 8B 04  BCLR
 * C8B0  39  RTS
 */
