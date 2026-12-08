/* BMHM $31 — FC11..FC19;4 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/factory_reference_irq.c
 * Finding: Factory REF tail JMP74EE reaches cause RMW, A=01 and TFLG1 write01, then literal RTI. No fuel work, no invented TFLG1 read; acknowledgment is IC3 bit only.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state factory_reference_FC11() {
    write8(0x0000,nzv8(read8(0x0000)|2)); // FC11
    A=nzv8(1); // FC14
    write8(0x3023,nzv8(A)); // FC16
    rti_restore_frame(); // FC19
}

/* Exact reviewed PC/byte anchors:
 * FC11  14 00 02  BSET
 * FC14  86 01  LDAA
 * FC16  B7 30 23  STAA
 * FC19  3B  RTI
 */
