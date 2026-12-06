/* BMHM $31 — 7393..742E;60 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/startup/reset_controllers.c
 * Finding: Legacy controller seeding matches high-level order and saturating MAP arithmetic. Restore exact MUL/ASLD flags, PSHA/PULB of old coolant across three calls, individual byte stores and literal callee PC continuations. No low-byte zeroing except explicit CLRB/STD.
 * Open scope: C614/C96A/C9F7/CA6B/925E/B1AC/B0E4/D14E callee semantics and RAM aliases; interrupt joins
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state controller_seeds_7393()
{
    A=nzv8(read8(0x082E)); write8(0x01C6,nzv8(A)); write8(0x01C3,nzv8(A)); // 7393..7399
    A=sub8(A,0x1A); B=nzv8(0x97); D=u16(A*B); C=bit(D,7); // 739C..73A0
    D=add16(D,0x0040); D=asld(D); if (C) D=nzv16(0xFFFF); // 73A1..73A7
    write8(0x01C0,nzv8(A)); write8(0x01C7,nzv8(A)); // 73AA/73AD
    call_resident(0xC614,0x73B3); // 73B0
    write8(0x004E,nzv8(read8(0x004E)|1)); // 73B3
    write8(0x0043,nzv8(read8(0x0043)|0x80)); // 73B6
    write8(0x0004,nzv8(read8(0x0004)&0xEF)); // 73B9
    A=nzv8(read8(0x0006)); push8(A); // 73BC/73BE
    call_resident(0xC96A,0x73C2); call_resident(0xC9F7,0x73C5); call_resident(0xCA6B,0x73C8);
    A=nzv8(read8(0x0006)); write8(0x0282,nzv8(A)); B=pull8(); // 73C8..73CD
    (void)sub8(B,read8(0x495A)); // 73CE
    if (!C) { // 73D1
        (void)sub8(A,read8(0x495B)); // 73D3
        if (!C) write8(0x0004,nzv8(read8(0x0004)|0x10)); // 73D6/73D8
    }
    call_resident(0x925E,0x73DE); // 73DB
    A=nzv8(read8(0x48BE)); // 73DE
    for_each_in_order(addr in {0x01D5,0x01D0,0x01D2}) write8(addr,nzv8(A)); // 73E1..73E7
    call_resident(0xB1AC,0x73ED); call_resident(0xB0E4,0x73F0); // 73EA/73ED
    A=nzv8(read8(0x01D9)); // 73F0
    for_each_in_order(addr in {0x01DC,0x01DA,0x01DB,0x01DE}) write8(addr,nzv8(A)); // 73F3..73FC
    A=nzv8(read8(0x48A5)); write8(0x01B5,nzv8(A)); // 73FF/7402
    call_resident(0xD14E,0x7408); // 7405
    A=nzv8(read8(0x01A1)); B=clear8(); write16(0x01A2,nzv16(D)); // 7408..740C
    call_resident(0x74D3,0x7412); // 740F
    B=clear8(); A=nzv8(read8(0x00A8)); (void)sub8(A,read8(0x4071)); // 7412..7415
    if (!C) B=nzv8(read8(0x4072)); // 7418/741A
    write8(0x0078,nzv8(B)); // 741D
    D=nzv16(read16(0x3FCA)); write16(0x0205,nzv16(D)); // 741F/7422
    D=nzv16(read16(0x3012)); write16(0x0851,nzv16(D)); // 7425/7428
    A=nzv8(read8(0x48E7)); write8(0x024A,nzv8(A)); // 742B/742E
    transfer(0x7431);
}

/* Exact reviewed PC/byte anchors:
 * 7393  B6 08 2E  LDAA
 * 7396  B7 01 C6  STAA
 * 7399  B7 01 C3  STAA
 * 739C  80 1A  SUBA
 * 739E  C6 97  LDAB
 * 73A0  3D  MUL
 * 73A1  C3 00 40  ADDD
 * 73A4  05  ASLD
 * 73A5  24 03  BCC
 * 73A7  CC FF FF  LDD
 * 73AA  B7 01 C0  STAA
 * 73AD  B7 01 C7  STAA
 * 73B0  BD C6 14  JSR
 * 73B3  14 4E 01  BSET
 * 73B6  14 43 80  BSET
 * 73B9  15 04 10  BCLR
 * 73BC  96 06  LDAA
 * 73BE  36  PSHA
 * 73BF  BD C9 6A  JSR
 * 73C2  BD C9 F7  JSR
 * 73C5  BD CA 6B  JSR
 * 73C8  96 06  LDAA
 * 73CA  B7 02 82  STAA
 * 73CD  33  PULB
 * 73CE  F1 49 5A  CMPB
 * 73D1  25 08  BCS
 * 73D3  B1 49 5B  CMPA
 * 73D6  25 03  BCS
 * 73D8  14 04 10  BSET
 * 73DB  BD 92 5E  JSR
 * 73DE  B6 48 BE  LDAA
 * 73E1  B7 01 D5  STAA
 * 73E4  B7 01 D0  STAA
 * 73E7  B7 01 D2  STAA
 * 73EA  BD B1 AC  JSR
 * 73ED  BD B0 E4  JSR
 * 73F0  B6 01 D9  LDAA
 * 73F3  B7 01 DC  STAA
 * 73F6  B7 01 DA  STAA
 * 73F9  B7 01 DB  STAA
 * 73FC  B7 01 DE  STAA
 * 73FF  B6 48 A5  LDAA
 * 7402  B7 01 B5  STAA
 * 7405  BD D1 4E  JSR
 * 7408  B6 01 A1  LDAA
 * 740B  5F  CLRB
 * 740C  FD 01 A2  STD
 * 740F  BD 74 D3  JSR
 * 7412  5F  CLRB
 * 7413  96 A8  LDAA
 * 7415  B1 40 71  CMPA
 * 7418  25 03  BCS
 * 741A  F6 40 72  LDAB
 * 741D  D7 78  STAB
 * 741F  FC 3F CA  LDD
 * 7422  FD 02 05  STD
 * 7425  FC 30 12  LDD
 * 7428  FD 08 51  STD
 * 742B  B6 48 E7  LDAA
 * 742E  B7 02 4A  STAA
 */
