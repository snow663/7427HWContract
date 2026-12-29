/* BMHM $31 — AA81..AADB;42 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/knock_retard.c
 * Finding: Literal SEI/read/CLR/CLI; low speed AND RPM retains old020C without subtracting. Fault bypasses cap; ASLD carry bypasses old020C. TSX stack operand read and INS preserved.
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
machine_state knock_retard_AA81() {
LAA81: I=1;
LAA82: B=nzv8(read8(0x020D));
LAA85: clear_memory8(0x020D);
LAA88: cli_with_admission_rule();
LAA89: if (((read8(0x006E) & 0x02))) goto LAA9A;
LAA8D: if ((!(read8(0x0016) & 0x60))) goto LAA93;
LAA91: goto LAA9D;
LAA93: A=nzv8(read8(0x0006));
LAA95: (void)sub8(A,read8(0x45DA));
LAA98: if (!C) goto LAA9D;
LAA9A: A=clear8();
LAA9B: goto LAACB;
LAA9D: A=nzv8(read8(0x0284));
LAAA0: (void)sub8(A,read8(0x45D8));
LAAA3: if (!C) goto LAAAC;
LAAA5: A=nzv8(read8(0x0063));
LAAA7: (void)sub8(A,read8(0x45D9));
LAAAA: if (C) transfer(0xAADC);
LAAAC: if ((!(read8(0x0019) & 0x10))) goto LAAB5;
LAAB0: A=nzv8(read8(0x4E77));
LAAB3: goto LAACB;
LAAB5: A=nzv8(read8(0x0843));
LAAB8: D=u16(A*B); C=bit(D,7);
LAAB9: D=asld(D);
LAABA: if (C) goto LAAC1;
LAABC: A=add8(A,read8(0x020C),0);
LAABF: if (!C) goto LAAC3;
LAAC1: A=nzv8(0xFF);
LAAC3: B=nzv8(A);
LAAC4: A=nzv8(read8(0x0844));
LAAC7: (void)sub8(A,B);
LAAC8: if (C || Z) goto LAACB;
LAACA: A=nzv8(B);
LAACB: write8(0x020C,nzv8(A));
LAACE: A=lsra(A);
LAACF: push8(A);
LAAD0: X=u16(SP+1);
LAAD1: D=nzv16(read16(0x01EE));
LAAD4: B=sub8(B,read8(X+0x00));
LAAD6: A=sub8_with_borrow(A,0x00,C);
LAAD8: write16(0x01EE,nzv16(D));
LAADB: SP=u16(SP+1);
    transfer(0xAADC);
}

/* Exact reviewed PC/byte anchors:
 * AA81  0F  SEI
 * AA82  F6 02 0D  LDAB
 * AA85  7F 02 0D  CLR
 * AA88  0E  CLI
 * AA89  12 6E 02 0D  BRSET
 * AA8D  13 16 60 02  BRCLR
 * AA91  20 0A  BRA
 * AA93  96 06  LDAA
 * AA95  B1 45 DA  CMPA
 * AA98  24 03  BCC
 * AA9A  4F  CLRA
 * AA9B  20 2E  BRA
 * AA9D  B6 02 84  LDAA
 * AAA0  B1 45 D8  CMPA
 * AAA3  24 07  BCC
 * AAA5  96 63  LDAA
 * AAA7  B1 45 D9  CMPA
 * AAAA  25 30  BCS
 * AAAC  13 19 10 05  BRCLR
 * AAB0  B6 4E 77  LDAA
 * AAB3  20 16  BRA
 * AAB5  B6 08 43  LDAA
 * AAB8  3D  MUL
 * AAB9  05  ASLD
 * AABA  25 05  BCS
 * AABC  BB 02 0C  ADDA
 * AABF  24 02  BCC
 * AAC1  86 FF  LDAA
 * AAC3  16  TAB
 * AAC4  B6 08 44  LDAA
 * AAC7  11  CBA
 * AAC8  23 01  BLS
 * AACA  17  TBA
 * AACB  B7 02 0C  STAA
 * AACE  44  LSRA
 * AACF  36  PSHA
 * AAD0  30  TSX
 * AAD1  FC 01 EE  LDD
 * AAD4  E0 00  SUBB
 * AAD6  82 00  SBCA
 * AAD8  FD 01 EE  STD
 * AADB  31  INS
 */
