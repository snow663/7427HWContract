/* BMHM $31 — $D7E5–$D83F.
 * Keep the frame-resident cold corrections, curve result and independently corrected first-knot floor.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_normal_threshold_D7E5() {
LD7E5: push8(B);
LD7E6: A=clear8();
LD7E7: push8(A);
LD7E8: push8(A);
LD7E9: push8(A);
LD7EA: X=nzv16(read16(u16(Y+0x08)));
LD7ED: X=u16(X+B);
LD7EE: X=u16(X+B);
LD7EF: X=nzv16(read16(X));
LD7F1: if (Z) goto LD805;
LD7F3: A=nzv8(read8(0x00B2));
LD7F5: call_resident(0xF4C1,0xD7F8);
LD7F8: A=sub8(A,0x80);
LD7FA: B=nzv8(read8(X));
LD7FC: B=sub8(B,0x80);
LD7FE: X=u16(SP+1);
LD7FF: write8(u16(X+0x02),nzv8(B));
LD801: write8(X,nzv8(A));
LD803: B=nzv8(read8(u16(X+0x03)));
LD805: X=nzv16(read16(u16(Y+0x06)));
LD808: A=nzv8(read8(0x0080));
LD80A: call_resident(0xD8FE,0xD80D);
LD80D: A=nzv8(0x00);
LD80F: if (!C) goto LD816;
LD811: B=pull8();
LD812: B=pull8();
LD813: B=pull8();
LD814: goto LD83E;
LD816: A=nzv8(read8(0x00B2));
LD818: call_resident(0xF4C1,0xD81B);
LD81B: B=nzv8(read8(X));
LD81D: X=u16(SP+1);
LD81E: write8(u16(X+0x01),nzv8(B));
LD820: B=clear8();
LD821: swap(D,X);
LD822: A=pull8();
LD823: B=clear8();
LD824: call_resident(0xD980,0xD827);
LD827: X=nzv16(read16(u16(Y+0x0A)));
LD82A: call_resident(0xD92E,0xD82D);
LD82D: swap(D,X);
LD82E: A=pull8();
LD82F: B=clear8();
LD830: swap(D,X);
LD831: B=nzv8(A);
LD832: A=pull8();
LD833: push8(B);
LD834: B=clear8();
LD835: call_resident(0xD980,0xD838);
LD838: B=pull8();
LD839: sub8(A,B);
LD83A: if (!C) goto LD83E;
LD83C: A=nzv8(B);
LD83D: C=0;
LD83E: B=pull8();
LD83F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D7E5  37  PSHB
 * D7E6  4F  CLRA
 * D7E7  36  PSHA
 * D7E8  36  PSHA
 * D7E9  36  PSHA
 * D7EA  CD EE 08  LDX
 * D7ED  3A  ABX
 * D7EE  3A  ABX
 * D7EF  EE 00  LDX
 * D7F1  27 12  BEQ
 * D7F3  96 B2  LDAA
 * D7F5  BD F4 C1  JSR
 * D7F8  80 80  SUBA
 * D7FA  E6 00  LDAB
 * D7FC  C0 80  SUBB
 * D7FE  30  TSX
 * D7FF  E7 02  STAB
 * D801  A7 00  STAA
 * D803  E6 03  LDAB
 * D805  CD EE 06  LDX
 * D808  96 80  LDAA
 * D80A  BD D8 FE  JSR
 * D80D  86 00  LDAA
 * D80F  24 05  BCC
 * D811  33  PULB
 * D812  33  PULB
 * D813  33  PULB
 * D814  20 28  BRA
 * D816  96 B2  LDAA
 * D818  BD F4 C1  JSR
 * D81B  E6 00  LDAB
 * D81D  30  TSX
 * D81E  E7 01  STAB
 * D820  5F  CLRB
 * D821  8F  XGDX
 * D822  32  PULA
 * D823  5F  CLRB
 * D824  BD D9 80  JSR
 * D827  CD EE 0A  LDX
 * D82A  BD D9 2E  JSR
 * D82D  8F  XGDX
 * D82E  32  PULA
 * D82F  5F  CLRB
 * D830  8F  XGDX
 * D831  16  TAB
 * D832  32  PULA
 * D833  37  PSHB
 * D834  5F  CLRB
 * D835  BD D9 80  JSR
 * D838  33  PULB
 * D839  11  CBA
 * D83A  24 02  BCC
 * D83C  17  TBA
 * D83D  0C  CLC
 * D83E  33  PULB
 * D83F  39  RTS
 */
