/* BMHM $31 — $C271–$C2D5.
 * Preserve absolute override and the extended intermediate, rounding, signed high-byte adjustment and fractional byte behavior.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_base_curve_C271() {
LC271: A=nzv8(read8(Y));
LC274: B=nzv8(A);
LC275: if (!Z) goto LC2C3;
LC277: push16(X);
LC278: clear_memory8(0x0192);
LC27B: X=nzv16(0x6E2A);
LC27E: A=nzv8(read8(0x00E2));
LC280: A=asl8(A);
LC281: if (!C) goto LC285;
LC283: A=nzv8(0xFF);
LC285: call_resident(0xF4C1,0xC288);
LC288: X=pull16();
LC289: push8(A);
LC28A: B=nzv8(read8(X));
LC28C: D=u16(A*B); C=bit(D,7);
LC28D: write16(0x0190,nzv16(D));
LC290: B=pull8();
LC291: A=nzv8(read8(0x00B2));
LC293: call_resident(0xF4C1,0xC296);
LC296: D=u16(A*B); C=bit(D,7);
LC297: D=sub16(D,read16(0x0190));
LC29A: write8(0x0192,rol8(read8(0x0192)));
LC29D: write8(0x0192,neg8(read8(0x0192)));
LC2A0: D=asld(D);
LC2A1: write8(0x0192,rol8(read8(0x0192)));
LC2A4: A=add8(A,read8(X));
LC2A6: push8(B);
LC2A7: B=nzv8(read8(0x0192));
LC2AA: B=add8(B,0x00,C);
LC2AC: B=pull8();
LC2AD: if (N == V) goto LC2B1;
LC2AF: A=clear8();
LC2B0: B=clear8();
LC2B1: if (!Z) goto LC2C0;
LC2B3: write8(0x018F,nzv8(A));
LC2B6: B=add8(B,read8(0x018F));
LC2B9: if (!C) goto LC2C3;
LC2BB: D=add16(D,0x0101);
LC2BE: if (!C) goto LC2C3;
LC2C0: D=nzv16(0xFFFF);
LC2C3: A=sub8(A,0x80);
LC2C5: A=add8(A,read8(u16(Y+0x01)));
LC2C8: if (!V) goto LC2D1;
LC2CA: D=nzv16(0x7FFF);
LC2CD: B=add8(B,0x00,C);
LC2CF: A=add8(A,0x00,C);
LC2D1: A=add8(A,0x80);
LC2D3: write16(0x00F1,nzv16(D));
LC2D5: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C271  18 A6 00  LDAA
 * C274  16  TAB
 * C275  26 4C  BNE
 * C277  3C  PSHX
 * C278  7F 01 92  CLR
 * C27B  CE 6E 2A  LDX
 * C27E  96 E2  LDAA
 * C280  48  ASLA
 * C281  24 02  BCC
 * C283  86 FF  LDAA
 * C285  BD F4 C1  JSR
 * C288  38  PULX
 * C289  36  PSHA
 * C28A  E6 00  LDAB
 * C28C  3D  MUL
 * C28D  FD 01 90  STD
 * C290  33  PULB
 * C291  96 B2  LDAA
 * C293  BD F4 C1  JSR
 * C296  3D  MUL
 * C297  B3 01 90  SUBD
 * C29A  79 01 92  ROL
 * C29D  70 01 92  NEG
 * C2A0  05  ASLD
 * C2A1  79 01 92  ROL
 * C2A4  AB 00  ADDA
 * C2A6  37  PSHB
 * C2A7  F6 01 92  LDAB
 * C2AA  C9 00  ADCB
 * C2AC  33  PULB
 * C2AD  2C 02  BGE
 * C2AF  4F  CLRA
 * C2B0  5F  CLRB
 * C2B1  26 0D  BNE
 * C2B3  B7 01 8F  STAA
 * C2B6  FB 01 8F  ADDB
 * C2B9  24 08  BCC
 * C2BB  C3 01 01  ADDD
 * C2BE  24 03  BCC
 * C2C0  CC FF FF  LDD
 * C2C3  80 80  SUBA
 * C2C5  18 AB 01  ADDA
 * C2C8  28 07  BVC
 * C2CA  CC 7F FF  LDD
 * C2CD  C9 00  ADCB
 * C2CF  89 00  ADCA
 * C2D1  8B 80  ADDA
 * C2D3  DD F1  STD
 * C2D5  39  RTS
 */
