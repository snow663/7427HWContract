/* BMHM $31 — F245..F25E;11 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/adc_inputs.c;pseudo-source/src/drivers/adc_convert.c
 * Finding: Legacy TPS/MAP/O2 order and sample_map gate agree. Preserve raw 0050.0 test after TPS publication; when set, ADR2 is not read and 082E remains untouched. Shared RTS at F25E also serves F20D. Timeout does not bypass reads.
 * Open scope: producer and consumer ownership of 0050.0 and sensor aliases; peripheral/interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state adc_inputs_F245()
{
    X=nzv16(0x3000); A=nzv8(0x14); // F245/F248
    bsr_resident(0xF25F,0xF24C); // F24A
    A=nzv8(read8(X+0x31)); write8(0x00A6,nzv8(A)); // F24C/F24E TPS
    if ((read8(0x0050)&1)==0) { // F250 BRSET skips both operations
        A=nzv8(read8(X+0x32)); write8(0x082E,nzv8(A)); // F254/F256 MAP
    }
    A=nzv8(read8(X+0x33)); write8(0x01D5,nzv8(A)); // F259/F25B O2
L_F25E:
    PC=pull16(); transfer(PC); // F25E shared leaf
}

/* Exact reviewed PC/byte anchors:
 * F245  CE 30 00  LDX
 * F248  86 14  LDAA
 * F24A  8D 13  BSR
 * F24C  A6 31  LDAA
 * F24E  97 A6  STAA
 * F250  12 50 01 05  BRSET
 * F254  A6 32  LDAA
 * F256  B7 08 2E  STAA
 * F259  A6 33  LDAA
 * F25B  B7 01 D5  STAA
 * F25E  39  RTS
 */
