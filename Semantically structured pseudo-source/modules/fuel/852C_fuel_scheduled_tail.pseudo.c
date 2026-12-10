/* BMHM $31 — $852C–$8547.
 * Select oxygen/VSS or battery/AFR/governor work. The battery path samples
 * phase again after its callee. Preserve all native return addresses.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state fuel_scheduled_tail_852C() {
L852C: if (read8(0x0002) & 0x02) goto L8538;
L8530: call_resident(0x863D,0x8533);
L8533: call_resident(0xD4A3,0x8536);
L8536: goto L8547;
L8538: call_resident(0x8613,0x853B);
L853B: if (!(read8(0x0002) & 0x04)) goto L8544;
L853F: call_resident(0x891E,0x8542);
L8542: goto L8547;
L8544: call_resident(0x8EB4,0x8547);
L8547: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 852C  12 02 02 08  BRSET
 * 8530  BD 86 3D  JSR
 * 8533  BD D4 A3  JSR
 * 8536  20 0F  BRA
 * 8538  BD 86 13  JSR
 * 853B  13 02 04 05  BRCLR
 * 853F  BD 89 1E  JSR
 * 8542  20 03  BRA
 * 8544  BD 8E B4  JSR
 * 8547  39  RTS
 */
