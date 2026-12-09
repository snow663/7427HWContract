/* BMHM $31 — A12D..A151;15 rooted starts.
 * A nonzero hold preserves the AC adder. With AC off it clears immediately after the hold gate. A zero divider decays immediately, unlike the DFCO divider.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_transition_decay_A12D() {
LA12D: A = nzv8(read8(0x0876));
LA130: if (Z) transfer(0xA154);
LA132: B = nzv8(read8(0x0877));
LA135: if (!Z) transfer(0xA154);
LA137: if ((read8(0x36) & 0x01) == 0) goto LA150;
LA13B: B = nzv8(read8(0x0878));
LA13E: if (Z) goto LA145;
LA140: write8(0x0878, dec8(read8(0x0878)));
LA143: if (!Z) transfer(0xA154);
LA145: B = nzv8(read8(0x4F22));
LA148: write8(0x0878, nzv8(B));
LA14B: A = sub8(A, read8(0x4F21));
LA14E: if (!C) goto LA151;
LA150: A = clear8();
LA151: write8(0x0876, nzv8(A));
    transfer(0xA154); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * A12D  B6 08 76  LDAA
 * A130  27 22  BEQ
 * A132  F6 08 77  LDAB
 * A135  26 1D  BNE
 * A137  13 36 01 15  BRCLR
 * A13B  F6 08 78  LDAB
 * A13E  27 05  BEQ
 * A140  7A 08 78  DEC
 * A143  26 0F  BNE
 * A145  F6 4F 22  LDAB
 * A148  F7 08 78  STAB
 * A14B  B0 4F 21  SUBA
 * A14E  24 01  BCC
 * A150  4F  CLRA
 * A151  B7 08 76  STAA
 */
