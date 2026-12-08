/* BMHM $31 — 7B1B..7B2A;6 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/slots/slot_07.c
 * Finding: Five native calls C514/F5DC/9E99/CA6B/ACA7 in order; probe can alter profiling flag. Only CA6B callee currently scoped; other four targets explicit pending review, not external or no-op.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open; four resident callee bodies pending review
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state slot_07_7B1B() {
L7B1B: call_resident(0xC514,0x7B1E); /* resident body pending semantic review */
L7B1E: call_resident(0xF5DC,0x7B21); /* resident body pending semantic review */
L7B21: call_resident(0x9E99,0x7B24); /* resident body pending semantic review */
L7B24: call_resident(0xCA6B,0x7B27);
L7B27: call_resident(0xACA7,0x7B2A); /* resident body pending semantic review */
L7B2A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B1B  BD C5 14  JSR
 * 7B1E  BD F5 DC  JSR
 * 7B21  BD 9E 99  JSR
 * 7B24  BD CA 6B  JSR
 * 7B27  BD AC A7  JSR
 * 7B2A  39  RTS
 */
