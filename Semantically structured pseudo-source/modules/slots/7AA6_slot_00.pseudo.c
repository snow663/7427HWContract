/* BMHM $31 — $7AA6–$7AAC.
 * Acquire the battery sample, call the literal CF15 return, and restore the scheduler frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_00_7AA6() {
L7AA6: call_resident(0xC56F,0x7AA9);
L7AA9: call_resident(0xCF15,0x7AAC);
L7AAC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7AA6  BD C5 6F  JSR
 * 7AA9  BD CF 15  JSR
 * 7AAC  39  RTS
 */
