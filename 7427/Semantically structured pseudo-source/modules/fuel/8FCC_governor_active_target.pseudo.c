/* BMHM $31 — $8FCC–$900D.
 * Apply step to the retained word and lead to the transient target. Order floor reads.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_active_target_8FCC() {
L8FCC: B=nzv8(read8(0x0075));
L8FCE: nzv8(B & 0x44);
L8FD0: if (Z) goto L8FF8;
L8FD2: D=nzv16(read16(0x0286));
L8FD5: D=sub16(D,read16(0x028A));
L8FD8: if (C) goto L8FDF;
L8FDA: sub8(A,read8(0x50E2));
L8FDD: if (!C) goto L8FE5;
L8FDF: A=nzv8(read8(0x50E2));
L8FE2: transfer(0x9093);
L8FE5: write16(0x0286,nzv16(D));
L8FE8: D=sub16(D,read16(0x0290));
L8FEB: if (C) goto L8FF2;
L8FED: sub8(A,read8(0x50E2));
L8FF0: if (!C) goto L8FF5;
L8FF2: A=nzv8(read8(0x50E2));
L8FF5: transfer(0x9097);
L8FF8: D=nzv16(read16(0x0286));
L8FFB: D=add16(D,read16(0x028A));
L8FFE: if (!C) goto L9003;
L9000: D=nzv16(0xFFFF);
L9003: write16(0x0286,nzv16(D));
L9006: D=add16(D,read16(0x0290));
L9009: if (!C) goto L900D;
L900B: A=nzv8(0xFF);
L900D: transfer(0x9097);
}

/* Exact reviewed PC/byte anchors:
 * 8FCC  D6 75  LDAB
 * 8FCE  C5 44  BITB
 * 8FD0  27 26  BEQ
 * 8FD2  FC 02 86  LDD
 * 8FD5  B3 02 8A  SUBD
 * 8FD8  25 05  BCS
 * 8FDA  B1 50 E2  CMPA
 * 8FDD  24 06  BCC
 * 8FDF  B6 50 E2  LDAA
 * 8FE2  7E 90 93  JMP
 * 8FE5  FD 02 86  STD
 * 8FE8  B3 02 90  SUBD
 * 8FEB  25 05  BCS
 * 8FED  B1 50 E2  CMPA
 * 8FF0  24 03  BCC
 * 8FF2  B6 50 E2  LDAA
 * 8FF5  7E 90 97  JMP
 * 8FF8  FC 02 86  LDD
 * 8FFB  F3 02 8A  ADDD
 * 8FFE  24 03  BCC
 * 9000  CC FF FF  LDD
 * 9003  FD 02 86  STD
 * 9006  F3 02 90  ADDD
 * 9009  24 02  BCC
 * 900B  86 FF  LDAA
 * 900D  7E 90 97  JMP
 */
