/* BMHM $31 — 9EA3..9EE7;25 rooted starts.
 * Speed must strictly exceed the byte threshold to scale both cold words. DFCO divider zero wraps on decrement. Exact decay to zero retains the flag that underflow clears.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_movement_9EA3() {
L9EA3: if ((read8(0x09) & 0x02) == 0x02) goto L9ECA;
L9EA7: A = nzv8(read8(0x0284));
L9EAA: (void)sub8(A, read8(0x4EC0));
L9EAD: if (C || Z) goto L9ECA;
L9EAF: A = nzv8(read8(0x4EC1));
L9EB2: X = nzv16(0x02A3);
L9EB5: call_resident(0xF550, 0x9EB8);
L9EB8: write16(0x02A3, nzv16(D));
L9EBB: A = nzv8(read8(0x4EC1));
L9EBE: X = nzv16(0x02AD);
L9EC1: call_resident(0xF550, 0x9EC4);
L9EC4: write16(0x02AD, nzv16(D));
L9EC7: write8(0x09, nzv8(read8(0x09) | 0x02));

    /* Sample the DFCO amount before testing the enable bit and decrementing the divider. */
L9ECA: A = nzv8(read8(0x0887));
L9ECD: if (Z) transfer(0x9EEA);
L9ECF: if ((read8(0x46) & 0x08) == 0x08) transfer(0x9EEA);
L9ED3: write8(0x0888, dec8(read8(0x0888)));
L9ED6: if (!Z) transfer(0x9EEA);
L9ED8: B = nzv8(read8(0x50BF));
L9EDB: write8(0x0888, nzv8(B));
L9EDE: A = sub8(A, read8(0x50BE));
L9EE1: if (!C) goto L9EE7;
L9EE3: A = clear8();
L9EE4: write8(0x38, nzv8(read8(0x38) & 0xDF));
L9EE7: write8(0x0887, nzv8(A));
    transfer(0x9EEA); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * 9EA3  12 09 02 23  BRSET
 * 9EA7  B6 02 84  LDAA
 * 9EAA  B1 4E C0  CMPA
 * 9EAD  23 1B  BLS
 * 9EAF  B6 4E C1  LDAA
 * 9EB2  CE 02 A3  LDX
 * 9EB5  BD F5 50  JSR
 * 9EB8  FD 02 A3  STD
 * 9EBB  B6 4E C1  LDAA
 * 9EBE  CE 02 AD  LDX
 * 9EC1  BD F5 50  JSR
 * 9EC4  FD 02 AD  STD
 * 9EC7  14 09 02  BSET
 * 9ECA  B6 08 87  LDAA
 * 9ECD  27 1B  BEQ
 * 9ECF  12 46 08 17  BRSET
 * 9ED3  7A 08 88  DEC
 * 9ED6  26 12  BNE
 * 9ED8  F6 50 BF  LDAB
 * 9EDB  F7 08 88  STAB
 * 9EDE  B0 50 BE  SUBA
 * 9EE1  24 04  BCC
 * 9EE3  4F  CLRA
 * 9EE4  15 38 20  BCLR
 * 9EE7  B7 08 87  STAA
 */
