/* BMHM $31 — $B99F–$B9ED.
 * Consume only the restore request. Use the live bank pointers and replace each cell and its wrapping checksum under one mask window.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_adaptive_restore_B99F() {
LB99F: B=nzv8(read8(0x011A));
LB9A2: nzv8(B & 0x80);
LB9A4: if (Z) goto LB9ED;
LB9A6: B=nzv8(B & 0x7F);
LB9A8: write8(0x011A,nzv8(B));
LB9AB: B=clear8();
LB9AC: write8(0x014A,nzv8(B));
LB9AF: B=nzv8(read8(0x014A));
LB9B2: sub8(B,0x03);
LB9B4: if (Z) goto LB9ED;
LB9B6: X=nzv16(0xBC65);
LB9B9: Y=nzv16(0xBA32);
LB9BD: B=asl8(B);
LB9BE: X=u16(X+B);
LB9BF: Y=u16(Y+B);
LB9C1: X=nzv16(read16(X));
LB9C3: Y=nzv16(read16(Y));
LB9C6: clear_memory8(0x014B);
LB9C9: B=nzv8(read8(0x014B));
LB9CC: sub8(B,0x11);
LB9CE: if (!C) goto LB9E8;
LB9D0: A=nzv8(read8(0x032B));
LB9D3: A=add8(A,read8(X));
LB9D5: B=nzv8(read8(Y));
LB9D8: I=1;
LB9D9: write8(X,nzv8(B));
LB9DB: A=sub8(A,B);
LB9DC: write8(0x032B,nzv8(A));
LB9DF: cli_with_admission_rule();
LB9E0: write8(0x014B,inc8(read8(0x014B)));
LB9E3: X=inc16_z(X);
LB9E4: Y=inc16_z(Y);
LB9E6: goto LB9C9;
LB9E8: write8(0x014A,inc8(read8(0x014A)));
LB9EB: goto LB9AF;
LB9ED: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B99F  F6 01 1A  LDAB
 * B9A2  C5 80  BITB
 * B9A4  27 47  BEQ
 * B9A6  C4 7F  ANDB
 * B9A8  F7 01 1A  STAB
 * B9AB  5F  CLRB
 * B9AC  F7 01 4A  STAB
 * B9AF  F6 01 4A  LDAB
 * B9B2  C1 03  CMPB
 * B9B4  27 37  BEQ
 * B9B6  CE BC 65  LDX
 * B9B9  18 CE BA 32  LDY
 * B9BD  58  ASLB
 * B9BE  3A  ABX
 * B9BF  18 3A  ABY
 * B9C1  EE 00  LDX
 * B9C3  18 EE 00  LDY
 * B9C6  7F 01 4B  CLR
 * B9C9  F6 01 4B  LDAB
 * B9CC  C1 11  CMPB
 * B9CE  24 18  BCC
 * B9D0  B6 03 2B  LDAA
 * B9D3  AB 00  ADDA
 * B9D5  18 E6 00  LDAB
 * B9D8  0F  SEI
 * B9D9  E7 00  STAB
 * B9DB  10  SBA
 * B9DC  B7 03 2B  STAA
 * B9DF  0E  CLI
 * B9E0  7C 01 4B  INC
 * B9E3  08  INX
 * B9E4  18 08  INY
 * B9E6  20 E1  BRA
 * B9E8  7C 01 4A  INC
 * B9EB  20 C2  BRA
 * B9ED  39  RTS
 */
