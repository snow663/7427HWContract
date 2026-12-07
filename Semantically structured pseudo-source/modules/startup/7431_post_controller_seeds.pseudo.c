/* BMHM $31 — 7431..7456;16 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/startup/reset_serial.c;pseudo-source/src/startup/reset_sequence.c
 * Finding: Legacy reset_serial name misleading: literal scheduler phase 0E, BLM seed 80, startup counter 14, COP 55/AA and output shadow 40. Exact RAM[0004].3 controls ROM[4D96] to 02CE. No SCI init or calibration-phase parameter here.
 * Open scope: named RAM aliases, BLM clamp call joins and watchdog peripheral behavior
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state post_controller_seeds_7431()
{
    A=nzv8(0x0E); write8(0x0002,nzv8(A)); // 7431/7433
    A=nzv8(0x80); write8(0x0248,nzv8(A)); // 7435/7437
    A=nzv8(0x14); write8(0x0049,nzv8(A)); // 743A/743C
    call_resident(0xF28E,0x7441); // 743E
    A=nzv8(0x55); write8(0x303A,nzv8(A)); // 7441/7443
    A=nzv8(0xAA); write8(0x303A,nzv8(A)); // 7446/7448
    A=nzv8(0x40); write8(0x004C,nzv8(A)); // 744B/744D
    if ((read8(0x0004)&8)!=0) { // 744F
        A=nzv8(read8(0x4D96)); write8(0x02CE,nzv8(A)); // 7453/7456
    }
    transfer(0x7459);
}

/* Exact reviewed PC/byte anchors:
 * 7431  86 0E  LDAA
 * 7433  97 02  STAA
 * 7435  86 80  LDAA
 * 7437  B7 02 48  STAA
 * 743A  86 14  LDAA
 * 743C  97 49  STAA
 * 743E  BD F2 8E  JSR
 * 7441  86 55  LDAA
 * 7443  B7 30 3A  STAA
 * 7446  86 AA  LDAA
 * 7448  B7 30 3A  STAA
 * 744B  86 40  LDAA
 * 744D  97 4C  STAA
 * 744F  13 04 08 06  BRCLR
 * 7453  B6 4D 96  LDAA
 * 7456  B7 02 CE  STAA
 */
