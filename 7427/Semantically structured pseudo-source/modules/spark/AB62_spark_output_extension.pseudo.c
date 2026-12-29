/* BMHM $31 — AB62..AB66;2 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/spark_output_extension.c
 * Finding: Shared0086.6 gates genuine external JSR180F; A argument/result consumed, other supplied-code effects unknown. Do not substitute successful no-op.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical output and independent full review remain open; external180F body/ABI unknown
 * Notation: contracts/machine_state.md, startup_operations.md.
 * D aliases A:B. Compare preserves operand. Loads/stores set NZV, preserve C.
 * MUL only changes C from product bit7. FDIV uses the documented indeterminate
 * remainder on overflow. XGDX, PSH/PUL, TSX preserve flags. transfer nonreturning.
 * Not compilable firmware.
 */
machine_state spark_output_extension_AB62() {
LAB62: if ((!(read8(0x0086) & 0x40))) transfer(0xAB69);
LAB66: call_external(0x180F,0xAB69); /* real JSR; A coefficient result, other effects unknown */
    transfer(0xAB69);
}

/* Exact reviewed PC/byte anchors:
 * AB62  13 86 40 03  BRCLR
 * AB66  BD 18 0F  JSR
 */
