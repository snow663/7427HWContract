/* BMHM $31 — C56F..C582;10 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/battery_input.c;pseudo-source/src/drivers/adc_mux.c;pseudo-source/src/drivers/adc_convert.c
 * Finding: Mux2 selection occurs before SEI; conversion and ADR4 capture in B under mask; CLI precedes STAB0055. The instruction following CLI executes before maskable IRQ admission per current ISA contract. This is not save-and-restore of prior I; startup caller can leave with I cleared.
 * Open scope: actual pending IRQ and XIRQ histories, analog settling and 0055 owner binding
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state battery_acquisition_C56F()
{
    X=nzv16(0x3000); A=nzv8(2); // C56F/C572
    call_resident(0xF275,0xC577); // C574
    A=nzv8(1); // C577
    I=1; // C579 SEI, no saved prior mask
    call_resident(0xF25F,0xC57D); // C57A
    B=nzv8(read8(X+0x34)); // C57D
    cli_with_admission_rule(); // C57F
    write8(0x0055,nzv8(B)); // C580, next instruction after CLI
    PC=pull16(); transfer(PC); // C582
}

/* Exact reviewed PC/byte anchors:
 * C56F  CE 30 00  LDX
 * C572  86 02  LDAA
 * C574  BD F2 75  JSR
 * C577  86 01  LDAA
 * C579  0F  SEI
 * C57A  BD F2 5F  JSR
 * C57D  E6 34  LDAB
 * C57F  0E  CLI
 * C580  D7 55  STAB
 * C582  39  RTS
 */
