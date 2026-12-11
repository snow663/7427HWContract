/* BMHM $31 — $7B03–$7B13.
 * Run catalyst and manifold before sampling the electronic TCC option. Return through the dispatcher frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_05_7B03() {
L7B03: call_resident(0xD3B0,0x7B06);
L7B06: call_resident(0xD472,0x7B09);
L7B09: X=nzv16(0x400F);
L7B0C: if ((read8(X) & 0x40) == 0x40) goto L7B13;
L7B10: call_resident(0xC6BB,0x7B13);
L7B13: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B03  BD D3 B0  JSR
 * 7B06  BD D4 72  JSR
 * 7B09  CE 40 0F  LDX
 * 7B0C  1E 00 40 03  BRSET
 * 7B10  BD C6 BB  JSR
 * 7B13  39  RTS
 */
