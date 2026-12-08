/* BMHM $31 — 7650..7693;30 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/fuel/reference_decay.c
 * Finding: Enrichment zero bypasses age update. Saturating age avoids FF rewrite, two ASLA instructions use only second carry for coordinate FF, F4C1 preserves B across second lookup. High product byte compared with live age; memory INC wraps and count reread precedes threshold; CLR and underflow clamp explicit.
 * Open scope: Joined persistent state and live alias replay, actual interrupt entry/return histories, physical device acceptance and independent full review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * ASLA/ASLD set N/Z/C and V=N xor C; memory INC sets NZV, preserves C.
 * BITA is nzv8(A&operand) without changing A; RTI restores the real frame.
 * Not compilable firmware.
 */
machine_state reference_decay_7650() {
    A=nzv8(read8(0x02C9)); if (Z) transfer(0x7696); // 7650/7653
    A=nzv8(read8(0x0268)); A=inc8(A);
    if (!Z) write8(0x0268,nzv8(A)); // 7655..765B
    X=nzv16(0x4CBF); A=nzv8(read8(0x0006));
    call_resident(0xF4C1,0x7666); B=nzv8(A); // 765E..7666
    X=nzv16(0x4CD0); A=nzv8(read8(0x02CE));
    A=asla(A); A=asla(A); if (C) A=nzv8(0xFF); // 7667..7671
    call_resident(0xF4C1,0x7676); D=u16(A*B); C=bit(D,7);
    (void)sub8(A,read8(0x0268)); if (!C) transfer(0x7696); // 7673..767A
    write8(0x081E,inc8(read8(0x081E))); // 767C memory INC
    A=nzv8(read8(0x081E)); (void)sub8(A,read8(0x4964));
    if (C) transfer(0x7696); // 767F..7685
    clear_memory8(0x081E);
    A=nzv8(read8(0x02C9)); A=sub8(A,read8(0x0267));
    if (C) A=clear8(); write8(0x02C9,nzv8(A)); // 7687..7693
    transfer(0x7696);
}

/* Exact reviewed PC/byte anchors:
 * 7650  B6 02 C9  LDAA
 * 7653  27 41  BEQ
 * 7655  B6 02 68  LDAA
 * 7658  4C  INCA
 * 7659  27 03  BEQ
 * 765B  B7 02 68  STAA
 * 765E  CE 4C BF  LDX
 * 7661  96 06  LDAA
 * 7663  BD F4 C1  JSR
 * 7666  16  TAB
 * 7667  CE 4C D0  LDX
 * 766A  B6 02 CE  LDAA
 * 766D  48  ASLA
 * 766E  48  ASLA
 * 766F  24 02  BCC
 * 7671  86 FF  LDAA
 * 7673  BD F4 C1  JSR
 * 7676  3D  MUL
 * 7677  B1 02 68  CMPA
 * 767A  24 1A  BCC
 * 767C  7C 08 1E  INC
 * 767F  B6 08 1E  LDAA
 * 7682  B1 49 64  CMPA
 * 7685  25 0F  BCS
 * 7687  7F 08 1E  CLR
 * 768A  B6 02 C9  LDAA
 * 768D  B0 02 67  SUBA
 * 7690  24 01  BCC
 * 7692  4F  CLRA
 * 7693  B7 02 C9  STAA
 */
