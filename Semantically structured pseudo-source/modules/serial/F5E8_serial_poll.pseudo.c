/* BMHM $31 — $F5E8–$F64D.
 * Use the unscaled phase byte offset, honor an active session, and preserve the masked precopy and driver start order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_poll_F5E8() {
LF5E8: A=nzv8(read8(0x0042));
LF5EA: A=nzv8(A & 0x03);
LF5EC: if (!Z) goto LF64D;
LF5EE: X=nzv16(0x518F);
LF5F1: B=nzv8(read8(0x0002));
LF5F3: B=nzv8(B & 0x1F);
LF5F5: X=u16(X+B);
LF5F6: X=nzv16(read16(X));
LF5F8: if (Z) goto LF64D;
LF5FA: A=nzv8(read8(u16(X+0x02)));
LF5FC: if (Z) goto LF64D;
LF5FE: if ((read8(0x003B) & 0x40) == 0x40) goto LF64A;
LF602: write8(0x003B,nzv8(read8(0x003B) | 0x40));
LF605: write16(0x0362,nzv16(X));
LF608: B=nzv8(read8(0x302E));
LF60B: write8(0x302F,nzv8(A));
LF60E: write8(0x0361,nzv8(A));
LF611: B=nzv8(read8(u16(X+0x04)));
LF613: write8(0x0365,nzv8(B));
LF616: I=1;
LF617: if (Z) goto LF632;
LF619: A=nzv8(read8(u16(X+0x03)));
LF61B: nzv8(A & 0xC0);
LF61D: if (!Z) goto LF632;
LF61F: Y=nzv16(read16(u16(X+0x05)));
LF622: push16(X);
LF623: X=nzv16(read16(u16(X+0x09)));
LF625: A=nzv8(read8(X));
LF627: write8(Y,nzv8(A));
LF62A: Y=inc16_z(Y);
LF62C: X=pull16();
LF62D: X=inc16_z(X);
LF62E: X=inc16_z(X);
LF62F: B=dec8(B);
LF630: if (!Z) goto LF622;
LF632: B=nzv8(0x01);
LF634: write8(0x0360,nzv8(B));
LF637: D=nzv16(read16(0x3FFC));
LF63A: call_resident(0xF3ED,0xF63D);
LF63D: B=nzv8(B | 0x04);
LF63F: write16(0x3FFC,nzv16(D));
LF642: cli_with_admission_rule();
LF643: A=nzv8(0x88);
LF645: write8(0x302D,nzv8(A));
LF648: goto LF64D;
LF64A: write8(0x003B,nzv8(read8(0x003B) | 0x20));
LF64D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F5E8  96 42  LDAA
 * F5EA  84 03  ANDA
 * F5EC  26 5F  BNE
 * F5EE  CE 51 8F  LDX
 * F5F1  D6 02  LDAB
 * F5F3  C4 1F  ANDB
 * F5F5  3A  ABX
 * F5F6  EE 00  LDX
 * F5F8  27 53  BEQ
 * F5FA  A6 02  LDAA
 * F5FC  27 4F  BEQ
 * F5FE  12 3B 40 48  BRSET
 * F602  14 3B 40  BSET
 * F605  FF 03 62  STX
 * F608  F6 30 2E  LDAB
 * F60B  B7 30 2F  STAA
 * F60E  B7 03 61  STAA
 * F611  E6 04  LDAB
 * F613  F7 03 65  STAB
 * F616  0F  SEI
 * F617  27 19  BEQ
 * F619  A6 03  LDAA
 * F61B  85 C0  BITA
 * F61D  26 13  BNE
 * F61F  1A EE 05  LDY
 * F622  3C  PSHX
 * F623  EE 09  LDX
 * F625  A6 00  LDAA
 * F627  18 A7 00  STAA
 * F62A  18 08  INY
 * F62C  38  PULX
 * F62D  08  INX
 * F62E  08  INX
 * F62F  5A  DECB
 * F630  26 F0  BNE
 * F632  C6 01  LDAB
 * F634  F7 03 60  STAB
 * F637  FC 3F FC  LDD
 * F63A  BD F3 ED  JSR
 * F63D  CA 04  ORAB
 * F63F  FD 3F FC  STD
 * F642  0E  CLI
 * F643  86 88  LDAA
 * F645  B7 30 2D  STAA
 * F648  20 03  BRA
 * F64A  14 3B 20  BSET
 * F64D  39  RTS
 */
