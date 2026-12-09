/* BMHM $31 — A288..A2AF;16 rooted starts.
 * Age the two nonzero holds separately. The alternate entry at A29A skips aging. Sample the gear and AC bits separately, reading the no-AC snapshot even when an AC snapshot replaces it.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_publish_A288() {
LA288: A = nzv8(read8(0x0866));
LA28B: if (Z) goto LA291;
LA28D: A = dec8(A);
LA28E: write8(0x0866, nzv8(A));
LA291: A = nzv8(read8(0x0867));
LA294: if (Z) goto LA29A;
LA296: A = dec8(A);
LA297: write8(0x0867, nzv8(A));

    /* Stopped entry lands here on the existing slot-call frame. */
LA29A: X = nzv16(0x02A7);
LA29D: if ((read8(0x36) & 0x02) == 0x02) goto LA2A4;
LA2A1: X = nzv16(0x029D);
LA2A4: A = nzv8(read8(u16(X + 0x02)));
LA2A6: if ((read8(0x36) & 0x01) == 0) goto LA2AC;
LA2AA: A = nzv8(read8(u16(X + 0x05)));
LA2AC: write8(0x086A, nzv8(A));
LA2AF: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * A288  B6 08 66  LDAA
 * A28B  27 04  BEQ
 * A28D  4A  DECA
 * A28E  B7 08 66  STAA
 * A291  B6 08 67  LDAA
 * A294  27 04  BEQ
 * A296  4A  DECA
 * A297  B7 08 67  STAA
 * A29A  CE 02 A7  LDX
 * A29D  12 36 02 03  BRSET
 * A2A1  CE 02 9D  LDX
 * A2A4  A6 02  LDAA
 * A2A6  13 36 01 02  BRCLR
 * A2AA  A6 05  LDAA
 * A2AC  B7 08 6A  STAA
 * A2AF  39  RTS
 */
