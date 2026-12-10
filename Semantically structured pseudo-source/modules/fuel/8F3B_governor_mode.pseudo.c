/* BMHM $31 — $8F3B–$8F5C.
 * Seed the RPM baseline when entering and select active or anticipation control.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_mode_8F3B() {
L8F3B: if ((read8(0x0075) & 0x04) == 0) goto L8F56;
L8F3F: B=nzv8(read8(0x0075));
L8F41: nzv8(B & 0x81);
L8F43: if (!Z) goto L8F50;
L8F45: A=nzv8(read8(0x01D9));
L8F48: sub8(A,read8(0x0286));
L8F4B: if (!C && !Z) goto L8F50;
L8F4D: write8(0x0286,nzv8(A));
L8F50: write8(0x0075,nzv8(read8(0x0075) | 0x01));
L8F53: write8(0x0075,nzv8(read8(0x0075) & 0xED));
L8F56: B=nzv8(read8(0x0075));
L8F58: nzv8(B & 0x81);
L8F5A: if (!Z) transfer(0x8F5F);
L8F5C: transfer(0x9010);
}

/* Exact reviewed PC/byte anchors:
 * 8F3B  13 75 04 17  BRCLR
 * 8F3F  D6 75  LDAB
 * 8F41  C5 81  BITB
 * 8F43  26 0B  BNE
 * 8F45  B6 01 D9  LDAA
 * 8F48  B1 02 86  CMPA
 * 8F4B  22 03  BHI
 * 8F4D  B7 02 86  STAA
 * 8F50  14 75 01  BSET
 * 8F53  15 75 12  BCLR
 * 8F56  D6 75  LDAB
 * 8F58  C5 81  BITB
 * 8F5A  26 03  BNE
 * 8F5C  7E 90 10  JMP
 */
