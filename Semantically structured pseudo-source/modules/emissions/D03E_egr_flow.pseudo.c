/* BMHM $31 — $D03E–$D14D.
 * Resolve the backpressure and position paths with live samples, native fractional division, BARO correction and retained filtering.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state egr_flow_D03E() {
LD03E: X=nzv16(0x400D);
LD041: if ((read8(X) & 0x20) == 0x20) goto LD049;
LD045: if ((read8(X) & 0x04) == 0) goto LD088;
LD049: write8(0x006E,nzv8(read8(0x006E) & 0x7F));
LD04C: if ((read8(0x0070) & 0x01) == 0x01) goto LD059;
LD050: if ((read8(0x0070) & 0x04) == 0x04) goto LD05F;
LD054: A=nzv8(read8(0x01AF));
LD057: if (!Z) goto LD05C;
LD059: A=clear8();
LD05A: goto LD084;
LD05C: write8(0x006E,nzv8(read8(0x006E) | 0x80));
LD05F: X=nzv16(0x478A);
LD062: B=nzv8(read8(0x01C9));
LD065: B=neg8(B);
LD066: sub8(B,0x40);
LD068: if (!C && !Z) goto LD06D;
LD06A: B=asl8(B);
LD06B: goto LD078;
LD06D: B=sub8(B,0x40);
LD06F: B=lsr8(B);
LD070: B=add8(B,0x80);
LD072: sub8(B,0xC0);
LD074: if (C || Z) goto LD078;
LD076: B=nzv8(0xC0);
LD078: A=nzv8(read8(0x0062));
LD07A: sub8(A,0xA0);
LD07C: if (C || Z) goto LD080;
LD07E: A=nzv8(0xA0);
LD080: A=lsr8(A);
LD081: call_resident(0xF4DE,0xD084);
LD084: push8(A);
LD085: goto LD121;
LD088: write8(0x006E,nzv8(read8(0x006E) & 0x7F));
LD08B: if ((read8(0x0070) & 0x01) == 0x01) goto LD103;
LD08F: if ((read8(0x0072) & 0x20) == 0x20) goto LD103;
LD093: if ((read8(0x0070) & 0x04) == 0x04) goto LD0CC;
LD097: X=nzv16(0x400D);
LD09A: if ((read8(X) & 0x02) == 0) goto LD0B7;
LD09E: if ((read8(X) & 0x10) == 0) goto LD0A6;
LD0A2: if ((read8(0x0050) & 0x80) == 0x80) goto LD103;
LD0A6: B=nzv8(read8(0x01B9));
LD0A9: sub8(B,read8(0x485A));
LD0AC: if (C) goto LD103;
LD0AE: X=nzv16(read16(0x00FD));
LD0B0: sub16(X,read16(0x485B));
LD0B3: if (C) goto LD103;
LD0B5: goto LD0BF;
LD0B7: B=nzv8(read8(0x01AF));
LD0BA: sub8(B,read8(0x485D));
LD0BD: if (C) goto LD103;
LD0BF: write8(0x006E,nzv8(read8(0x006E) | 0x80));
LD0C2: A=nzv8(read8(0x01B9));
LD0C5: X=nzv16(0x400D);
LD0C8: if ((read8(X) & 0x02) == 0x02) goto LD0CF;
LD0CC: A=nzv8(read8(0x01AE));
LD0CF: B=nzv8(0xA0);
LD0D1: D=u16(A*B); C=bit(D,7);
LD0D2: A=add8(A,0x00,C);
LD0D4: push8(A);
LD0D5: A=nzv8(read8(0x0232));
LD0D8: X=nzv16(0x47D3);
LD0DB: call_resident(0xF4C1,0xD0DE);
LD0DE: B=nzv8(read8(0x01C9));
LD0E1: B=neg8(B);
LD0E2: A=add8(A,B);
LD0E3: if (!C) goto LD0E7;
LD0E5: A=nzv8(0xFF);
LD0E7: write8(0x01B0,nzv8(A));
LD0EA: sub8(A,0x40);
LD0EC: if (C) goto LD0F9;
LD0EE: A=sub8(A,0x40);
LD0F0: A=lsr8(A);
LD0F1: A=add8(A,0x40);
LD0F3: sub8(A,0x90);
LD0F5: if (C) goto LD0F9;
LD0F7: A=nzv8(0x90);
LD0F9: B=nzv8(A);
LD0FA: A=pull8();
LD0FB: X=nzv16(0x47E5);
LD0FE: call_resident(0xF4DE,0xD101);
LD101: goto LD104;
LD103: A=clear8();
LD104: write8(0x01B1,nzv8(A));
LD107: B=nzv8(read8(0x47E4));
LD10A: D=u16(A*B); C=bit(D,7);
LD10B: D=lsrd(D);
LD10C: if (!C) goto LD111;
LD10E: D=add16(D,0x0001);
LD111: X=nzv16(read16(0x0232));
LD114: fdiv();
LD115: push16(X);
LD116: A=pull8();
LD117: B=pull8();
LD118: sub8(A,0xFF);
LD11A: if (Z) goto LD120;
LD11C: test8(B);
LD11D: if (!N) goto LD120;
LD11F: A=inc8(A);
LD120: push8(A);
LD121: X=nzv16(0x4856);
LD124: A=nzv8(read8(0x01CC));
LD127: B=nzv8(0x60);
LD129: call_resident(0xF4BD,0xD12C);
LD12C: B=pull8();
LD12D: D=u16(A*B); C=bit(D,7);
LD12E: test8(B);
LD12F: if (!N) goto LD132;
LD131: A=inc8(A);
LD132: push8(A);
LD133: A=nzv8(read8(0x0232));
LD136: sub8(A,0x40);
LD138: if (C || Z) goto LD13C;
LD13A: A=nzv8(0x40);
LD13C: X=nzv16(0x47CE);
LD13F: call_resident(0xF4C1,0xD142);
LD142: B=nzv8(A);
LD143: A=pull8();
LD144: X=nzv16(read16(0x01B2));
LD147: call_resident(0xF459,0xD14A);
LD14A: write16(0x01B2,nzv16(D));
LD14D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D03E  CE 40 0D  LDX
 * D041  1E 00 20 04  BRSET
 * D045  1F 00 04 3F  BRCLR
 * D049  15 6E 80  BCLR
 * D04C  12 70 01 09  BRSET
 * D050  12 70 04 0B  BRSET
 * D054  B6 01 AF  LDAA
 * D057  26 03  BNE
 * D059  4F  CLRA
 * D05A  20 28  BRA
 * D05C  14 6E 80  BSET
 * D05F  CE 47 8A  LDX
 * D062  F6 01 C9  LDAB
 * D065  50  NEGB
 * D066  C1 40  CMPB
 * D068  22 03  BHI
 * D06A  58  ASLB
 * D06B  20 0B  BRA
 * D06D  C0 40  SUBB
 * D06F  54  LSRB
 * D070  CB 80  ADDB
 * D072  C1 C0  CMPB
 * D074  23 02  BLS
 * D076  C6 C0  LDAB
 * D078  96 62  LDAA
 * D07A  81 A0  CMPA
 * D07C  23 02  BLS
 * D07E  86 A0  LDAA
 * D080  44  LSRA
 * D081  BD F4 DE  JSR
 * D084  36  PSHA
 * D085  7E D1 21  JMP
 * D088  15 6E 80  BCLR
 * D08B  12 70 01 74  BRSET
 * D08F  12 72 20 70  BRSET
 * D093  12 70 04 35  BRSET
 * D097  CE 40 0D  LDX
 * D09A  1F 00 02 19  BRCLR
 * D09E  1F 00 10 04  BRCLR
 * D0A2  12 50 80 5D  BRSET
 * D0A6  F6 01 B9  LDAB
 * D0A9  F1 48 5A  CMPB
 * D0AC  25 55  BCS
 * D0AE  DE FD  LDX
 * D0B0  BC 48 5B  CPX
 * D0B3  25 4E  BCS
 * D0B5  20 08  BRA
 * D0B7  F6 01 AF  LDAB
 * D0BA  F1 48 5D  CMPB
 * D0BD  25 44  BCS
 * D0BF  14 6E 80  BSET
 * D0C2  B6 01 B9  LDAA
 * D0C5  CE 40 0D  LDX
 * D0C8  1E 00 02 03  BRSET
 * D0CC  B6 01 AE  LDAA
 * D0CF  C6 A0  LDAB
 * D0D1  3D  MUL
 * D0D2  89 00  ADCA
 * D0D4  36  PSHA
 * D0D5  B6 02 32  LDAA
 * D0D8  CE 47 D3  LDX
 * D0DB  BD F4 C1  JSR
 * D0DE  F6 01 C9  LDAB
 * D0E1  50  NEGB
 * D0E2  1B  ABA
 * D0E3  24 02  BCC
 * D0E5  86 FF  LDAA
 * D0E7  B7 01 B0  STAA
 * D0EA  81 40  CMPA
 * D0EC  25 0B  BCS
 * D0EE  80 40  SUBA
 * D0F0  44  LSRA
 * D0F1  8B 40  ADDA
 * D0F3  81 90  CMPA
 * D0F5  25 02  BCS
 * D0F7  86 90  LDAA
 * D0F9  16  TAB
 * D0FA  32  PULA
 * D0FB  CE 47 E5  LDX
 * D0FE  BD F4 DE  JSR
 * D101  20 01  BRA
 * D103  4F  CLRA
 * D104  B7 01 B1  STAA
 * D107  F6 47 E4  LDAB
 * D10A  3D  MUL
 * D10B  04  LSRD
 * D10C  24 03  BCC
 * D10E  C3 00 01  ADDD
 * D111  FE 02 32  LDX
 * D114  03  FDIV
 * D115  3C  PSHX
 * D116  32  PULA
 * D117  33  PULB
 * D118  81 FF  CMPA
 * D11A  27 04  BEQ
 * D11C  5D  TSTB
 * D11D  2A 01  BPL
 * D11F  4C  INCA
 * D120  36  PSHA
 * D121  CE 48 56  LDX
 * D124  B6 01 CC  LDAA
 * D127  C6 60  LDAB
 * D129  BD F4 BD  JSR
 * D12C  33  PULB
 * D12D  3D  MUL
 * D12E  5D  TSTB
 * D12F  2A 01  BPL
 * D131  4C  INCA
 * D132  36  PSHA
 * D133  B6 02 32  LDAA
 * D136  81 40  CMPA
 * D138  23 02  BLS
 * D13A  86 40  LDAA
 * D13C  CE 47 CE  LDX
 * D13F  BD F4 C1  JSR
 * D142  16  TAB
 * D143  32  PULA
 * D144  FE 01 B2  LDX
 * D147  BD F4 59  JSR
 * D14A  FD 01 B2  STD
 * D14D  39  RTS
 */
