/* BMHM $31 — $7B39–$7B3C.
 * Call purge with the full live phase available, then return through the dispatcher frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_0a_7B39() {
L7B39: call_resident(0xD2B2,0x7B3C);
L7B3C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B39  BD D2 B2  JSR
 * 7B3C  39  RTS
 */
