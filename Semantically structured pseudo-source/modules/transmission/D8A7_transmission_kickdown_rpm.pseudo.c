/* BMHM $31 — $D8A7–$D8CD.
 * Apply the additive cold word and gain to the actual X returned by the descriptor path, including failure.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_kickdown_rpm_D8A7() {
LD8A7: push8(B);
LD8A8: X=nzv16(read16(u16(Y+0x02)));
LD8AB: X=u16(X+B);
LD8AC: X=u16(X+B);
LD8AD: X=nzv16(read16(X));
LD8AF: if (Z) goto LD8B3;
LD8B1: X=nzv16(read16(X));
LD8B3: push16(X);
LD8B4: X=nzv16(read16(Y));
LD8B7: A=nzv8(read8(0x0081));
LD8B9: call_resident(0xD8FE,0xD8BC);
LD8BC: if (C) goto LD8C0;
LD8BE: X=nzv16(read16(X));
LD8C0: A=pull8();
LD8C1: B=pull8();
LD8C2: call_resident(0xD980,0xD8C5);
LD8C5: X=nzv16(read16(u16(Y+0x04)));
LD8C8: call_resident(0xD92E,0xD8CB);
LD8CB: swap(D,X);
LD8CC: B=pull8();
LD8CD: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D8A7  37  PSHB
 * D8A8  CD EE 02  LDX
 * D8AB  3A  ABX
 * D8AC  3A  ABX
 * D8AD  EE 00  LDX
 * D8AF  27 02  BEQ
 * D8B1  EE 00  LDX
 * D8B3  3C  PSHX
 * D8B4  CD EE 00  LDX
 * D8B7  96 81  LDAA
 * D8B9  BD D8 FE  JSR
 * D8BC  25 02  BCS
 * D8BE  EE 00  LDX
 * D8C0  32  PULA
 * D8C1  33  PULB
 * D8C2  BD D9 80  JSR
 * D8C5  CD EE 04  LDX
 * D8C8  BD D9 2E  JSR
 * D8CB  8F  XGDX
 * D8CC  33  PULB
 * D8CD  39  RTS
 */
