/* BMHM $31 — $E58C–$E5CE.
 * Preserve the capture record, count wrap and paired divide. An unchanged count can return the remaining timeout without replacing saved speed.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_capture_e58c_E58C() {
LE58C: A=nzv8(read8(u16(Y+0x08)));
LE58F: A=sub8(A,read8(Y));
LE592: if (!Z) goto LE5A4;
LE594: B=nzv8(read8(u16(Y+0x03)));
LE597: if (Z) goto LE59F;
LE599: B=dec8(B);
LE59A: write8(u16(Y+0x03),nzv8(B));
LE59D: if (!Z) goto LE5CE;
LE59F: write16(u16(Y+0x04),nzv16(D));
LE5A2: goto LE5CE;
LE5A4: push8(B);
LE5A5: B=nzv8(read8(u16(Y+0x03)));
LE5A8: if (Z) goto LE5BB;
LE5AA: B=nzv8(A);
LE5AB: A=clear8();
LE5AC: D=asld(D);
LE5AD: D=asld(D);
LE5AE: D=asld(D);
LE5AF: fdiv();
LE5B0: D=nzv16(read16(u16(Y+0x06)));
LE5B3: D=sub16(D,read16(u16(Y+0x01)));
LE5B6: swap(D,X);
LE5B7: fdiv();
LE5B8: write16(u16(Y+0x04),nzv16(X));
LE5BB: X=nzv16(read16(u16(Y+0x06)));
LE5BE: write16(u16(Y+0x01),nzv16(X));
LE5C1: A=nzv8(read8(u16(Y+0x08)));
LE5C4: write8(Y,nzv8(A));
LE5C7: A=pull8();
LE5C8: write8(u16(Y+0x03),nzv8(A));
LE5CB: D=nzv16(read16(u16(Y+0x04)));
LE5CE: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E58C  18 A6 08  LDAA
 * E58F  18 A0 00  SUBA
 * E592  26 10  BNE
 * E594  18 E6 03  LDAB
 * E597  27 06  BEQ
 * E599  5A  DECB
 * E59A  18 E7 03  STAB
 * E59D  26 2F  BNE
 * E59F  18 ED 04  STD
 * E5A2  20 2A  BRA
 * E5A4  37  PSHB
 * E5A5  18 E6 03  LDAB
 * E5A8  27 11  BEQ
 * E5AA  16  TAB
 * E5AB  4F  CLRA
 * E5AC  05  ASLD
 * E5AD  05  ASLD
 * E5AE  05  ASLD
 * E5AF  03  FDIV
 * E5B0  18 EC 06  LDD
 * E5B3  18 A3 01  SUBD
 * E5B6  8F  XGDX
 * E5B7  03  FDIV
 * E5B8  CD EF 04  STX
 * E5BB  CD EE 06  LDX
 * E5BE  CD EF 01  STX
 * E5C1  18 A6 08  LDAA
 * E5C4  18 A7 00  STAA
 * E5C7  32  PULA
 * E5C8  18 A7 03  STAA
 * E5CB  18 EC 04  LDD
 * E5CE  39  RTS
 */
