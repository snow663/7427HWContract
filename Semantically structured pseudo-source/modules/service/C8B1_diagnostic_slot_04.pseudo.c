/* BMHM $31 — $C8B1–$C8D5.
 * Call the common diagnostics in order, including the four literal reserved returns.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_slot_04_C8B1() {
LC8B1: call_resident(0xEE5F,0xC8B4);
LC8B4: call_resident(0xEE60,0xC8B7);
LC8B7: call_resident(0xED3F,0xC8BA);
LC8BA: call_resident(0xED80,0xC8BD);
LC8BD: call_resident(0xEDC1,0xC8C0);
LC8C0: call_resident(0xEA40,0xC8C3);
LC8C3: call_resident(0xEA7C,0xC8C6);
LC8C6: call_resident(0xEC79,0xC8C9);
LC8C9: call_resident(0xEB17,0xC8CC);
LC8CC: call_resident(0xEB18,0xC8CF);
LC8CF: call_resident(0xEB19,0xC8D2);
LC8D2: call_resident(0xEB4D,0xC8D5);
LC8D5: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C8B1  BD EE 5F  JSR
 * C8B4  BD EE 60  JSR
 * C8B7  BD ED 3F  JSR
 * C8BA  BD ED 80  JSR
 * C8BD  BD ED C1  JSR
 * C8C0  BD EA 40  JSR
 * C8C3  BD EA 7C  JSR
 * C8C6  BD EC 79  JSR
 * C8C9  BD EB 17  JSR
 * C8CC  BD EB 18  JSR
 * C8CF  BD EB 19  JSR
 * C8D2  BD EB 4D  JSR
 * C8D5  39  RTS
 */
