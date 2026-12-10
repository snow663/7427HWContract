/* BMHM $31 — $7FD8–$802F.
 * Stage the density/temperature quotient and apply VE, then split native
 * period and flow division results across the stack and registers.
 * IDIV returns quotient in X and remainder in D. A zero divisor sets C,
 * returns X=FFFF and leaves the remainder unspecified. V clears and Z
 * reflects the quotient.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state base_pulse_7FD8() {
L7FD8: D=nzv16(read16(0x0257));
L7FDB: X=nzv16(read16(0x0236));
L7FDE: fdiv();
L7FDF: push16(X);
L7FE0: X=u16(SP+1);
L7FE1: A=nzv8(read8(0x4D94));
L7FE4: call_resident(0xF550,0x7FE7);
L7FE7: X=pull16();
L7FE8: write16(0x0238,nzv16(D));
L7FEB: A=nzv8(read8(0x0231));
L7FEE: X=nzv16(0x0238);
L7FF1: call_resident(0xF550,0x7FF4);
L7FF4: write16(0x0234,nzv16(D));
L7FF7: X=nzv16(read16(0x01E8));
L7FFA: idiv();
L7FFB: push16(X);
L7FFC: X=nzv16(read16(0x01E8));
L7FFF: fdiv();
L8000: swap(D,X);
L8001: B=nzv8(A);
L8002: A=pull8();
L8003: test8(A);
L8004: A=pull8();
L8005: if (!Z) goto L800A;
L8007: D=asld(D);
L8008: if (!C) goto L800D;
L800A: D=nzv16(0xFFFF);
L800D: write16(0x0232,nzv16(D));
L8010: X=nzv16(read16(0x0234));
L8013: A=nzv8(read8(0x024A));
L8016: B=clear8();
L8017: swap(D,X);
L8018: D=lsrd(D);
L8019: D=lsrd(D);
L801A: fdiv();
L801B: swap(D,X);
L801C: X=nzv16(read16(0x4D92));
L801F: idiv();
L8020: push16(X);
L8021: X=nzv16(read16(0x4D92));
L8024: fdiv();
L8025: swap(D,X);
L8026: B=nzv8(A);
L8027: A=pull8();
L8028: test8(A);
L8029: A=pull8();
L802A: if (Z) goto L802F;
L802C: D=nzv16(0xFFFF);
L802F: write16(0x024E,nzv16(D));
    transfer(0x8032); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7FD8  FC 02 57  LDD
 * 7FDB  FE 02 36  LDX
 * 7FDE  03  FDIV
 * 7FDF  3C  PSHX
 * 7FE0  30  TSX
 * 7FE1  B6 4D 94  LDAA
 * 7FE4  BD F5 50  JSR
 * 7FE7  38  PULX
 * 7FE8  FD 02 38  STD
 * 7FEB  B6 02 31  LDAA
 * 7FEE  CE 02 38  LDX
 * 7FF1  BD F5 50  JSR
 * 7FF4  FD 02 34  STD
 * 7FF7  FE 01 E8  LDX
 * 7FFA  02  IDIV
 * 7FFB  3C  PSHX
 * 7FFC  FE 01 E8  LDX
 * 7FFF  03  FDIV
 * 8000  8F  XGDX
 * 8001  16  TAB
 * 8002  32  PULA
 * 8003  4D  TSTA
 * 8004  32  PULA
 * 8005  26 03  BNE
 * 8007  05  ASLD
 * 8008  24 03  BCC
 * 800A  CC FF FF  LDD
 * 800D  FD 02 32  STD
 * 8010  FE 02 34  LDX
 * 8013  B6 02 4A  LDAA
 * 8016  5F  CLRB
 * 8017  8F  XGDX
 * 8018  04  LSRD
 * 8019  04  LSRD
 * 801A  03  FDIV
 * 801B  8F  XGDX
 * 801C  FE 4D 92  LDX
 * 801F  02  IDIV
 * 8020  3C  PSHX
 * 8021  FE 4D 92  LDX
 * 8024  03  FDIV
 * 8025  8F  XGDX
 * 8026  16  TAB
 * 8027  32  PULA
 * 8028  4D  TSTA
 * 8029  32  PULA
 * 802A  27 03  BEQ
 * 802C  CC FF FF  LDD
 * 802F  FD 02 4E  STD
 */
