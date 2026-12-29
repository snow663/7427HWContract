/* BMHM $31 — two prefixes for the shared $F4C5 interpolation tail.
 * Both establish the exact saved-X/saved-B frame the tail consumes.
 * The offset entry skips the offset/cap bytes before reading the scale.
 */
machine_state offset_scaled_lookup_F4A4() {
LF4A4: push16(X);
LF4A5: push8(B);
LF4A6: A=sub8(A,read8(X));
LF4A8: if (!C) goto LF4AB;
LF4AA: A=clear8();
LF4AB: sub8(A,read8(u16(X+1)));
LF4AD: if (C || Z) goto LF4B1;
LF4AF: A=nzv8(read8(u16(X+1)));
LF4B1: B=nzv8(2);
LF4B3: X=u16(X+B);
LF4B4: goto LF4B8;

    // Direct scaled entry bypasses the offset/cap prefix.
LF4B6: push16(X);
LF4B7: push8(B);
LF4B8: B=nzv8(read8(X));
LF4BA: X=inc16_z(X);
LF4BB: transfer(0xF4C5);
}

/* Exact reviewed PC/byte anchors:
 * F4A4  3C  PSHX
 * F4A5  37  PSHB
 * F4A6  A0 00  SUBA
 * F4A8  24 01  BCC
 * F4AA  4F  CLRA
 * F4AB  A1 01  CMPA
 * F4AD  23 02  BLS
 * F4AF  A6 01  LDAA
 * F4B1  C6 02  LDAB
 * F4B3  3A  ABX
 * F4B4  20 02  BRA
 * F4B6  3C  PSHX
 * F4B7  37  PSHB
 * F4B8  E6 00  LDAB
 * F4BA  08  INX
 * F4BB  20 08  BRA
 */
