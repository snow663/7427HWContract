/* BMHM $31 — 7B2B..7B2E;2 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/slots/slot_08.c
 * Finding: Single JSR CEBB; decay falls through to sensor body and shared RTS CF15. No second native diagnostic call.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state slot_08_7B2B() {
L7B2B: call_resident(0xCEBB,0x7B2E);
L7B2E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B2B  BD CE BB  JSR
 * 7B2E  39  RTS
 */
