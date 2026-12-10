/* BMHM $31 — $7B5A–$7B5D.
 * Run the resident transmission outputs before the ten diagnostic observations. Fall through into the already reviewed fault/fuel suffix.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slot_f_entry_7B5A() {
L7B5A: call_resident(0xC514,0x7B5D);
L7B5D: call_resident(0xC4F5,0x7B60);
    transfer(0x7B60); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7B5A  BD C5 14  JSR
 * 7B5D  BD C4 F5  JSR
 */
