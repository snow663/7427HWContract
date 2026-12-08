/* BMHM $31 — A466..A4B0;37 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/spark_load.c
 * Finding: Vacuum calculation forces positive delta to at least one, negates the scaled byte, and rereads MAP for separate load coordinate. Normalized load uses numerator word0257 and divisor01CE high byte, FDIV overflow and literal shift/cap.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * D aliases A:B. Compare preserves operand. Loads/stores set NZV, preserve C.
 * MUL only changes C from product bit7. FDIV uses the documented indeterminate
 * remainder on overflow. XGDX, PSH/PUL, TSX preserve flags. transfer nonreturning.
 * Not compilable firmware.
 */
machine_state spark_load_A466() {
LA466: B=nzv8(0x97);
LA468: A=nzv8(read8(0x02F4));
LA46B: A=sub8(A,read8(0x01C6));
LA46E: if (!C && !Z) goto LA472;
LA470: A=nzv8(0x01);
LA472: D=u16(A*B); C=bit(D,7);
LA473: D=add16(D,0x0040);
LA476: D=asld(D);
LA477: if (!C) goto LA47C;
LA479: D=nzv16(0xFFFF);
LA47C: A=neg8(A);
LA47D: write8(0x01C9,nzv8(A));
LA480: B=nzv8(0x97);
LA482: A=nzv8(read8(0x01C6));
LA485: A=sub8(A,0x1A);
LA487: if (!C) goto LA48C;
LA489: A=clear8();
LA48A: goto LA496;
LA48C: D=u16(A*B); C=bit(D,7);
LA48D: D=add16(D,0x0040);
LA490: D=asld(D);
LA491: if (!C) goto LA496;
LA493: D=nzv16(0xFFFF);
LA496: write8(0x01C0,nzv8(A));
LA499: A=nzv8(read8(0x01CE));
LA49C: B=clear8();
LA49D: X=nzv16(read16(0x0257));
LA4A0: swap(D,X);
LA4A1: fdiv();
LA4A2: swap(D,X);
LA4A3: D=sub16(D,0x2000);
LA4A6: if (!C) goto LA4AB;
LA4A8: D=nzv16(0x0000);
LA4AB: D=asld(D);
LA4AC: if (!C) goto LA4B0;
LA4AE: A=nzv8(0xFF);
LA4B0: write8(0x01CF,nzv8(A));
    transfer(0xA4B3);
}

/* Exact reviewed PC/byte anchors:
 * A466  C6 97  LDAB
 * A468  B6 02 F4  LDAA
 * A46B  B0 01 C6  SUBA
 * A46E  22 02  BHI
 * A470  86 01  LDAA
 * A472  3D  MUL
 * A473  C3 00 40  ADDD
 * A476  05  ASLD
 * A477  24 03  BCC
 * A479  CC FF FF  LDD
 * A47C  40  NEGA
 * A47D  B7 01 C9  STAA
 * A480  C6 97  LDAB
 * A482  B6 01 C6  LDAA
 * A485  80 1A  SUBA
 * A487  24 03  BCC
 * A489  4F  CLRA
 * A48A  20 0A  BRA
 * A48C  3D  MUL
 * A48D  C3 00 40  ADDD
 * A490  05  ASLD
 * A491  24 03  BCC
 * A493  CC FF FF  LDD
 * A496  B7 01 C0  STAA
 * A499  B6 01 CE  LDAA
 * A49C  5F  CLRB
 * A49D  FE 02 57  LDX
 * A4A0  8F  XGDX
 * A4A1  03  FDIV
 * A4A2  8F  XGDX
 * A4A3  83 20 00  SUBD
 * A4A6  24 03  BCC
 * A4A8  CC 00 00  LDD
 * A4AB  05  ASLD
 * A4AC  24 02  BCC
 * A4AE  86 FF  LDAA
 * A4B0  B7 01 CF  STAA
 */
