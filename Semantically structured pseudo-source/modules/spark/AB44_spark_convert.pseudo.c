/* BMHM $31 — AB44..AB61;AB69..AB87;27 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/spark_convert.c
 * Finding: Classify sign from bit15, use byte magnitude. Separate startup word high/low samples; rounded multiplier can wrap to zero; product truncates then increments. Actual stack preserves A across latency lookup. Resample sign after external hook; subtract live0201 with borrow.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * D aliases A:B. Compare preserves operand. Loads/stores set NZV, preserve C.
 * MUL only changes C from product bit7. FDIV uses the documented indeterminate
 * remainder on overflow. XGDX, PSH/PUL, TSX preserve flags. transfer nonreturning.
 * Not compilable firmware.
 */
machine_state spark_convert_AB44() {
LAB44: write8(0x004F,nzv8(read8(0x004F) & ~ 0x01));
LAB47: D=nzv16(read16(0x01EE));
LAB4A: if (!N) goto LAB50;
LAB4C: write8(0x004F,nzv8(read8(0x004F) | 0x01));
LAB4F: B=neg8(B);
LAB50: A=nzv8(B);
LAB51: if (((read8(0x0051) & 0x40))) transfer(0xAB62);
LAB55: B=nzv8(read8(0x01F2));
LAB58: X=nzv16(0x01F3);
LAB5B: if ((!(read8(u16(X+0x00)) & 0x80))) goto LAB60;
LAB5F: B=inc8(B);
LAB60: D=u16(A*B); C=bit(D,7);
LAB61: A=inc8(A);
    transfer(0xAB62);
}

machine_state spark_convert_AB69() {
LAB69: push8(A);
LAB6A: A=nzv8(read8(0x0062));
LAB6C: X=nzv16(0x454A);
LAB6F: call_resident(0xF499,0xAB72);
LAB72: write8(0x0201,nzv8(A));
LAB75: A=pull8();
LAB76: X=nzv16(0x005F);
LAB79: call_resident(0xF550,0xAB7C);
LAB7C: if (((read8(0x004F) & 0x01))) goto LAB84;
LAB80: A=neg8(A);
LAB81: B=neg8(B);
LAB82: A=sub8_with_borrow(A,0x00,C);
LAB84: B=sub8(B,read8(0x0201));
LAB87: A=sub8_with_borrow(A,0x00,C);
    transfer(0xAB89);
}

/* Exact reviewed PC/byte anchors:
 * AB44  15 4F 01  BCLR
 * AB47  FC 01 EE  LDD
 * AB4A  2A 04  BPL
 * AB4C  14 4F 01  BSET
 * AB4F  50  NEGB
 * AB50  17  TBA
 * AB51  12 51 40 0D  BRSET
 * AB55  F6 01 F2  LDAB
 * AB58  CE 01 F3  LDX
 * AB5B  1F 00 80 01  BRCLR
 * AB5F  5C  INCB
 * AB60  3D  MUL
 * AB61  4C  INCA
 * AB69  36  PSHA
 * AB6A  96 62  LDAA
 * AB6C  CE 45 4A  LDX
 * AB6F  BD F4 99  JSR
 * AB72  B7 02 01  STAA
 * AB75  32  PULA
 * AB76  CE 00 5F  LDX
 * AB79  BD F5 50  JSR
 * AB7C  12 4F 01 04  BRSET
 * AB80  40  NEGA
 * AB81  50  NEGB
 * AB82  82 00  SBCA
 * AB84  F0 02 01  SUBB
 * AB87  82 00  SBCA
 */
