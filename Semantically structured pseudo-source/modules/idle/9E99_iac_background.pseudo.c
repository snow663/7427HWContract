/* BMHM $31 — 9E99..9EA0;3 rooted starts.
 * Stopped entries jump directly to A29A, bypassing both hold ages. Running entries call desired RPM and resume at movement even when the target producer took its service override.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_background_9E99() {
L9E99: if ((read8(0x4F) & 0x80) == 0x80) goto L9EA0;
L9E9D: transfer(0xA29A);
L9EA0: call_resident(0x989C, 0x9EA3);
    transfer(0x9EA3); /* fall through on the current frame */
}

/* Exact reviewed PC/byte anchors:
 * 9E99  12 4F 80 03  BRSET
 * 9E9D  7E A2 9A  JMP
 * 9EA0  BD 98 9C  JSR
 */
