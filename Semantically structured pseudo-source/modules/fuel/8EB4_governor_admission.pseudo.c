/* BMHM $31 — $8EB4–$8EC8.
 * The disabled, stopped-spark or inhibited path writes target FF and leaves governor history.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_admission_8EB4() {
L8EB4: X=nzv16(0x400F);
L8EB7: if ((read8(X) & 0x01) == 0) goto L8EC3;
L8EBB: if ((read8(0x004F) & 0x80) == 0) goto L8EC3;
L8EBF: if ((read8(0x006F) & 0x34) == 0) transfer(0x8EC9);
L8EC3: A=nzv8(0xFF);
L8EC5: write8(0x0299,nzv8(A));
L8EC8: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 8EB4  CE 40 0F  LDX
 * 8EB7  1F 00 01 08  BRCLR
 * 8EBB  13 4F 80 04  BRCLR
 * 8EBF  13 6F 34 06  BRCLR
 * 8EC3  86 FF  LDAA
 * 8EC5  B7 02 99  STAA
 * 8EC8  39  RTS
 */
