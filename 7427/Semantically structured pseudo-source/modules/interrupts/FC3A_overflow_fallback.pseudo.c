/* BMHM $31 — FC3A..FC44;5 rooted starts;shared FC44 RTI
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/overflow_fallback_irq.c;pseudo-source/src/interrupts/spi_irq.c
 * Finding: Three overflow/accumulator aliases write TMSK2=03 then TFLG2=FF and fall through to FC44; SPI vector enters that same RTI directly. No status/data read on SPI.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state overflow_fallback_FC3A() {
    A=nzv8(3); write8(0x3024,nzv8(A)); // FC3A/FC3C
    A=nzv8(0xFF); write8(0x3025,nzv8(A)); // FC3F/FC41
    transfer(0xFC44); // literal fall-through
}
machine_state spi_or_overflow_return_FC44() {
    rti_restore_frame(); // FC44; no other SPI body
}

/* Exact reviewed PC/byte anchors:
 * FC3A  86 03  LDAA
 * FC3C  B7 30 24  STAA
 * FC3F  86 FF  LDAA
 * FC41  B7 30 25  STAA
 * FC44  3B  RTI
 */
