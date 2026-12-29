/* BMHM $31 — AB1A..AB41;15 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_service.c
 * Finding: Service edits follow signed limits; independent indexed flag reads, optional zero, wrapping byte adjustment. Both command stores unconditional; no final clamp.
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
machine_state spark_service_AB1A() {
LAB1A: D=nzv16(read16(0x01EE));
LAB1D: if ((!(read8(0x003B) & 0x10))) goto LAB3E;
LAB21: X=nzv16(0x0395);
LAB24: if ((!(read8(X+0x00) & 0x08))) goto LAB3E;
LAB28: if (((read8(X+0x00) & 0x10))) goto LAB2E;
LAB2C: A=clear8();
LAB2D: B=clear8();
LAB2E: if (((read8(X+0x00) & 0x20))) goto LAB39;
LAB32: B=add8(B,read8(0x0398),0);
LAB35: A=add8(A,0x00,C);
LAB37: goto LAB3E;
LAB39: B=sub8(B,read8(0x0398));
LAB3C: A=sub8_with_borrow(A,0x00,C);
LAB3E: write16(0x01EE,nzv16(D));
LAB41: write16(0x01F0,nzv16(D));
    transfer(0xAB44);
}

/* Exact reviewed PC/byte anchors:
 * AB1A  FC 01 EE  LDD
 * AB1D  13 3B 10 1D  BRCLR
 * AB21  CE 03 95  LDX
 * AB24  1F 00 08 16  BRCLR
 * AB28  1E 00 10 02  BRSET
 * AB2C  4F  CLRA
 * AB2D  5F  CLRB
 * AB2E  1E 00 20 07  BRSET
 * AB32  FB 03 98  ADDB
 * AB35  89 00  ADCA
 * AB37  20 05  BRA
 * AB39  F0 03 98  SUBB
 * AB3C  82 00  SBCA
 * AB3E  FD 01 EE  STD
 * AB41  FD 01 F0  STD
 */
