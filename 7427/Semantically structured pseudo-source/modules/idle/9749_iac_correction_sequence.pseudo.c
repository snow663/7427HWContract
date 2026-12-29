/* BMHM $31 — $9749–$974F.
 * Call integral, proportional and derivative stages in order before composing airflow.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_correction_sequence_9749() {
L9749: call_resident(0x99C5,0x974C);
L974C: call_resident(0x9C20,0x974F);
L974F: call_resident(0x9CA6,0x9752);
    transfer(0x9752); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 9749  BD 99 C5  JSR
 * 974C  BD 9C 20  JSR
 * 974F  BD 9C A6  JSR
 */
