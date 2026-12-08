/* BMHM $31 — A84E..A903;87 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_idle.c
 * Finding: Idle direction uses unsigned SUBD borrow, not N; overflow path still executes the discarded subtraction. Actual stack holds curve pointer and amplitude; large-error coordinate uses carry and high-byte threshold; only positive correction capped.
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
machine_state spark_idle_A84E() {
LA84E: X=nzv16(read16(0x00FD));
LA850: (void)sub16(X,read16(0x415E));
LA853: if (!C) goto LA857;
LA855: goto LA8B1;
LA857: X=nzv16(0x4502);
LA85A: A=nzv8(read8(0x0284));
LA85D: (void)sub8(A,read8(0x415A));
LA860: if (!C) goto LA8B1;
LA862: A=nzv8(read8(0x415B));
LA865: if ((!(read8(0x0050) & 0x40))) goto LA86C;
LA869: A=nzv8(read8(0x415C));
LA86C: (void)sub8(A,read8(0x01D9));
LA86F: if (!C && !Z) goto LA873;
LA871: goto LA8B1;
LA873: B=nzv8(read8(0x0006));
LA875: (void)sub8(B,read8(0x415D));
LA878: if (C || Z) goto LA8B1;
LA87A: B=clear8();
LA87B: A=nzv8(read8(0x0857));
LA87E: if (((read8(0x0050) & 0x80))) goto LA88E;
LA882: A=add8(A,read8(0x4160),0);
LA885: if (!C) goto LA88E;
LA887: write8(0x0053,nzv8(read8(0x0053) & ~ 0x01));
LA88A: D=sub16(D,read16(0x0063));
LA88C: goto LA8B1;
LA88E: D=sub16(D,read16(0x0063));
LA890: if (C) goto LA897;
LA892: write8(0x0053,nzv8(read8(0x0053) & ~ 0x01));
LA895: goto LA8A1;
LA897: write8(0x0053,nzv8(read8(0x0053) | 0x01));
LA89A: A=neg8(A);
LA89B: B=neg8(B);
LA89C: A=sub8_with_borrow(A,0x00,C);
LA89E: X=nzv16(0x44F0);
LA8A1: push16(X);
LA8A2: D=asld(D);
LA8A3: if (C) goto LA8AD;
LA8A5: (void)sub8(A,0x08);
LA8A7: if (C) goto LA8B7;
LA8A9: A=add8(A,0x38,0);
LA8AB: if (!C) goto LA8BA;
LA8AD: A=nzv8(0xFF);
LA8AF: goto LA8BA;
LA8B1: write8(0x0050,nzv8(read8(0x0050) & ~ 0x40));
LA8B4: transfer(0xA906);
LA8B7: D=asld(D);
LA8B8: D=asld(D);
LA8B9: D=asld(D);
LA8BA: call_resident(0xF499,0xA8BD);
LA8BD: X=pull16();
LA8BE: push8(A);
LA8BF: B=nzv8(0x08);
LA8C1: X=u16(X+B);
LA8C2: A=nzv8(read8(0x01C0));
LA8C5: call_resident(0xF499,0xA8C8);
LA8C8: B=pull8();
LA8C9: D=u16(A*B); C=bit(D,7);
LA8CA: if ((!(read8(0x0053) & 0x01))) goto LA8CF;
LA8CE: A=neg8(A);
LA8CF: push8(A);
LA8D0: X=nzv16(0x451B);
LA8D3: A=nzv8(read8(0x006C));
LA8D5: A=sub8(A,0x60);
LA8D7: if (!C) goto LA8DC;
LA8D9: A=clear8();
LA8DA: goto LA8E2;
LA8DC: (void)sub8(A,0x3F);
LA8DE: if (C || Z) goto LA8E2;
LA8E0: A=nzv8(0x3F);
LA8E2: A=asla(A);
LA8E3: A=asla(A);
LA8E4: call_resident(0xF4C1,0xA8E7);
LA8E7: B=pull8();
LA8E8: A=add8(A,B,0);
LA8E9: A=sub8(A,read8(0x4514));
LA8EC: if (N) goto LA8FA;
LA8EE: (void)sub8(A,read8(0x4515));
LA8F1: if (C || Z) goto LA8F6;
LA8F3: A=nzv8(read8(0x4515));
LA8F6: B=nzv8(A);
LA8F7: A=clear8();
LA8F8: goto LA8FD;
LA8FA: B=nzv8(A);
LA8FB: A=nzv8(0xFF);
LA8FD: D=add16(D,read16(0x01FD));
LA900: write16(0x01FD,nzv16(D));
LA903: write8(0x0050,nzv8(read8(0x0050) | 0x40));
    transfer(0xA906);
}

/* Exact reviewed PC/byte anchors:
 * A84E  DE FD  LDX
 * A850  BC 41 5E  CPX
 * A853  24 02  BCC
 * A855  20 5A  BRA
 * A857  CE 45 02  LDX
 * A85A  B6 02 84  LDAA
 * A85D  B1 41 5A  CMPA
 * A860  24 4F  BCC
 * A862  B6 41 5B  LDAA
 * A865  13 50 40 03  BRCLR
 * A869  B6 41 5C  LDAA
 * A86C  B1 01 D9  CMPA
 * A86F  22 02  BHI
 * A871  20 3E  BRA
 * A873  D6 06  LDAB
 * A875  F1 41 5D  CMPB
 * A878  23 37  BLS
 * A87A  5F  CLRB
 * A87B  B6 08 57  LDAA
 * A87E  12 50 80 0C  BRSET
 * A882  BB 41 60  ADDA
 * A885  24 07  BCC
 * A887  15 53 01  BCLR
 * A88A  93 63  SUBD
 * A88C  20 23  BRA
 * A88E  93 63  SUBD
 * A890  25 05  BCS
 * A892  15 53 01  BCLR
 * A895  20 0A  BRA
 * A897  14 53 01  BSET
 * A89A  40  NEGA
 * A89B  50  NEGB
 * A89C  82 00  SBCA
 * A89E  CE 44 F0  LDX
 * A8A1  3C  PSHX
 * A8A2  05  ASLD
 * A8A3  25 08  BCS
 * A8A5  81 08  CMPA
 * A8A7  25 0E  BCS
 * A8A9  8B 38  ADDA
 * A8AB  24 0D  BCC
 * A8AD  86 FF  LDAA
 * A8AF  20 09  BRA
 * A8B1  15 50 40  BCLR
 * A8B4  7E A9 06  JMP
 * A8B7  05  ASLD
 * A8B8  05  ASLD
 * A8B9  05  ASLD
 * A8BA  BD F4 99  JSR
 * A8BD  38  PULX
 * A8BE  36  PSHA
 * A8BF  C6 08  LDAB
 * A8C1  3A  ABX
 * A8C2  B6 01 C0  LDAA
 * A8C5  BD F4 99  JSR
 * A8C8  33  PULB
 * A8C9  3D  MUL
 * A8CA  13 53 01 01  BRCLR
 * A8CE  40  NEGA
 * A8CF  36  PSHA
 * A8D0  CE 45 1B  LDX
 * A8D3  96 6C  LDAA
 * A8D5  80 60  SUBA
 * A8D7  24 03  BCC
 * A8D9  4F  CLRA
 * A8DA  20 06  BRA
 * A8DC  81 3F  CMPA
 * A8DE  23 02  BLS
 * A8E0  86 3F  LDAA
 * A8E2  48  ASLA
 * A8E3  48  ASLA
 * A8E4  BD F4 C1  JSR
 * A8E7  33  PULB
 * A8E8  1B  ABA
 * A8E9  B0 45 14  SUBA
 * A8EC  2B 0C  BMI
 * A8EE  B1 45 15  CMPA
 * A8F1  23 03  BLS
 * A8F3  B6 45 15  LDAA
 * A8F6  16  TAB
 * A8F7  4F  CLRA
 * A8F8  20 03  BRA
 * A8FA  16  TAB
 * A8FB  86 FF  LDAA
 * A8FD  F3 01 FD  ADDD
 * A900  FD 01 FD  STD
 * A903  14 50 40  BSET
 */
