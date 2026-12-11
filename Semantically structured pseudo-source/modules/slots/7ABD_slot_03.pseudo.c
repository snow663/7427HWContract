/* BMHM $31 — $7ABD–$7AC6.
 * Run the optional-hook prefix, gear selection and output publication before returning to the dispatcher.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_03_7ABD() {
L7ABD: call_resident(0xF5CF,0x7AC0);
L7AC0: call_resident(0xD4EB,0x7AC3);
L7AC3: call_resident(0xC514,0x7AC6);
L7AC6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7ABD  BD F5 CF  JSR
 * 7AC0  BD D4 EB  JSR
 * 7AC3  BD C5 14  JSR
 * 7AC6  39  RTS
 */
