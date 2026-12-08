/* BMHM $31 — A97A..A9DD;41 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_decel.c
 * Finding: Shared startup/recovery word01F2. DFCO saves and subtracts retard; expiration clears latch but still applies recovery in same call. Fresh0208 read after rounded product.
 * Open scope: Live bus, CCR/stack and interrupt permutations, joined semantic execution, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand; BGT=!Z && N==V, BLT=N!=V.
 * NEG/ASL set NZVC; LSR sets N=0, Z, C=old bit0, V=N xor C.
 * BIT/loads/stores set NZV and preserve C; INC/DEC preserve C.
 * MUL sets C from bit7, ABX/TSX/INS preserve flags. INX changes Z only.
 * CLR sets Z and clears N,V,C. transfer is nonreturning.
 * call_external pushes real return address; arbitrary supplied-code effects.
 * Not compilable firmware.
 */
machine_state spark_decel_A97A() {
LA97A: D=nzv16(read16(0x01FD));
LA97D: if ((!(read8(0x0046) & 0x08))) goto LA9A3;
LA981: write8(0x0051,nzv8(read8(0x0051) | 0x20));
LA984: A=clear8();
LA985: B=clear8();
LA986: write16(0x01F2,nzv16(D));
LA989: B=nzv8(read8(0x4152));
LA98C: A=nzv8(read8(0x01F9));
LA98F: A=sub8(A,read8(0x413C));
LA992: if (N) goto LA996;
LA994: A=add8(A,B,0);
LA995: B=nzv8(A);
LA996: write8(0x0208,nzv8(B));
LA999: D=nzv16(read16(0x01FD));
LA99C: B=sub8(B,read8(0x0208));
LA99F: A=sub8_with_borrow(A,0x00,C);
LA9A1: goto LA9DD;
LA9A3: if ((!(read8(0x0051) & 0x20))) transfer(0xA9E0);
LA9A7: B=nzv8(read8(0x414F));
LA9AA: A=nzv8(read8(0x01D9));
LA9AD: (void)sub8(A,read8(0x4151));
LA9B0: if (C || Z) goto LA9B5;
LA9B2: B=nzv8(read8(0x4150));
LA9B5: X=nzv16(read16(0x01F2));
LA9B8: (void)sub16(X,0xFEF0);
LA9BB: if (!C && !Z) goto LA9C7;
LA9BD: A=nzv8(0xFF);
LA9BF: call_resident(0xF459,0xA9C2);
LA9C2: write16(0x01F2,nzv16(D));
LA9C5: goto LA9CA;
LA9C7: write8(0x0051,nzv8(read8(0x0051) & ~ 0x20));
LA9CA: B=nzv8(read8(0x0208));
LA9CD: A=nzv8(read8(0x01F2));
LA9D0: D=u16(A*B); C=bit(D,7);
LA9D1: A=add8(A,0x00,C);
LA9D3: B=nzv8(A);
LA9D4: A=clear8();
LA9D5: D=add16(D,read16(0x01FD));
LA9D8: B=sub8(B,read8(0x0208));
LA9DB: A=sub8_with_borrow(A,0x00,C);
LA9DD: write16(0x01FD,nzv16(D));
    transfer(0xA9E0);
}

/* Exact reviewed PC/byte anchors:
 * A97A  FC 01 FD  LDD
 * A97D  13 46 08 22  BRCLR
 * A981  14 51 20  BSET
 * A984  4F  CLRA
 * A985  5F  CLRB
 * A986  FD 01 F2  STD
 * A989  F6 41 52  LDAB
 * A98C  B6 01 F9  LDAA
 * A98F  B0 41 3C  SUBA
 * A992  2B 02  BMI
 * A994  1B  ABA
 * A995  16  TAB
 * A996  F7 02 08  STAB
 * A999  FC 01 FD  LDD
 * A99C  F0 02 08  SUBB
 * A99F  82 00  SBCA
 * A9A1  20 3A  BRA
 * A9A3  13 51 20 39  BRCLR
 * A9A7  F6 41 4F  LDAB
 * A9AA  B6 01 D9  LDAA
 * A9AD  B1 41 51  CMPA
 * A9B0  23 03  BLS
 * A9B2  F6 41 50  LDAB
 * A9B5  FE 01 F2  LDX
 * A9B8  8C FE F0  CPX
 * A9BB  22 0A  BHI
 * A9BD  86 FF  LDAA
 * A9BF  BD F4 59  JSR
 * A9C2  FD 01 F2  STD
 * A9C5  20 03  BRA
 * A9C7  15 51 20  BCLR
 * A9CA  F6 02 08  LDAB
 * A9CD  B6 01 F2  LDAA
 * A9D0  3D  MUL
 * A9D1  89 00  ADCA
 * A9D3  16  TAB
 * A9D4  4F  CLRA
 * A9D5  F3 01 FD  ADDD
 * A9D8  F0 02 08  SUBB
 * A9DB  82 00  SBCA
 * A9DD  FD 01 FD  STD
 */
