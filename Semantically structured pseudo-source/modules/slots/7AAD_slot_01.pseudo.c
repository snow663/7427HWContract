/* BMHM $31 — $7AAD–$7AB6.
 * Run BARO acquisition, transmission BARO, and nonelectronic TCC in order. Restore the dispatcher return.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_01_7AAD() {
L7AAD: call_resident(0xC583,0x7AB0);
L7AB0: call_resident(0xC668,0x7AB3);
L7AB3: call_resident(0xADAA,0x7AB6);
L7AB6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7AAD  BD C5 83  JSR
 * 7AB0  BD C6 68  JSR
 * 7AB3  BD AD AA  JSR
 * 7AB6  39  RTS
 */
