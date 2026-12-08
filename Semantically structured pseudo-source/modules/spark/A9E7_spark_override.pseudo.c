/* BMHM $31 — A9E7..AA17;19 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_override.c
 * Finding: Disabled retains latch; enabled request, strict coolant and entry/retained TPS gates. Success replaces entire composite; failure clears latch.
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
machine_state spark_override_A9E7() {
LA9E7: A=nzv8(read8(0x4E90));
LA9EA: (void)nzv8(A & 0x02);
LA9EC: if (Z) transfer(0xAA1A);
LA9EE: if ((!(read8(0x0036) & 0x20))) goto LAA17;
LA9F2: A=nzv8(read8(0x0006));
LA9F4: (void)sub8(A,read8(0x4161));
LA9F7: if (C || Z) goto LAA17;
LA9F9: A=nzv8(read8(0x01D9));
LA9FC: if (((read8(0x0053) & 0x10))) goto LAA07;
LAA00: (void)sub8(A,read8(0x4164));
LAA03: if (!C && !Z) goto LAA17;
LAA05: goto LAA0C;
LAA07: (void)sub8(A,read8(0x4165));
LAA0A: if (!C && !Z) goto LAA17;
LAA0C: D=nzv16(read16(0x4162));
LAA0F: write16(0x01FD,nzv16(D));
LAA12: write8(0x0053,nzv8(read8(0x0053) | 0x10));
LAA15: transfer(0xAA1A);
LAA17: write8(0x0053,nzv8(read8(0x0053) & ~ 0x10));
    transfer(0xAA1A);
}

/* Exact reviewed PC/byte anchors:
 * A9E7  B6 4E 90  LDAA
 * A9EA  85 02  BITA
 * A9EC  27 2C  BEQ
 * A9EE  13 36 20 25  BRCLR
 * A9F2  96 06  LDAA
 * A9F4  B1 41 61  CMPA
 * A9F7  23 1E  BLS
 * A9F9  B6 01 D9  LDAA
 * A9FC  12 53 10 07  BRSET
 * AA00  B1 41 64  CMPA
 * AA03  22 12  BHI
 * AA05  20 05  BRA
 * AA07  B1 41 65  CMPA
 * AA0A  22 0B  BHI
 * AA0C  FC 41 62  LDD
 * AA0F  FD 01 FD  STD
 * AA12  14 53 10  BSET
 * AA15  20 03  BRA
 * AA17  15 53 10  BCLR
 */
