/* BMHM $31 — 7B14..7B1A;3 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/slots/slot_06.c
 * Finding: Native JSR CB15 before CE10; first call may change diagnostic state before learning's phase and fault samples. RTS uses caller frame.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state slot_06_7B14() {
L7B14: call_resident(0xCB15,0x7B17);
L7B17: call_resident(0xCE10,0x7B1A);
L7B1A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B14  BD CB 15  JSR
 * 7B17  BD CE 10  JSR
 * 7B1A  39  RTS
 */
