/* BMHM $31 — $BE19–$BE36.
 * Clear the active latch, derive the steady high byte from the gear-indexed curve, and publish the full retained word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_shape_steady_BE19() {
LBE19: write8(0x008E,nzv8(read8(0x008E) & 0xFE));
LBE1C: B=nzv8(read8(0x00D9));
LBE1E: if (!Z) goto LBE23;
LBE20: A=clear8();
LBE21: goto LBE33;
LBE23: B=dec8(B);
LBE24: A=nzv8(0x11);
LBE26: D=u16(A*B); C=bit(D,7);
LBE27: X=nzv16(0x6754);
LBE2A: X=u16(X+B);
LBE2B: A=nzv8(read8(0x00B2));
LBE2D: call_resident(0xF4C1,0xBE30);
LBE30: A=sub8(A,0x80);
LBE32: B=clear8();
LBE33: write16(0x013E,nzv16(D));
LBE36: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BE19  15 8E 01  BCLR
 * BE1C  D6 D9  LDAB
 * BE1E  26 03  BNE
 * BE20  4F  CLRA
 * BE21  20 10  BRA
 * BE23  5A  DECB
 * BE24  86 11  LDAA
 * BE26  3D  MUL
 * BE27  CE 67 54  LDX
 * BE2A  3A  ABX
 * BE2B  96 B2  LDAA
 * BE2D  BD F4 C1  JSR
 * BE30  80 80  SUBA
 * BE32  5F  CLRB
 * BE33  FD 01 3E  STD
 * BE36  39  RTS
 */
