/* BMHM $31 — 7594..7628;60 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/drivers/reference_crank_timer.c
 * Finding: Actual timer path is an in-ISR branch, not a native call. Bank A latch/gain/decrement path, bank B acknowledgment and count CLR, fresh timer reads, conditional deadline reload, force compare RMW and N-only selection retained. Two defensive overflow guards require direct-entry fixtures beyond ordinary caller range.
 * Open scope: Physical output acceptance and timing, complete interrupt histories, stack and live alias replay, independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * LSRD: N=0, Z=result zero, C=old bit0, V=N xor C; ASLD sets NZVC.
 * INC/DEC update NZV only. XGDX does not change flags.
 * Not compilable firmware.
 */
machine_state reference_crank_timer_7594() {
    X=nzv16(0x3000); // 7594
    if (read8(X+0x23)&1) goto bank_b; // 7597
    A=nzv8(read8(0x02CD)); (void)sub8(A,1); // 759B/759E
    if (Z) { write8(0x0053,nzv8(read8(0x0053)|0x20)); goto bank_a_force; } // 75A0..75A5
    if (!(read8(0x0053)&0x20)) goto bank_a_force; // 75A7
    push16(X); X=nzv16(0x0250); A=nzv8(read8(0x4960)); // 75AB..75AF
    call_resident(0xF550,0x75B5); X=pull16(); // 75B2/75B5
    D=asld(D); if (C) D=nzv16(0xFFFF); // 75B6..75B9
    write16(0x0250,nzv16(D)); // 75BC
    A=nzv8(read8(0x02CE)); A=dec8(A); (void)sub8(A,0xFF); // 75BF..75C3
    if (Z) A=inc8(A); write8(0x02CE,nzv8(A)); // 75C5..75C8
bank_a_force:
    write8(X+0x20,nzv8(read8(X+0x20)|3)); // 75CB
    write8(X+0x0B,nzv8(read8(X+0x0B)|8)); // 75CE
    call_resident(0x785A,0x75D4); // 75D1
    D=nzv16(read16(0x0250)); D=asld(D); if (C) D=nzv16(0xFFFF); // 75D4..75DA
    D=add16(D,read16(X+0x0E)); write16(0x0825,nzv16(D)); // 75DD/75DF
    write8(X+0x20,nzv8(read8(X+0x20)&0xFE)); // 75E2
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 75E5/75E7
    (void)sub16(D,read16(0x0825)); if (N) D=nzv16(read16(0x0825)); // 75EA..75F0
    write16(X+0x1E,nzv16(D)); transfer(0x7630); // 75F3/75F5
bank_b:
    A=nzv8(1); write8(X+0x23,nzv8(A)); // 75F7/75F9
    clear_memory8(0x084E); // 75FB
    write8(X+0x20,nzv8(read8(X+0x20)|0x0C)); // 75FE
    write8(X+0x0B,nzv8(read8(X+0x0B)|0x10)); // 7601
    write8(0x0053,nzv8(read8(0x0053)&0xDF)); // 7604
    D=nzv16(read16(0x0250)); D=asld(D); if (C) D=nzv16(0xFFFF); // 7607..760D
    D=add16(D,read16(X+0x0E)); write16(0x0827,nzv16(D)); // 7610/7612
    write8(X+0x20,nzv8(read8(X+0x20)&0xFB)); // 7615
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 7618/761A
    (void)sub16(D,read16(0x0827)); if (N) D=nzv16(read16(0x0827)); // 761D..7623
    write16(X+0x1C,nzv16(D)); transfer(0x7630); // 7626/7628
}

/* Exact reviewed PC/byte anchors:
 * 7594  CE 30 00  LDX
 * 7597  1E 23 01 5C  BRSET
 * 759B  B6 02 CD  LDAA
 * 759E  81 01  CMPA
 * 75A0  26 05  BNE
 * 75A2  14 53 20  BSET
 * 75A5  20 24  BRA
 * 75A7  13 53 20 20  BRCLR
 * 75AB  3C  PSHX
 * 75AC  CE 02 50  LDX
 * 75AF  B6 49 60  LDAA
 * 75B2  BD F5 50  JSR
 * 75B5  38  PULX
 * 75B6  05  ASLD
 * 75B7  24 03  BCC
 * 75B9  CC FF FF  LDD
 * 75BC  FD 02 50  STD
 * 75BF  B6 02 CE  LDAA
 * 75C2  4A  DECA
 * 75C3  81 FF  CMPA
 * 75C5  26 01  BNE
 * 75C7  4C  INCA
 * 75C8  B7 02 CE  STAA
 * 75CB  1C 20 03  BSET
 * 75CE  1C 0B 08  BSET
 * 75D1  BD 78 5A  JSR
 * 75D4  FC 02 50  LDD
 * 75D7  05  ASLD
 * 75D8  24 03  BCC
 * 75DA  CC FF FF  LDD
 * 75DD  E3 0E  ADDD
 * 75DF  FD 08 25  STD
 * 75E2  1D 20 01  BCLR
 * 75E5  EC 0E  LDD
 * 75E7  C3 00 02  ADDD
 * 75EA  1A B3 08 25  CPD
 * 75EE  2A 03  BPL
 * 75F0  FC 08 25  LDD
 * 75F3  ED 1E  STD
 * 75F5  20 39  BRA
 * 75F7  86 01  LDAA
 * 75F9  A7 23  STAA
 * 75FB  7F 08 4E  CLR
 * 75FE  1C 20 0C  BSET
 * 7601  1C 0B 10  BSET
 * 7604  15 53 20  BCLR
 * 7607  FC 02 50  LDD
 * 760A  05  ASLD
 * 760B  24 03  BCC
 * 760D  CC FF FF  LDD
 * 7610  E3 0E  ADDD
 * 7612  FD 08 27  STD
 * 7615  1D 20 04  BCLR
 * 7618  EC 0E  LDD
 * 761A  C3 00 02  ADDD
 * 761D  1A B3 08 27  CPD
 * 7621  2A 03  BPL
 * 7623  FC 08 27  LDD
 * 7626  ED 1C  STD
 * 7628  20 06  BRA
 */
