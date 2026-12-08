/* BMHM $31 — B1AC..B1CE;14 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/throttle_zero.c;pseudo-source/src/math/lag16.c
 * Finding: Only raw TPS strictly above retained zero high byte admits this upward filter. Target word is raw:80, old word at 02F6, live gain pointer 5B27. Store full filtered word before comparing high byte against 5B24; equality also rereads the cap and writes cap:00. No cap is applied on the unadmitted path. Legacy scalar agrees for stable owner/calibration storage.
 * Open scope: F436 nested live ABI and gain reads, retained TPS ownership and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state throttle_zero_B1AC()
{
    A=nzv8(read8(0x00A6)); compare8(A,read8(0x02F6)); // B1AC..B1AE
    if(!(C||Z)) { // B1B1
        B=nzv8(0x80); X=nzv16(read16(0x02F6)); Y=nzv16(0x5B27);
        call_resident(0xF436,0xB1BF); // B1B3..B1BC
        write16(0x02F6,nzv16(D)); // B1BF
        compare8(A,read8(0x5B24)); // B1C2
        if(!C) { // B1C5
            A=nzv8(read8(0x5B24)); B=clear8();
            write16(0x02F6,nzv16(D)); // B1C7..B1CB
        }
    }
    PC=pull16(); transfer(PC); // B1CE
}

/* Exact reviewed PC/byte anchors:
 * B1AC  96 A6  LDAA
 * B1AE  B1 02 F6  CMPA
 * B1B1  23 1B  BLS
 * B1B3  C6 80  LDAB
 * B1B5  FE 02 F6  LDX
 * B1B8  18 CE 5B 27  LDY
 * B1BC  BD F4 36  JSR
 * B1BF  FD 02 F6  STD
 * B1C2  B1 5B 24  CMPA
 * B1C5  25 07  BCS
 * B1C7  B6 5B 24  LDAA
 * B1CA  5F  CLRB
 * B1CB  FD 02 F6  STD
 * B1CE  39  RTS
 */
