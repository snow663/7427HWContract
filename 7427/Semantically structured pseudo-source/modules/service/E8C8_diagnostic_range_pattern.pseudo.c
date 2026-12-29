/* BMHM $31 — $E8C8–$E904.
 * Qualify the illegal range and preserve its first-good recovery logic.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_range_pattern_E8C8() {
LE8C8: if ((read8(0x003B) & 0x04) == 0x04) goto LE904;
LE8CC: X=nzv16(0x5B00);
LE8CF: if ((read8(u16(X+0x01)) & 0x02) == 0) goto LE900;
LE8D3: A=nzv8(read8(0x0165));
LE8D6: if ((read8(0x00A2) & 0x80) == 0x80) goto LE8F4;
LE8DA: if ((read8(0x0094) & 0x08) == 0x08) goto LE900;
LE8DE: write8(0x0094,nzv8(read8(0x0094) | 0x08));
LE8E1: if ((read8(0x0017) & 0x02) == 0) goto LE900;
LE8E5: B=nzv8(read8(0x0022));
LE8E7: sub8(B,read8(u16(X+0x52)));
LE8E9: if (!C) goto LE900;
LE8EB: B=inc8(B);
LE8EC: B=inc8(B);
LE8ED: write8(0x0022,nzv8(B));
LE8EF: write8(0x0017,nzv8(read8(0x0017) & 0xFD));
LE8F2: goto LE900;
LE8F4: if ((read8(0x0017) & 0x02) == 0x02) goto LE900;
LE8F8: A=inc8(A);
LE8F9: sub8(A,read8(u16(X+0x51)));
LE8FB: if (C) goto LE901;
LE8FD: write8(0x0017,nzv8(read8(0x0017) | 0x02));
LE900: A=clear8();
LE901: write8(0x0165,nzv8(A));
LE904: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E8C8  12 3B 04 38  BRSET
 * E8CC  CE 5B 00  LDX
 * E8CF  1F 01 02 2D  BRCLR
 * E8D3  B6 01 65  LDAA
 * E8D6  12 A2 80 1A  BRSET
 * E8DA  12 94 08 22  BRSET
 * E8DE  14 94 08  BSET
 * E8E1  13 17 02 1B  BRCLR
 * E8E5  D6 22  LDAB
 * E8E7  E1 52  CMPB
 * E8E9  24 15  BCC
 * E8EB  5C  INCB
 * E8EC  5C  INCB
 * E8ED  D7 22  STAB
 * E8EF  15 17 02  BCLR
 * E8F2  20 0C  BRA
 * E8F4  12 17 02 08  BRSET
 * E8F8  4C  INCA
 * E8F9  A1 51  CMPA
 * E8FB  25 04  BCS
 * E8FD  14 17 02  BSET
 * E900  4F  CLRA
 * E901  B7 01 65  STAA
 * E904  39  RTS
 */
