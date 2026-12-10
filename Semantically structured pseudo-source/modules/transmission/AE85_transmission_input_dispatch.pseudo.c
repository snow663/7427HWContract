/* BMHM $31 — $AE85–$AEA3.
 * Preserve the eight scheduled input calls and the two service-tail calls in order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_input_dispatch_AE85() {
LAE85: call_resident(0xAEA4,0xAE88);
LAE88: call_resident(0xB018,0xAE8B);
LAE8B: call_resident(0xB089,0xAE8E);
LAE8E: call_resident(0xC483,0xAE91);
LAE91: call_resident(0xB1F0,0xAE94);
LAE94: call_resident(0xB23C,0xAE97);
LAE97: call_resident(0xB2C9,0xAE9A);
LAE9A: call_resident(0xB2ED,0xAE9D);
LAE9D: call_resident(0xF781,0xAEA0);
LAEA0: call_resident(0xF64E,0xAEA3);
LAEA3: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * AE85  BD AE A4  JSR
 * AE88  BD B0 18  JSR
 * AE8B  BD B0 89  JSR
 * AE8E  BD C4 83  JSR
 * AE91  BD B1 F0  JSR
 * AE94  BD B2 3C  JSR
 * AE97  BD B2 C9  JSR
 * AE9A  BD B2 ED  JSR
 * AE9D  BD F7 81  JSR
 * AEA0  BD F6 4E  JSR
 * AEA3  39  RTS
 */
