/* BMHM $31 — 7535..7591;762A..764D;50 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/fuel/reference_crank.c
 * Finding: Strict skip gate and no age update on rejected reference. Literal saturating reference count avoids FF rewrite. Delivered packet is reloaded before async call; bytewise additive offset wraps before N-only clamp. Event age wraps FF to F0, writes before low-battery cap. Exit JMP77C6, not RTS.
 * Open scope: Physical output acceptance and timing, complete interrupt histories, stack and live alias replay, independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * LSRD: N=0, Z=result zero, C=old bit0, V=N xor C; ASLD sets NZVC.
 * INC/DEC update NZV only. XGDX does not change flags.
 * Not compilable firmware.
 */
machine_state reference_crank_7535() {
    D=nzv16(read16(0x0068)); write16(0x006A,nzv16(D)); // 7535/7537
    if (read8(0x0044)&0x10) goto reject; // 7539
    B=nzv8(read8(0x02CD)); B=inc8(B); // 753D/7540
    if (!Z) write8(0x02CD,nzv8(B)); // 7541/7543/7546
    goto qualify;
reject:
    X=nzv16(0x3000); A=nzv8(1); write8(X+0x23,nzv8(A)); // 7548..754D
    transfer(0x77C6); // 754F
qualify:
    A=nzv8(read8(0x0006)); X=nzv16(0x4DCD); // 7552/7554
    call_resident(0xF4C1,0x755A); // 7557
    (void)sub8(A,read8(0x02CD)); if (!C) goto reject; // 755A/755D
    X=nzv16(0x400C); // 755F
    if (!(read8(X)&4)) transfer(0x7630); // 7562/7579
    D=nzv16(read16(0x02CF)); call_resident(0x7827,0x756C); // 7566/7569
    write16(0x024C,nzv16(D)); X=nzv16(0x400B); // 756C/756F
    if (!(read8(X)&0x10)) transfer(0x762A); // 7572/7576
    if (read8(0x0019)&0x40) { // 757C
        D=lsrd(D); write16(0x024C,nzv16(D)); transfer(0x762A); // 7580/7581/7584
    }
    B=add8(B,read8(0x0256),0); A=add8(A,0,C); // 7587/758A
    if (N) D=nzv16(0x7FFF); // 758C/758E
    write16(0x0250,nzv16(D)); transfer(0x7594); // 7591
}
machine_state reference_crank_async_762A() {
    D=nzv16(read16(0x024C)); call_resident(0x8548,0x7630); // 762A/762D
    transfer(0x7630);
}
machine_state reference_crank_age_7630() {
    A=nzv8(read8(0x02CE)); A=inc8(A); if (Z) A=nzv8(0xF0); // 7630..7636
    write8(0x02CE,nzv8(A)); // 7638
    B=nzv8(read8(0x0055)); (void)sub8(B,read8(0x4D98)); // 763B/763D
    if (!C&&!Z) transfer(0x764D); // 7640
    (void)sub8(A,read8(0x4D97)); // 7642
    if (!C&&!Z) { A=nzv8(read8(0x4D97)); write8(0x02CE,nzv8(A)); } // 7645..764A
    transfer(0x77C6); // 764D
}

/* Exact reviewed PC/byte anchors:
 * 7535  DC 68  LDD
 * 7537  DD 6A  STD
 * 7539  12 44 10 0B  BRSET
 * 753D  F6 02 CD  LDAB
 * 7540  5C  INCB
 * 7541  27 0F  BEQ
 * 7543  F7 02 CD  STAB
 * 7546  20 0A  BRA
 * 7548  CE 30 00  LDX
 * 754B  86 01  LDAA
 * 754D  A7 23  STAA
 * 754F  7E 77 C6  JMP
 * 7552  96 06  LDAA
 * 7554  CE 4D CD  LDX
 * 7557  BD F4 C1  JSR
 * 755A  B1 02 CD  CMPA
 * 755D  24 E9  BCC
 * 755F  CE 40 0C  LDX
 * 7562  1F 00 04 13  BRCLR
 * 7566  FC 02 CF  LDD
 * 7569  BD 78 27  JSR
 * 756C  FD 02 4C  STD
 * 756F  CE 40 0B  LDX
 * 7572  1E 00 10 06  BRSET
 * 7576  7E 76 2A  JMP
 * 7579  7E 76 30  JMP
 * 757C  13 19 40 07  BRCLR
 * 7580  04  LSRD
 * 7581  FD 02 4C  STD
 * 7584  7E 76 2A  JMP
 * 7587  FB 02 56  ADDB
 * 758A  89 00  ADCA
 * 758C  2A 03  BPL
 * 758E  CC 7F FF  LDD
 * 7591  FD 02 50  STD
 * 762A  FC 02 4C  LDD
 * 762D  BD 85 48  JSR
 * 7630  B6 02 CE  LDAA
 * 7633  4C  INCA
 * 7634  26 02  BNE
 * 7636  86 F0  LDAA
 * 7638  B7 02 CE  STAA
 * 763B  D6 55  LDAB
 * 763D  F1 4D 98  CMPB
 * 7640  22 0B  BHI
 * 7642  B1 4D 97  CMPA
 * 7645  23 06  BLS
 * 7647  B6 4D 97  LDAA
 * 764A  B7 02 CE  STAA
 * 764D  7E 77 C6  JMP
 */
