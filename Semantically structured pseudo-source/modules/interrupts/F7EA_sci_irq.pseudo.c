/* BMHM $31 — $F7EA–$F821.
 * Check enabled causes in RX, TX-empty, and TX-complete order. Each chosen enable gate can return immediately. RTI restores the hardware frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state sci_irq_F7EA() {
LF7EA: X=nzv16(0x3000);
LF7ED: if ((read8(u16(X+0x2D)) & 0x20) == 0) goto LF7FA;
LF7F1: if ((read8(u16(X+0x2E)) & 0x20) == 0) goto LF821;
LF7F5: call_resident(0xF90B,0xF7F8);
LF7F8: goto LF821;
LF7FA: if ((read8(u16(X+0x2D)) & 0x80) == 0) goto LF807;
LF7FE: if ((read8(u16(X+0x2E)) & 0x80) == 0) goto LF821;
LF802: call_resident(0xF822,0xF805);
LF805: goto LF821;
LF807: if ((read8(u16(X+0x2D)) & 0x40) == 0) goto LF821;
LF80B: if ((read8(u16(X+0x2E)) & 0x40) == 0) goto LF821;
LF80F: A=nzv8(0x26);
LF811: write8(u16(X+0x2D),nzv8(A));
LF813: D=nzv16(read16(0x3FFC));
LF816: call_resident(0xF3ED,0xF819);
LF819: B=nzv8(B & 0xFB);
LF81B: write16(0x3FFC,nzv16(D));
LF81E: write8(0x003B,nzv8(read8(0x003B) & 0xBF));
LF821: rti_restore_frame();
}

/* Exact reviewed PC/byte anchors:
 * F7EA  CE 30 00  LDX
 * F7ED  1F 2D 20 09  BRCLR
 * F7F1  1F 2E 20 2C  BRCLR
 * F7F5  BD F9 0B  JSR
 * F7F8  20 27  BRA
 * F7FA  1F 2D 80 09  BRCLR
 * F7FE  1F 2E 80 1F  BRCLR
 * F802  BD F8 22  JSR
 * F805  20 1A  BRA
 * F807  1F 2D 40 16  BRCLR
 * F80B  1F 2E 40 12  BRCLR
 * F80F  86 26  LDAA
 * F811  A7 2D  STAA
 * F813  FC 3F FC  LDD
 * F816  BD F3 ED  JSR
 * F819  C4 FB  ANDB
 * F81B  FD 3F FC  STD
 * F81E  15 3B 40  BCLR
 * F821  3B  RTI
 */
