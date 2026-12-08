/* BMHM $31 — AA33..AA7E;29 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/knock_burst.c
 * Finding: Burst expiry still subtracts gain even after clearing latch; following normal KR can execute on same pass. DEC memory wraps; arm path does not subtract.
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
machine_state knock_burst_AA33() {
LAA33: A=nzv8(read8(0x400F));
LAA36: (void)nzv8(A & 0x08);
LAA38: if (Z) transfer(0xAA81);
LAA3A: if (((read8(0x0050) & 0x10))) transfer(0xAA81);
LAA3E: A=nzv8(read8(0x0006));
LAA40: (void)sub8(A,read8(0x45DA));
LAA43: if (C || Z) transfer(0xAA81);
LAA45: if ((!(read8(0x006E) & 0x02))) goto LAA5E;
LAA49: write8(0x020E,dec8(read8(0x020E)));
LAA4C: if (!Z) goto LAA51;
LAA4E: write8(0x006E,nzv8(read8(0x006E) & ~ 0x02));
LAA51: D=nzv16(read16(0x01EE));
LAA54: B=sub8(B,read8(0x0842));
LAA57: A=sub8_with_borrow(A,0x00,C);
LAA59: write16(0x01EE,nzv16(D));
LAA5C: transfer(0xAA81);
LAA5E: A=nzv8(read8(0x01C0));
LAA61: (void)sub8(A,read8(0x46DF));
LAA64: if (!C) transfer(0xAA81);
LAA66: B=nzv8(read8(0x01D9));
LAA69: (void)sub8(B,read8(0x46E0));
LAA6C: if (!C) transfer(0xAA81);
LAA6E: B=sub8(B,read8(0x01DA));
LAA71: if (C) transfer(0xAA81);
LAA73: (void)sub8(B,read8(0x46E1));
LAA76: if (C) transfer(0xAA81);
LAA78: write8(0x006E,nzv8(read8(0x006E) | 0x02));
LAA7B: A=nzv8(read8(0x46E2));
LAA7E: write8(0x020E,nzv8(A));
    transfer(0xAA81);
}

/* Exact reviewed PC/byte anchors:
 * AA33  B6 40 0F  LDAA
 * AA36  85 08  BITA
 * AA38  27 47  BEQ
 * AA3A  12 50 10 43  BRSET
 * AA3E  96 06  LDAA
 * AA40  B1 45 DA  CMPA
 * AA43  23 3C  BLS
 * AA45  13 6E 02 15  BRCLR
 * AA49  7A 02 0E  DEC
 * AA4C  26 03  BNE
 * AA4E  15 6E 02  BCLR
 * AA51  FC 01 EE  LDD
 * AA54  F0 08 42  SUBB
 * AA57  82 00  SBCA
 * AA59  FD 01 EE  STD
 * AA5C  20 23  BRA
 * AA5E  B6 01 C0  LDAA
 * AA61  B1 46 DF  CMPA
 * AA64  24 1B  BCC
 * AA66  F6 01 D9  LDAB
 * AA69  F1 46 E0  CMPB
 * AA6C  24 13  BCC
 * AA6E  F0 01 DA  SUBB
 * AA71  25 0E  BCS
 * AA73  F1 46 E1  CMPB
 * AA76  25 09  BCS
 * AA78  14 6E 02  BSET
 * AA7B  B6 46 E2  LDAA
 * AA7E  B7 02 0E  STAA
 */
