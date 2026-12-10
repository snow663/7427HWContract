/* BMHM $31 — $B1CF–$B1EF.
 * Round the learned zero as a wrapped word. Floor the raw subtraction,
 * scale the result and store 01A6 even when the fuel caller substitutes TPS.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state throttle_normalize_B1CF() {
LB1CF: D=nzv16(read16(0x02F6));
LB1D2: D=add16(D,0x0080);
LB1D5: B=nzv8(A);
LB1D6: A=nzv8(read8(0x00A6));
LB1D8: A=sub8(A,B);
LB1D9: if (!C) goto LB1DC;
LB1DB: A=clear8();
LB1DC: B=nzv8(read8(0x5B26));
LB1DF: D=u16(A*B); C=bit(D,7);
LB1E0: D=add16(D,0x0020);
LB1E3: D=asld(D);
LB1E4: if (C) goto LB1E9;
LB1E6: D=asld(D);
LB1E7: if (!C) goto LB1EC;
LB1E9: D=nzv16(0xFFFF);
LB1EC: write8(0x01A6,nzv8(A));
LB1EF: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B1CF  FC 02 F6  LDD
 * B1D2  C3 00 80  ADDD
 * B1D5  16  TAB
 * B1D6  96 A6  LDAA
 * B1D8  10  SBA
 * B1D9  24 01  BCC
 * B1DB  4F  CLRA
 * B1DC  F6 5B 26  LDAB
 * B1DF  3D  MUL
 * B1E0  C3 00 20  ADDD
 * B1E3  05  ASLD
 * B1E4  25 03  BCS
 * B1E6  05  ASLD
 * B1E7  24 03  BCC
 * B1E9  CC FF FF  LDD
 * B1EC  B7 01 A6  STAA
 * B1EF  39  RTS
 */
