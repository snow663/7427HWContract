/* BMHM $31 — AADC..AB17;21 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_lower_limit.c
 * Finding: Transmission precedence bit08 then mask17 with independent samples, recovery TPS gate otherwise normal. Signed BLT uses N xor V; equal stores; early414A read retained.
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
machine_state spark_lower_limit_AADC() {
LAADC: A=nzv8(read8(0x015A));
LAADF: if (Z) goto LAAF7;
LAAE1: D=nzv16(read16(0x414A));
LAAE4: if (((read8(0x00A4) & 0x08))) goto LAAEF;
LAAE8: if ((!(read8(0x00A4) & 0x17))) goto LAAF7;
LAAEC: D=nzv16(read16(0x414C));
LAAEF: (void)sub16(D,read16(0x01EE));
LAAF3: if (N!=V) transfer(0xAB1A);
LAAF5: goto LAB17;
LAAF7: if ((!(read8(0x0051) & 0x20))) goto LAB0E;
LAAFB: A=nzv8(read8(0x01D9));
LAAFE: (void)sub8(A,read8(0x48DA));
LAB01: if (!C && !Z) goto LAB0E;
LAB03: D=nzv16(read16(0x4148));
LAB06: (void)sub16(D,read16(0x01EE));
LAB0A: if (N!=V) transfer(0xAB1A);
LAB0C: goto LAB17;
LAB0E: D=nzv16(read16(0x4146));
LAB11: (void)sub16(D,read16(0x01EE));
LAB15: if (N!=V) transfer(0xAB1A);
LAB17: write16(0x01EE,nzv16(D));
    transfer(0xAB1A);
}

/* Exact reviewed PC/byte anchors:
 * AADC  B6 01 5A  LDAA
 * AADF  27 16  BEQ
 * AAE1  FC 41 4A  LDD
 * AAE4  12 A4 08 07  BRSET
 * AAE8  13 A4 17 0B  BRCLR
 * AAEC  FC 41 4C  LDD
 * AAEF  1A B3 01 EE  CPD
 * AAF3  2D 25  BLT
 * AAF5  20 20  BRA
 * AAF7  13 51 20 13  BRCLR
 * AAFB  B6 01 D9  LDAA
 * AAFE  B1 48 DA  CMPA
 * AB01  22 0B  BHI
 * AB03  FC 41 48  LDD
 * AB06  1A B3 01 EE  CPD
 * AB0A  2D 0E  BLT
 * AB0C  20 09  BRA
 * AB0E  FC 41 46  LDD
 * AB11  1A B3 01 EE  CPD
 * AB15  2D 03  BLT
 * AB17  FD 01 EE  STD
 */
