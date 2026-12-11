/* BMHM $31 — $F93B–$F969.
 * An addressed ID changes session ownership before length and checksum admission. Preserve the biased length bounds.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_header_F93B() {
LF93B: sub8(A,0xF4);
LF93D: if (!Z) goto LF944;
LF93F: write8(0x0042,nzv8(read8(0x0042) | 0x01));
LF942: goto LF94B;
LF944: sub8(A,0xF5);
LF946: if (!Z) goto LF94B;
LF948: write8(0x0042,nzv8(read8(0x0042) | 0x02));
LF94B: write16(0x0362,nzv16(X));
LF94E: A=nzv8(0x24);
LF950: write8(0x302D,nzv8(A));
LF953: transfer(0xF9B0);
LF955: B=dec8(B);
LF956: if (!Z) goto LF965;
LF958: A=sub8(A,0x55);
LF95A: if (C) transfer(0xF9B6);
LF95C: sub8(A,0x22);
LF95E: if (!C && !Z) transfer(0xF9B6);
LF960: write8(0x0365,nzv8(A));
LF963: transfer(0xF9B0);
LF965: B=dec8(B);
LF966: sub8(B,read8(0x0365));
LF969: if (!C) transfer(0xF9B9);
    transfer(0xF96B); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F93B  81 F4  CMPA
 * F93D  26 05  BNE
 * F93F  14 42 01  BSET
 * F942  20 07  BRA
 * F944  81 F5  CMPA
 * F946  26 03  BNE
 * F948  14 42 02  BSET
 * F94B  FF 03 62  STX
 * F94E  86 24  LDAA
 * F950  B7 30 2D  STAA
 * F953  20 5B  BRA
 * F955  5A  DECB
 * F956  26 0D  BNE
 * F958  80 55  SUBA
 * F95A  25 5A  BCS
 * F95C  81 22  CMPA
 * F95E  22 56  BHI
 * F960  B7 03 65  STAA
 * F963  20 4B  BRA
 * F965  5A  DECB
 * F966  F1 03 65  CMPB
 * F969  24 4E  BCC
 */
