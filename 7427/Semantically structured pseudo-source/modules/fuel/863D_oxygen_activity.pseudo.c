/* BMHM $31 — $863D–$865F.
 * Check raw oxygen against the mode-selected activity window.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_activity_863D() {
L863D: if ((read8(0x004F) & 0x10) == 0) transfer(0x8662);
L8641: X=nzv16(0x48FF);
L8644: if ((read8(0x0050) & 0x80) == 0) goto L864B;
L8648: X=nzv16(0x4903);
L864B: if ((read8(0x003E) & 0x80) == 0x80) goto L8651;
L864F: X=inc16_z(X);
L8650: X=inc16_z(X);
L8651: A=nzv8(read8(0x01D5));
L8654: sub8(A,read8(X));
L8656: if (!C && !Z) goto L865C;
L8658: sub8(A,read8(u16(X+0x01)));
L865A: if (!C) transfer(0x8662);
L865C: clear_memory8(0x0241);
L865F: write8(0x0004,nzv8(read8(0x0004) | 0x01));
    transfer(0x8662); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 863D  13 4F 10 21  BRCLR
 * 8641  CE 48 FF  LDX
 * 8644  13 50 80 03  BRCLR
 * 8648  CE 49 03  LDX
 * 864B  12 3E 80 02  BRSET
 * 864F  08  INX
 * 8650  08  INX
 * 8651  B6 01 D5  LDAA
 * 8654  A1 00  CMPA
 * 8656  22 04  BHI
 * 8658  A1 01  CMPA
 * 865A  24 06  BCC
 * 865C  7F 02 41  CLR
 * 865F  14 04 01  BSET
 */
