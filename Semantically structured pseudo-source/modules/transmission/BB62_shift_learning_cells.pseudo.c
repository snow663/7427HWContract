/* BMHM $31 — $BB62–$BC3A.
 * Preserve the bounded neighbor walk, headroom and signed clamping, then publish cell and checksum in the native masked store pair.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_learning_cells_BB62() {
LBB62: write8(0x0093,nzv8(read8(0x0093) | 0x01));
LBB65: Y=nzv16(0xBC65);
LBB69: B=nzv8(read8(0x00D9));
LBB6B: B=dec8(B);
LBB6C: B=asl8(B);
LBB6D: Y=u16(Y+B);
LBB6F: X=nzv16(read16(Y));
LBB72: B=clear8();
LBB73: write8(0x014B,nzv8(B));
LBB76: B=nzv8(read8(0x014B));
LBB79: sub8(B,0x04);
LBB7B: if (!C && !Z) goto LBB8D;
LBB7D: B=add8(B,read8(0x0149));
LBB80: sub8(B,0x02);
LBB82: if (!C) goto LBB89;
LBB84: write8(0x014B,inc8(read8(0x014B)));
LBB87: goto LBB76;
LBB89: sub8(B,0x12);
LBB8B: if (C || Z) goto LBB90;
LBB8D: goto LBC3A;
LBB90: B=sub8(B,0x02);
LBB92: X=u16(X+B);
LBB93: A=nzv8(read8(X));
LBB95: A=sub8(A,0x80);
LBB97: A=nzv8(A ^ 0x09);
LBB99: A=nzv8(A & 0x07);
LBB9B: write8(0x00DE,nzv8(A));
LBB9D: push16(X);
LBB9E: B=nzv8(read8(0x014B));
LBBA1: X=nzv16(0x6A16);
LBBA4: X=u16(X+B);
LBBA5: B=nzv8(read8(X));
LBBA7: X=pull16();
LBBA8: A=nzv8(read8(0x00E1));
LBBAA: A=sub8(A,0x80);
LBBAC: if (!N) goto LBBB7;
LBBAE: A=neg8(A);
LBBAF: D=u16(A*B); C=bit(D,7);
LBBB0: A=add8(A,0x00,C);
LBBB2: A=neg8(A);
LBBB3: if (Z) goto LBBEB;
LBBB5: goto LBBBC;
LBBB7: D=u16(A*B); C=bit(D,7);
LBBB8: A=add8(A,0x00,C);
LBBBA: goto LBBD7;
LBBBC: B=nzv8(read8(0x00DF));
LBBBE: if (!Z) goto LBBC3;
LBBC0: A=clear8();
LBBC1: goto LBBEB;
LBBC3: sub8(B,0x10);
LBBC5: if (!C) goto LBBEB;
LBBC7: B=neg8(B);
LBBC8: B=asl8(B);
LBBC9: B=asl8(B);
LBBCA: B=asl8(B);
LBBCB: B=add8(B,read8(0x00DE));
LBBCD: B=sub8(B,0x05);
LBBCF: if (C) goto LBBEB;
LBBD1: sub8(A,B);
LBBD2: if (!C) goto LBBEB;
LBBD4: A=nzv8(B);
LBBD5: goto LBBEB;
LBBD7: B=nzv8(read8(0x00E0));
LBBD9: if (!Z) goto LBBDE;
LBBDB: A=clear8();
LBBDC: goto LBBEB;
LBBDE: sub8(B,0x10);
LBBE0: if (!C) goto LBBEB;
LBBE2: B=asl8(B);
LBBE3: B=asl8(B);
LBBE4: B=asl8(B);
LBBE5: B=add8(B,read8(0x00DE));
LBBE7: sub8(A,B);
LBBE8: if (C || Z) goto LBBEB;
LBBEA: A=nzv8(B);
LBBEB: B=nzv8(read8(X));
LBBED: B=sub8(B,0x80);
LBBEF: A=add8(A,B);
LBBF0: if (!V) goto LBBF6;
LBBF2: A=nzv8(0x7F);
LBBF4: A=add8(A,0x00,C);
LBBF6: push16(X);
LBBF7: push8(A);
LBBF8: X=nzv16(read16(u16(Y+0x0C)));
LBBFB: A=nzv8(read8(0x00B2));
LBBFD: call_resident(0xF4C1,0xBC00);
LBC00: A=sub8(A,0x80);
LBC02: B=pull8();
LBC03: sub8(A,B);
LBC04: if (N != V) goto LBC07;
LBC06: B=nzv8(A);
LBC07: X=nzv16(read16(u16(Y+0x06)));
LBC0A: A=nzv8(read8(0x00B2));
LBC0C: call_resident(0xF4C1,0xBC0F);
LBC0F: A=sub8(A,0x80);
LBC11: sub8(A,B);
LBC12: if (!Z && N == V) goto LBC15;
LBC14: B=nzv8(A);
LBC15: X=pull16();
LBC16: test8(read8(0x0113));
LBC19: if (!Z) goto LBC3A;
LBC1B: if ((read8(0x0086) & 0x08) == 0) goto LBC3A;
LBC1F: A=nzv8(B);
LBC20: B=neg8(B);
LBC21: B=add8(B,read8(X));
LBC23: B=add8(B,read8(0x032B));
LBC26: A=add8(A,0x80);
LBC28: B=add8(B,0x80);
LBC2A: I=1;
LBC2B: write8(X,nzv8(A));
LBC2D: write8(0x032B,nzv8(B));
LBC30: cli_with_admission_rule();
LBC31: write8(0x014B,inc8(read8(0x014B)));
LBC34: X=nzv16(read16(Y));
LBC37: goto LBB76;
LBC3A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BB62  14 93 01  BSET
 * BB65  18 CE BC 65  LDY
 * BB69  D6 D9  LDAB
 * BB6B  5A  DECB
 * BB6C  58  ASLB
 * BB6D  18 3A  ABY
 * BB6F  CD EE 00  LDX
 * BB72  5F  CLRB
 * BB73  F7 01 4B  STAB
 * BB76  F6 01 4B  LDAB
 * BB79  C1 04  CMPB
 * BB7B  22 10  BHI
 * BB7D  FB 01 49  ADDB
 * BB80  C1 02  CMPB
 * BB82  24 05  BCC
 * BB84  7C 01 4B  INC
 * BB87  20 ED  BRA
 * BB89  C1 12  CMPB
 * BB8B  23 03  BLS
 * BB8D  7E BC 3A  JMP
 * BB90  C0 02  SUBB
 * BB92  3A  ABX
 * BB93  A6 00  LDAA
 * BB95  80 80  SUBA
 * BB97  88 09  EORA
 * BB99  84 07  ANDA
 * BB9B  97 DE  STAA
 * BB9D  3C  PSHX
 * BB9E  F6 01 4B  LDAB
 * BBA1  CE 6A 16  LDX
 * BBA4  3A  ABX
 * BBA5  E6 00  LDAB
 * BBA7  38  PULX
 * BBA8  96 E1  LDAA
 * BBAA  80 80  SUBA
 * BBAC  2A 09  BPL
 * BBAE  40  NEGA
 * BBAF  3D  MUL
 * BBB0  89 00  ADCA
 * BBB2  40  NEGA
 * BBB3  27 36  BEQ
 * BBB5  20 05  BRA
 * BBB7  3D  MUL
 * BBB8  89 00  ADCA
 * BBBA  20 1B  BRA
 * BBBC  D6 DF  LDAB
 * BBBE  26 03  BNE
 * BBC0  4F  CLRA
 * BBC1  20 28  BRA
 * BBC3  C1 10  CMPB
 * BBC5  24 24  BCC
 * BBC7  50  NEGB
 * BBC8  58  ASLB
 * BBC9  58  ASLB
 * BBCA  58  ASLB
 * BBCB  DB DE  ADDB
 * BBCD  C0 05  SUBB
 * BBCF  25 1A  BCS
 * BBD1  11  CBA
 * BBD2  24 17  BCC
 * BBD4  17  TBA
 * BBD5  20 14  BRA
 * BBD7  D6 E0  LDAB
 * BBD9  26 03  BNE
 * BBDB  4F  CLRA
 * BBDC  20 0D  BRA
 * BBDE  C1 10  CMPB
 * BBE0  24 09  BCC
 * BBE2  58  ASLB
 * BBE3  58  ASLB
 * BBE4  58  ASLB
 * BBE5  DB DE  ADDB
 * BBE7  11  CBA
 * BBE8  23 01  BLS
 * BBEA  17  TBA
 * BBEB  E6 00  LDAB
 * BBED  C0 80  SUBB
 * BBEF  1B  ABA
 * BBF0  28 04  BVC
 * BBF2  86 7F  LDAA
 * BBF4  89 00  ADCA
 * BBF6  3C  PSHX
 * BBF7  36  PSHA
 * BBF8  CD EE 0C  LDX
 * BBFB  96 B2  LDAA
 * BBFD  BD F4 C1  JSR
 * BC00  80 80  SUBA
 * BC02  33  PULB
 * BC03  11  CBA
 * BC04  2D 01  BLT
 * BC06  16  TAB
 * BC07  CD EE 06  LDX
 * BC0A  96 B2  LDAA
 * BC0C  BD F4 C1  JSR
 * BC0F  80 80  SUBA
 * BC11  11  CBA
 * BC12  2E 01  BGT
 * BC14  16  TAB
 * BC15  38  PULX
 * BC16  7D 01 13  TST
 * BC19  26 1F  BNE
 * BC1B  13 86 08 1B  BRCLR
 * BC1F  17  TBA
 * BC20  50  NEGB
 * BC21  EB 00  ADDB
 * BC23  FB 03 2B  ADDB
 * BC26  8B 80  ADDA
 * BC28  CB 80  ADDB
 * BC2A  0F  SEI
 * BC2B  A7 00  STAA
 * BC2D  F7 03 2B  STAB
 * BC30  0E  CLI
 * BC31  7C 01 4B  INC
 * BC34  CD EE 00  LDX
 * BC37  7E BB 76  JMP
 * BC3A  39  RTS
 */
