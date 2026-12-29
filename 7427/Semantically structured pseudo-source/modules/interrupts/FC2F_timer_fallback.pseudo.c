/* BMHM $31 — FC2F..FC39;5 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/timer_fallback_irq.c
 * Finding: Five vector aliases share literal TMSK1=A0 then TFLG1=5F; no TFLG2 or invented source-specific acknowledgment. A/flags and RTI explicit.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state timer_fallback_FC2F() {
    A=nzv8(0xA0); write8(0x3022,nzv8(A)); // FC2F/FC31
    A=nzv8(0x5F); write8(0x3023,nzv8(A)); // FC34/FC36
    rti_restore_frame(); // FC39
}

/* Exact reviewed PC/byte anchors:
 * FC2F  86 A0  LDAA
 * FC31  B7 30 22  STAA
 * FC34  86 5F  LDAA
 * FC36  B7 30 23  STAA
 * FC39  3B  RTI
 */
