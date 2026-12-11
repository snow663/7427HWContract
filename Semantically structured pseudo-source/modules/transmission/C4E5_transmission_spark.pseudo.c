/* BMHM $31 — $C4E5–$C4F4.
 * Call TPS, mode, range retard, shift retard, then coolant/override in order. Return through the original scheduler frame.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_spark_C4E5() {
LC4E5: call_resident(0xB0E4,0xC4E8);
LC4E8: call_resident(0xD9B7,0xC4EB);
LC4EB: call_resident(0xDA6F,0xC4EE);
LC4EE: call_resident(0xDAE2,0xC4F1);
LC4F1: call_resident(0xC40A,0xC4F4);
LC4F4: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C4E5  BD B0 E4  JSR
 * C4E8  BD D9 B7  JSR
 * C4EB  BD DA 6F  JSR
 * C4EE  BD DA E2  JSR
 * C4F1  BD C4 0A  JSR
 * C4F4  39  RTS
 */
