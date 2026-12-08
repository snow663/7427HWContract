/* BMHM $31 — A5E5..A628;33 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_period_sample.c;pseudo-source/src/spark/spark_coordinates.c
 * Finding: Raw 3FC0 stored twice before optional scaling; stock 4141=08 yields zero low multiplier. Wrapped ASLD divisor, FDIV then XGDX publishes quotient083D. Separate low and rounded coordinates; reload083D before ADDD/SBCA, live A for A62A. Alternate AC71..AC9A already admitted.
 * Open scope: Live alias and interrupt permutations, joined execution of semantic notation, physical output acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; LSRD N=0, Z from result, C=old bit0, V=N xor C.
 * SBCA subtracts operand+incoming C, sets NZVC. FDIV follows machine-state contract.
 * Not compilable firmware.
 */
machine_state spark_period_sample_A5E5() {
    D=nzv16(read16(0x3FC0)); write16(0x005F,nzv16(D)); write16(0x01E8,nzv16(D)); // A5E5..A5EA
    X=nzv16(0x005F); A=nzv8(read8(0x4141)); B=nzv8(0x20);
    D=u16(A*B); C=bit(D,7); A=nzv8(B); // A5ED..A5F6
    if (!Z) { call_resident(0xF550,0xA5FC); write16(0x005F,nzv16(D)); } // A5F7..A5FC
    D=nzv16(read16(0x005F)); D=asld(D); swap(D,X);
    D=nzv16(0x0133); fdiv(); swap(D,X); // A5FE..A606
    write16(0x083D,nzv16(D)); (void)sub8(A,0x60); // A607/A60A
    if (!C) { D=add16(D,0x4080); if (C) A=nzv8(0xFF); } // A60C..A615
    else { D=asld(D); D=sub16(D,0x1F80); if (C) A=clear8(); } // A617..A61D
    write8(0x0061,nzv8(A)); // A61E
    D=nzv16(read16(0x083D)); D=add16(D,0x0080); A=sub8_with_borrow(A,0,C); // A620..A626
    write8(0x0062,nzv8(A)); transfer(0xA62A); // A628
}

/* Exact reviewed PC/byte anchors:
 * A5E5  FC 3F C0  LDD
 * A5E8  DD 5F  STD
 * A5EA  FD 01 E8  STD
 * A5ED  CE 00 5F  LDX
 * A5F0  B6 41 41  LDAA
 * A5F3  C6 20  LDAB
 * A5F5  3D  MUL
 * A5F6  17  TBA
 * A5F7  27 05  BEQ
 * A5F9  BD F5 50  JSR
 * A5FC  DD 5F  STD
 * A5FE  DC 5F  LDD
 * A600  05  ASLD
 * A601  8F  XGDX
 * A602  CC 01 33  LDD
 * A605  03  FDIV
 * A606  8F  XGDX
 * A607  FD 08 3D  STD
 * A60A  81 60  CMPA
 * A60C  25 09  BCS
 * A60E  C3 40 80  ADDD
 * A611  24 0B  BCC
 * A613  86 FF  LDAA
 * A615  20 07  BRA
 * A617  05  ASLD
 * A618  83 1F 80  SUBD
 * A61B  24 01  BCC
 * A61D  4F  CLRA
 * A61E  97 61  STAA
 * A620  FC 08 3D  LDD
 * A623  C3 00 80  ADDD
 * A626  82 00  SBCA
 * A628  97 62  STAA
 */
