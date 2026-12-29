/* BMHM $31 — AB89..ABC8;32 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/spark_handoff.c
 * Finding: Real stack word saved/replaced by N-only branch; two independent3FF6 reads, four real F3ED calls, NOP ABB6, two separate01EC samples (second held in X before3FE6 write). Four ordered writes then actual stack pulls.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * D aliases A:B. Compare preserves operand. Loads/stores set NZV, preserve C.
 * MUL only changes C from product bit7. FDIV uses the documented indeterminate
 * remainder on overflow. XGDX, PSH/PUL, TSX preserve flags. transfer nonreturning.
 * Not compilable firmware.
 */
machine_state spark_handoff_AB89() {
LAB89: push8(B);
LAB8A: push8(A);
LAB8B: X=u16(SP+1);
LAB8C: A=clear8();
LAB8D: B=clear8();
LAB8E: D=sub16(D,read16(0x3FC0));
LAB91: D=lsrd(D);
LAB92: D=lsrd(D);
LAB93: D=lsrd(D);
LAB94: D=lsrd(D);
LAB95: A=nzv8(A | 0xF0);
LAB97: D=add16(D,read16(0x3FF6));
LAB9A: D=sub16(D,read16(u16(X+0x00)));
LAB9C: if (N) goto LABA2;
LAB9E: D=add16(D,read16(u16(X+0x00)));
LABA0: write16(u16(X+0x00),nzv16(D));
LABA2: D=nzv16(read16(u16(X+0x00)));
LABA4: D=sub16(D,read16(0x3FF6));
LABA7: call_resident(0xF3ED,0xABAA);
LABAA: write16(0x3FE8,nzv16(D));
LABAD: call_resident(0xF3ED,0xABB0);
LABB0: D=add16(D,read16(0x3FDC));
LABB3: D=sub16(D,read16(0x01EC));
LABB6: /* literal NOP, no register or flag effect; one instruction */
LABB7: X=nzv16(read16(0x01EC));
LABBA: write16(0x3FE6,nzv16(D));
LABBD: call_resident(0xF3ED,0xABC0);
LABC0: write16(0x3FDC,nzv16(X));
LABC3: call_resident(0xF3ED,0xABC6);
LABC6: A=pull8();
LABC7: B=pull8();
LABC8: write16(0x3FF6,nzv16(D));
    transfer(0xABCB);
}

/* Exact reviewed PC/byte anchors:
 * AB89  37  PSHB
 * AB8A  36  PSHA
 * AB8B  30  TSX
 * AB8C  4F  CLRA
 * AB8D  5F  CLRB
 * AB8E  B3 3F C0  SUBD
 * AB91  04  LSRD
 * AB92  04  LSRD
 * AB93  04  LSRD
 * AB94  04  LSRD
 * AB95  8A F0  ORAA
 * AB97  F3 3F F6  ADDD
 * AB9A  A3 00  SUBD
 * AB9C  2B 04  BMI
 * AB9E  E3 00  ADDD
 * ABA0  ED 00  STD
 * ABA2  EC 00  LDD
 * ABA4  B3 3F F6  SUBD
 * ABA7  BD F3 ED  JSR
 * ABAA  FD 3F E8  STD
 * ABAD  BD F3 ED  JSR
 * ABB0  F3 3F DC  ADDD
 * ABB3  B3 01 EC  SUBD
 * ABB6  01  NOP
 * ABB7  FE 01 EC  LDX
 * ABBA  FD 3F E6  STD
 * ABBD  BD F3 ED  JSR
 * ABC0  FF 3F DC  STX
 * ABC3  BD F3 ED  JSR
 * ABC6  32  PULA
 * ABC7  33  PULB
 * ABC8  FD 3F F6  STD
 */
