/* BMHM $31 — $7D4B–$7DB3.
 * Capture the entry count; shutdown clears fuel/spark state before the STOP boundary.
 * The ordinary path writes COP55 then falls through into the reviewed MAP prelude.
 * stop_or_continue is the native STOP instruction. With S clear, wait for
 * clock recovery or reset. A non-reset exit resumes at $7D8E unless a
 * vector is admitted. With S set, take the next PC without stopping.
 * STOP adds no software stack frame.
 * Conventions: contracts/machine_state.md, lag_iac_operations.md and startup_operations.md.
 */
machine_state fuel_ignition_entry_7D4B() {
L7D4B: X=nzv16(read16(0x027E));
L7D4E: if ((read8(0x0044) & 0x10) == 0) goto L7D90;
L7D52: sub16(X,0x0008);
L7D55: if (C) goto L7DAD;
L7D57: write8(0x0004,nzv8(read8(0x0004) & 0x7C));
L7D5A: write8(0x0019,nzv8(read8(0x0019) & 0xBF));
L7D5D: write8(0x0019,nzv8(read8(0x0019) & 0xDF));
L7D60: A=clear8();
L7D61: B=clear8();
L7D62: write16(0x00FD,nzv16(D));
L7D64: write16(0x024C,nzv16(D));
L7D67: write8(0x0062,nzv8(A));
L7D69: write8(0x02CD,nzv8(A));
L7D6C: write8(0x02CE,nzv8(A));
L7D6F: write8(0x0268,nzv8(A));
L7D72: write8(0x0051,nzv8(read8(0x0051) | 0x08));
L7D75: write8(0x0086,nzv8(read8(0x0086) & 0xF7));
L7D78: write8(0x004F,nzv8(read8(0x004F) & 0x7F));
L7D7B: write8(0x004F,nzv8(read8(0x004F) & 0xEF));
L7D7E: write8(0x0004,nzv8(read8(0x0004) & 0xF7));
L7D81: sub16(X,read16(0x4009));
L7D84: if (C) goto L7DAD;
L7D86: D=nzv16(0x5008);
L7D89: write8(0x3039,nzv8(B));
L7D8C: tap_ccr(A);
L7D8D: stop_or_continue(0x7D8E);
L7D8E: goto L7D8E;
L7D90: if ((read8(0x0051) & 0x08) == 0) goto L7DA7;
L7D94: write8(0x0051,nzv8(read8(0x0051) & 0xF7));
L7D97: write8(0x0046,nzv8(read8(0x0046) & 0x7F));
L7D9A: write8(0x0044,nzv8(read8(0x0044) & 0xF7));
L7D9D: write8(0x003E,nzv8(read8(0x003E) & 0xF7));
L7DA0: A=clear8();
L7DA1: write8(0x0223,nzv8(A));
L7DA4: write8(0x027D,nzv8(A));
L7DA7: write8(0x0086,nzv8(read8(0x0086) | 0x08));
L7DAA: X=nzv16(0xFFFF);
L7DAD: X=inc16_z(X);
L7DAE: write16(0x027E,nzv16(X));
L7DB1: A=nzv8(0x55);
L7DB3: write8(0x303A,nzv8(A));
    transfer(0x7DB6); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7D4B  FE 02 7E  LDX
 * 7D4E  13 44 10 3E  BRCLR
 * 7D52  8C 00 08  CPX
 * 7D55  25 56  BCS
 * 7D57  15 04 83  BCLR
 * 7D5A  15 19 40  BCLR
 * 7D5D  15 19 20  BCLR
 * 7D60  4F  CLRA
 * 7D61  5F  CLRB
 * 7D62  DD FD  STD
 * 7D64  FD 02 4C  STD
 * 7D67  97 62  STAA
 * 7D69  B7 02 CD  STAA
 * 7D6C  B7 02 CE  STAA
 * 7D6F  B7 02 68  STAA
 * 7D72  14 51 08  BSET
 * 7D75  15 86 08  BCLR
 * 7D78  15 4F 80  BCLR
 * 7D7B  15 4F 10  BCLR
 * 7D7E  15 04 08  BCLR
 * 7D81  BC 40 09  CPX
 * 7D84  25 27  BCS
 * 7D86  CC 50 08  LDD
 * 7D89  F7 30 39  STAB
 * 7D8C  06  TAP
 * 7D8D  CF  STOP
 * 7D8E  20 FE  BRA
 * 7D90  13 51 08 13  BRCLR
 * 7D94  15 51 08  BCLR
 * 7D97  15 46 80  BCLR
 * 7D9A  15 44 08  BCLR
 * 7D9D  15 3E 08  BCLR
 * 7DA0  4F  CLRA
 * 7DA1  B7 02 23  STAA
 * 7DA4  B7 02 7D  STAA
 * 7DA7  14 86 08  BSET
 * 7DAA  CE FF FF  LDX
 * 7DAD  08  INX
 * 7DAE  FF 02 7E  STX
 * 7DB1  86 55  LDAA
 * 7DB3  B7 30 3A  STAA
 */
