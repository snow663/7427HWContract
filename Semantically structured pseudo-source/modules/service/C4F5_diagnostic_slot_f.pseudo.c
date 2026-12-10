/* BMHM $31 — $C4F5–$C513.
 * Invoke the ten native observations in order. Freeze is sampled independently in each callee.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_slot_f_C4F5() {
LC4F5: call_resident(0xE905,0xC4F8);
LC4F8: call_resident(0xE99E,0xC4FB);
LC4FB: call_resident(0xEE02,0xC4FE);
LC4FE: call_resident(0xEE61,0xC501);
LC501: call_resident(0xEEBC,0xC504);
LC504: call_resident(0xEC2D,0xC507);
LC507: call_resident(0xECFF,0xC50A);
LC50A: call_resident(0xEF88,0xC50D);
LC50D: call_resident(0xF02F,0xC510);
LC510: call_resident(0xF0AD,0xC513);
LC513: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C4F5  BD E9 05  JSR
 * C4F8  BD E9 9E  JSR
 * C4FB  BD EE 02  JSR
 * C4FE  BD EE 61  JSR
 * C501  BD EE BC  JSR
 * C504  BD EC 2D  JSR
 * C507  BD EC FF  JSR
 * C50A  BD EF 88  JSR
 * C50D  BD F0 2F  JSR
 * C510  BD F0 AD  JSR
 * C513  39  RTS
 */
