/* BMHM $31 — FC04..FC07;FC1A..FC1D;FC24..FC27;6 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/swi_irq.c;pseudo-source/src/interrupts/illegal_trap.c;pseudo-source/src/interrupts/clock_failure.c
 * Finding: Three cause RMWs preserve unrelated bits and set NZV; each then executes its own literal BRA self-loop, not a host return or direct reset.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state swi_FC04() {
    write8(0x0000,nzv8(read8(0x0000)|0x08)); // FC04
FC07: goto FC07; // BRA self-loop
}
machine_state illegal_FC1A() {
    write8(0x0000,nzv8(read8(0x0000)|0x10)); // FC1A
FC1D: goto FC1D;
}
machine_state clock_failure_FC24() {
    write8(0x0000,nzv8(read8(0x0000)|0x40)); // FC24
FC27: goto FC27;
}

/* Exact reviewed PC/byte anchors:
 * FC04  14 00 08  BSET
 * FC07  20 FE  BRA
 * FC1A  14 00 10  BSET
 * FC1D  20 FE  BRA
 * FC24  14 00 40  BSET
 * FC27  20 FE  BRA
 */
