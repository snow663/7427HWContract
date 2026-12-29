/* BMHM $31 — $D92E–$D968.
 * Preserve the descriptor failure return, D94B native helper, frame-relative gain multiplication and saturating doubled word.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_temperature_gain_D92E() {
LD92E: push8(B);
LD92F: push8(A);
LD930: B=nzv8(read8(0x00D9));
LD932: A=nzv8(read8(0x0082));
LD934: call_resident(0xD8FE,0xD937);
LD937: if (C) goto LD948;
LD939: call_resident(0xD94B,0xD93C);
LD93C: X=u16(SP+1);
LD93D: call_resident(0xF550,0xD940);
LD940: D=asld(D);
LD941: if (!C) goto LD946;
LD943: D=nzv16(0xFFFF);
LD946: X=pull16();
LD947: PC=pull16(); transfer(PC);
LD948: A=pull8();
LD949: B=pull8();
LD94A: PC=pull16(); transfer(PC);
LD94B: A=clear8();
LD94C: B=nzv8(read8(X));
LD94E: B=sub8(B,0x80);
LD950: push8(B);
LD951: if (!N) goto LD955;
LD953: B=neg8(B);
LD954: A=dec8(A);
LD955: push8(A);
LD956: A=nzv8(read8(0x00AC));
LD958: D=u16(A*B); C=bit(D,7);
LD959: D=asld(D);
LD95A: X=u16(SP+1);
LD95B: test8(read8(X));
LD95D: if (Z) goto LD963;
LD95F: A=neg8(A);
LD960: B=neg8(B);
LD961: A=sub8_with_borrow(A,0x00,C);
LD963: A=sub8(A,read8(u16(X+0x01)));
LD965: A=add8(A,0x80);
LD967: X=pull16();
LD968: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D92E  37  PSHB
 * D92F  36  PSHA
 * D930  D6 D9  LDAB
 * D932  96 82  LDAA
 * D934  BD D8 FE  JSR
 * D937  25 0F  BCS
 * D939  BD D9 4B  JSR
 * D93C  30  TSX
 * D93D  BD F5 50  JSR
 * D940  05  ASLD
 * D941  24 03  BCC
 * D943  CC FF FF  LDD
 * D946  38  PULX
 * D947  39  RTS
 * D948  32  PULA
 * D949  33  PULB
 * D94A  39  RTS
 * D94B  4F  CLRA
 * D94C  E6 00  LDAB
 * D94E  C0 80  SUBB
 * D950  37  PSHB
 * D951  2A 02  BPL
 * D953  50  NEGB
 * D954  4A  DECA
 * D955  36  PSHA
 * D956  96 AC  LDAA
 * D958  3D  MUL
 * D959  05  ASLD
 * D95A  30  TSX
 * D95B  6D 00  TST
 * D95D  27 04  BEQ
 * D95F  40  NEGA
 * D960  50  NEGB
 * D961  82 00  SBCA
 * D963  A0 01  SUBA
 * D965  8B 80  ADDA
 * D967  38  PULX
 * D968  39  RTS
 */
