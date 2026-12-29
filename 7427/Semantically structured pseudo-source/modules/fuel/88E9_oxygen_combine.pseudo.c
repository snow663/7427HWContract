/* BMHM $31 — $88E9–$891D.
 * Publish signed I/P. The neutral branch enters at $8911 with A cleared.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_combine_88E9() {
L88E9: A=nzv8(read8(0x027A));
L88EC: if ((read8(0x003E) & 0x40) == 0) goto L8911;
L88F0: X=nzv16(0x400B);
L88F3: if ((read8(X) & 0x08) == 0) goto L8906;
L88F7: if ((read8(0x0044) & 0x02) == 0) goto L8906;
L88FB: A=nzv8(read8(0x4912));
L88FE: sub8(A,read8(0x027A));
L8901: if (!C) goto L8906;
L8903: write8(0x027A,nzv8(A));
L8906: A=nzv8(read8(0x020F));
L8909: A=sub8(A,read8(0x027A));
L890C: if (!C) goto L8918;
L890E: A=clear8();
L890F: goto L8918;
L8911: A=add8(A,read8(0x020F));
L8914: if (!C) goto L8918;
L8916: A=nzv8(0xFF);
L8918: A=sub8(A,0x80);
L891A: write8(0x026F,nzv8(A));
L891D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 88E9  B6 02 7A  LDAA
 * 88EC  13 3E 40 21  BRCLR
 * 88F0  CE 40 0B  LDX
 * 88F3  1F 00 08 0F  BRCLR
 * 88F7  13 44 02 0B  BRCLR
 * 88FB  B6 49 12  LDAA
 * 88FE  B1 02 7A  CMPA
 * 8901  24 03  BCC
 * 8903  B7 02 7A  STAA
 * 8906  B6 02 0F  LDAA
 * 8909  B0 02 7A  SUBA
 * 890C  24 0A  BCC
 * 890E  4F  CLRA
 * 890F  20 07  BRA
 * 8911  BB 02 0F  ADDA
 * 8914  24 02  BCC
 * 8916  86 FF  LDAA
 * 8918  80 80  SUBA
 * 891A  B7 02 6F  STAA
 * 891D  39  RTS
 */
