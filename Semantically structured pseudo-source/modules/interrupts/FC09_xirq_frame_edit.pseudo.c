/* BMHM $31 — FC09..FC10;5 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/xirq_irq.c
 * Finding: Cause write precedes real PULA/ORAA/PSHA; SP wraps, A and NZV change temporarily, saved CCR is written back and RTI restores complete frame with X-mask rule. Legacy logical byte edit agrees only with a valid supplied frame.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state xirq_FC09() {
    write8(0x0000,nzv8(read8(0x0000)|4)); // FC09
    A=pull8(); // FC0C; flags unchanged
    A=nzv8(A|0x40); // FC0D
    push8(A); // FC0F
    rti_restore_frame(); // FC10; CCR,B,A,X,Y,PC, with X-mask restriction
}

/* Exact reviewed PC/byte anchors:
 * FC09  14 00 04  BSET
 * FC0C  32  PULA
 * FC0D  8A 40  ORAA
 * FC0F  36  PSHA
 * FC10  3B  RTI
 */
