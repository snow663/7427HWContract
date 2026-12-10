/* BMHM $31 — VSS observation consumption and the independent lag entry.
 * The first observation after timeout establishes a baseline. Later
 * observations use the wrapped timestamp difference as the FDIV divisor.
 */
machine_state vss_calculate_D4A3() {
LD4A3: B=nzv8(read8(0x080C));
LD4A6: if (!Z) goto LD4B6;
LD4A8: A=clear8();
LD4A9: B=nzv8(read8(0x0811));
LD4AC: if (Z) goto LD4B1;
LD4AE: B=dec8(B);
LD4AF: if (!Z) goto LD4D6;
LD4B1: write16(0x0812,nzv16(D));
LD4B4: goto LD4D6;
LD4B6: A=nzv8(read8(0x0811));
LD4B9: if (Z) goto LD4CB;
LD4BB: A=nzv8(0xE6);
LD4BD: D=u16(A*B); C=bit(D,7);
LD4BE: D=asld(D);
LD4BF: swap(D,X);
LD4C0: D=nzv16(read16(0x080D));
LD4C3: D=sub16(D,read16(0x080F));
LD4C6: swap(D,X);
LD4C7: fdiv();
LD4C8: write16(0x0812,nzv16(X));
LD4CB: clear_memory8(0x080C);
LD4CE: X=nzv16(read16(0x080D));
LD4D1: write16(0x080F,nzv16(X));
LD4D4: B=nzv8(0x27);
LD4D6: write8(0x0811,nzv8(B));
LD4D9: PC=pull16(); transfer(PC);
}

machine_state vss_filter_D4DA() {
LD4DA: D=nzv16(read16(0x0812));
LD4DD: X=nzv16(read16(0x0284));
LD4E0: Y=nzv16(0x4E8E);
LD4E4: call_resident(0xF436,0xD4E7);
LD4E7: write16(0x0284,nzv16(D));
LD4EA: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D4A3  F6 08 0C  LDAB
 * D4A6  26 0E  BNE
 * D4A8  4F  CLRA
 * D4A9  F6 08 11  LDAB
 * D4AC  27 03  BEQ
 * D4AE  5A  DECB
 * D4AF  26 25  BNE
 * D4B1  FD 08 12  STD
 * D4B4  20 20  BRA
 * D4B6  B6 08 11  LDAA
 * D4B9  27 10  BEQ
 * D4BB  86 E6  LDAA
 * D4BD  3D  MUL
 * D4BE  05  ASLD
 * D4BF  8F  XGDX
 * D4C0  FC 08 0D  LDD
 * D4C3  B3 08 0F  SUBD
 * D4C6  8F  XGDX
 * D4C7  03  FDIV
 * D4C8  FF 08 12  STX
 * D4CB  7F 08 0C  CLR
 * D4CE  FE 08 0D  LDX
 * D4D1  FF 08 0F  STX
 * D4D4  C6 27  LDAB
 * D4D6  F7 08 11  STAB
 * D4D9  39  RTS
 * D4DA  FC 08 12  LDD
 * D4DD  FE 02 84  LDX
 * D4E0  18 CE 4E 8E  LDY
 * D4E4  BD F4 36  JSR
 * D4E7  FD 02 84  STD
 * D4EA  39  RTS
 */
