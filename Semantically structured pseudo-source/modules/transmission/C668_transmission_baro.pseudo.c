/* BMHM $31 — $C668–$C6BA.
 * Resolve high substitutions before low substitutions. Separate sensor option gates MAP alternatives. Otherwise multiply, add and filter the retained word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_baro_C668() {
LC668: X=nzv16(0x5B00);
LC66B: Y=nzv16(0x5D02);
LC66F: if ((read8(u16(X+0x30)) & 0x04) == 0) goto LC679;
LC673: if ((read8(0x001B) & 0x04) == 0) goto LC679;
LC677: goto LC686;
LC679: if ((read8(u16(X+0x2D)) & 0x20) == 0) goto LC68A;
LC67D: if ((read8(0x0018) & 0x20) == 0) goto LC68A;
LC681: if ((read8(Y) & 0x04) == 0x04) goto LC68A;
LC686: D=nzv16(read16(u16(X+0x6F)));
LC688: goto LC6B8;
LC68A: if ((read8(u16(X+0x30)) & 0x02) == 0) goto LC694;
LC68E: if ((read8(0x001B) & 0x02) == 0) goto LC694;
LC692: goto LC6A1;
LC694: if ((read8(u16(X+0x2D)) & 0x10) == 0) goto LC6A5;
LC698: if ((read8(0x0018) & 0x10) == 0) goto LC6A5;
LC69C: if ((read8(Y) & 0x04) == 0x04) goto LC6A5;
LC6A1: D=nzv16(read16(u16(X+0x73)));
LC6A3: goto LC6B8;
LC6A5: A=nzv8(read8(0x02F3));
LC6A8: B=nzv8(read8(0x5D07));
LC6AB: D=u16(A*B); C=bit(D,7);
LC6AC: D=add16(D,read16(0x5D08));
LC6AF: X=nzv16(read16(0x00AC));
LC6B1: Y=nzv16(0x5D0A);
LC6B5: call_resident(0xF436,0xC6B8);
LC6B8: write16(0x00AC,nzv16(D));
LC6BA: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C668  CE 5B 00  LDX
 * C66B  18 CE 5D 02  LDY
 * C66F  1F 30 04 06  BRCLR
 * C673  13 1B 04 02  BRCLR
 * C677  20 0D  BRA
 * C679  1F 2D 20 0D  BRCLR
 * C67D  13 18 20 09  BRCLR
 * C681  18 1E 00 04 04  BRSET
 * C686  EC 6F  LDD
 * C688  20 2E  BRA
 * C68A  1F 30 02 06  BRCLR
 * C68E  13 1B 02 02  BRCLR
 * C692  20 0D  BRA
 * C694  1F 2D 10 0D  BRCLR
 * C698  13 18 10 09  BRCLR
 * C69C  18 1E 00 04 04  BRSET
 * C6A1  EC 73  LDD
 * C6A3  20 13  BRA
 * C6A5  B6 02 F3  LDAA
 * C6A8  F6 5D 07  LDAB
 * C6AB  3D  MUL
 * C6AC  F3 5D 08  ADDD
 * C6AF  DE AC  LDX
 * C6B1  18 CE 5D 0A  LDY
 * C6B5  BD F4 36  JSR
 * C6B8  DD AC  STD
 * C6BA  39  RTS
 */
