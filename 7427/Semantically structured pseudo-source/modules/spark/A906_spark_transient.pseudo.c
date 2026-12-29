/* BMHM $31 — A906..A977;50 rooted starts
 * Admission: scoped_verified. Instruction-indexed machine-effect notation;
 * deliberately retain every local label, including otherwise dead register effects.
 * Legacy context: pseudo-source/src/spark/spark_transient.c
 * Finding: Disabled paths retain state; idle seeds baseline. Off-idle error stored before lag; byte offset wraps before cap. Second sign read and fresh correction sample determine add/subtract.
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
machine_state spark_transient_A906() {
LA906: A=nzv8(read8(0x0006));
LA908: (void)sub8(A,read8(0x46F2));
LA90B: if (C) transfer(0xA97A);
LA90D: (void)sub8(A,read8(0x46F3));
LA910: if (!C && !Z) transfer(0xA97A);
LA912: A=nzv8(read8(0x400F));
LA915: (void)nzv8(A & 0x80);
LA917: if (Z) transfer(0xA97A);
LA919: if ((!(read8(0x0050) & 0x80))) goto LA926;
LA91D: A=nzv8(read8(0x0837));
LA920: B=clear8();
LA921: write16(0x0838,nzv16(D));
LA924: transfer(0xA97A);
LA926: A=nzv8(read8(0x0063));
LA928: A=sub8(A,read8(0x0838));
LA92B: write8(0x083A,nzv8(A));
LA92E: X=nzv16(0x46F4);
LA931: A=nzv8(read8(0x01D9));
LA934: A=lsra(A);
LA935: A=lsra(A);
LA936: call_resident(0xF4C1,0xA939);
LA939: B=nzv8(A);
LA93A: A=nzv8(read8(0x0837));
LA93D: X=nzv16(read16(0x0838));
LA940: call_resident(0xF459,0xA943);
LA943: write16(0x0838,nzv16(D));
LA946: X=nzv16(0x46EC);
LA949: A=nzv8(read8(0x083A));
LA94C: if (!N) goto LA952;
LA94E: X=inc16_z(X);
LA94F: X=inc16_z(X);
LA950: X=inc16_z(X);
LA951: A=neg8(A);
LA952: B=nzv8(read8(X+0x00));
LA954: D=u16(A*B); C=bit(D,7);
LA955: A=add8(A,read8(X+0x01),0);
LA957: (void)sub8(A,read8(X+0x02));
LA959: if (C || Z) goto LA95D;
LA95B: A=nzv8(read8(X+0x02));
LA95D: write8(0x083B,nzv8(A));
LA960: A=nzv8(read8(0x083A));
LA963: if (!N) goto LA96F;
LA965: D=nzv16(read16(0x01FD));
LA968: B=add8(B,read8(0x083B),0);
LA96B: A=add8(A,0x00,C);
LA96D: goto LA977;
LA96F: D=nzv16(read16(0x01FD));
LA972: B=sub8(B,read8(0x083B));
LA975: A=sub8_with_borrow(A,0x00,C);
LA977: write16(0x01FD,nzv16(D));
    transfer(0xA97A);
}

/* Exact reviewed PC/byte anchors:
 * A906  96 06  LDAA
 * A908  B1 46 F2  CMPA
 * A90B  25 6D  BCS
 * A90D  B1 46 F3  CMPA
 * A910  22 68  BHI
 * A912  B6 40 0F  LDAA
 * A915  85 80  BITA
 * A917  27 61  BEQ
 * A919  13 50 80 09  BRCLR
 * A91D  B6 08 37  LDAA
 * A920  5F  CLRB
 * A921  FD 08 38  STD
 * A924  20 54  BRA
 * A926  96 63  LDAA
 * A928  B0 08 38  SUBA
 * A92B  B7 08 3A  STAA
 * A92E  CE 46 F4  LDX
 * A931  B6 01 D9  LDAA
 * A934  44  LSRA
 * A935  44  LSRA
 * A936  BD F4 C1  JSR
 * A939  16  TAB
 * A93A  B6 08 37  LDAA
 * A93D  FE 08 38  LDX
 * A940  BD F4 59  JSR
 * A943  FD 08 38  STD
 * A946  CE 46 EC  LDX
 * A949  B6 08 3A  LDAA
 * A94C  2A 04  BPL
 * A94E  08  INX
 * A94F  08  INX
 * A950  08  INX
 * A951  40  NEGA
 * A952  E6 00  LDAB
 * A954  3D  MUL
 * A955  AB 01  ADDA
 * A957  A1 02  CMPA
 * A959  23 02  BLS
 * A95B  A6 02  LDAA
 * A95D  B7 08 3B  STAA
 * A960  B6 08 3A  LDAA
 * A963  2A 0A  BPL
 * A965  FC 01 FD  LDD
 * A968  FB 08 3B  ADDB
 * A96B  89 00  ADCA
 * A96D  20 08  BRA
 * A96F  FC 01 FD  LDD
 * A972  F0 08 3B  SUBB
 * A975  82 00  SBCA
 * A977  FD 01 FD  STD
 */
