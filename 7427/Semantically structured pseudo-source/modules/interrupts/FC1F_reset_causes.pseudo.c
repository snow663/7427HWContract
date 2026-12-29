/* BMHM $31 — FC1F..FC22;FC29..FC2C;4 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/cop_reset.c;pseudo-source/src/interrupts/external_reset.c
 * Finding: COP and external reset set distinct retained cause bits and join at FC2C JMP7100 without a JSR frame. CPU reset state is supplied by hardware, not fabricated here.
 * Open scope: Hardware entry/arbitration, physical reset/flag behavior, complete frame/IRQ histories and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md. rti_restore_frame denotes literal RTI,
 * pulling CCR,B,A,X,Y,PC in machine order, not a host return.
 * Not a compilable firmware translation.
 */
machine_state cop_reset_FC1F() {
    write8(0x0000,nzv8(read8(0x0000)|0x20)); // FC1F
    transfer(0xFC2C); // FC22 BRA; skips FC24 and FC29
}
machine_state external_reset_FC29() {
    write8(0x0000,nzv8(read8(0x0000)|0x80)); // FC29
    transfer(0xFC2C); // fall-through
}
machine_state reset_join_FC2C() {
    transfer(0x7100); // FC2C JMP; no push
}

/* Exact reviewed PC/byte anchors:
 * FC1F  14 00 20  BSET
 * FC22  20 08  BRA
 * FC29  14 00 80  BSET
 * FC2C  7E 71 00  JMP
 */
