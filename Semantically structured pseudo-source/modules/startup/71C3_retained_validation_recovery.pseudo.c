/* BMHM $31 — 71C3..7391;211 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/startup/reset_retained.c;pseudo-source/src/system/boot_rom_validate.c;pseudo-source/src/system/boot_retained_validate.c;pseudo-source/src/system/boot_adaptive_validate.c;pseudo-source/src/system/boot_recovery.c
 * Finding: Legacy recovery algorithms are substantially correct. Restore Y checksum ABI, exact 7208 captured-A nonreturning loop, three clear calls, stack-saved B and cumulative-sum observation. Nineteen recovery groups are unrolled ROM, not an extra machine loop; final three stores use live B=0. ID AA bypasses checksum mismatch only after CONFIG=0B.
 * Open scope: asynchronous IRQ behavior during wait and recovery; memory alias ownership; helper call joins; actual peripheral effects
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state retained_validation_71C3()
{
    // Configuration and ROM validation; failure is not a host return.
    write8(0x0005,nzv8(read8(0x0005)&0xEF)); // 71C3
    A=nzv8(read8(0x303F)); (void)sub8(A,0x0B); // 71C6/71C9
    if (!Z) { // 71CB
        write8(0x003A,nzv8(read8(0x003A)|4)); // 71CD
        goto rom_failure; // 71D0
    }
    X=nzv16(0x4008); call_resident(0xF2AA,0x71D8); // 71D2/71D5
    A=nzv8(read8(0x4008)); (void)sub16(Y,read16(0x4006)); // 71D8/71DB
    if (Z) { // 71DF
        (void)sub8(A,0x31); if (Z) goto retained; // 71E1/71E3
    }
    (void)sub8(A,0xAA); if (Z) goto retained; // 71E5/71E7
    write8(0x003A,nzv8(read8(0x003A)|2)); // 71E9
rom_failure:
    write8(0x0005,nzv8(read8(0x0005)|0x10)); // 71EC
    D=nzv16(read16(0x3FFC)); call_resident(0xF3ED,0x71F5); // 71EF/71F2
    B=nzv8(B&0xF7); write16(0x3FFC,nzv16(D)); // 71F5/71F7
    write8(0x001A,nzv8(read8(0x001A)|0x20)); // 71FA
    write8(0x000F,nzv8(read8(0x000F)|0x20)); // 71FD
    call_resident(0xF326,0x7203); write8(0x0015,nzv8(A)); // 7200/7203
    A=nzv8(read8(0x082F)); // 7205: exactly one read
L7208:
    (void)sub8(A,0x64); if (!C) goto L7208; // 7208/720A; captured A, not ADC polling
retained:
    call_resident(0xF326,0x720F); (void)sub8(A,read8(0x0015)); // 720C/720F
    if (!Z) { // 7211
        X=nzv16(0); D=nzv16(0x000B); call_resident(0xF2FD,0x721C); // 7213..7219
        X=nzv16(0x000B); D=nzv16(0x002B); call_resident(0xF2FD,0x7225); // 721C..7222
        X=nzv16(0x029D); D=nzv16(0x00B1); call_resident(0xF2FD,0x722E); // 7225..722B
        A=nzv8(read8(0x5B24)); B=nzv8(0x80); write16(0x02F6,nzv16(D)); // 722E..7233
        call_resident(0xF280,0x7239); // 7236
        write8(0x0046,nzv8(read8(0x0046)|0x40)); // 7239
    }
    write8(0x0086,nzv8(read8(0x0086)|8)); // 723C

    // Adaptive integrity: sum of 52 bytes, including checksum byte 032B.
    Y=nzv16(0); X=nzv16(0x032B); B=nzv8(0x34); A=clear8(); // 723F..7248
    push8(B); // 7249
    do {
        A=add8(A,read8(X),0); // 724A
        if (!Z) Y=nzv16(1); // 724C/724E, remembers any nonzero cumulative sum
        X=dec16_z(X); B=dec8(B); // 7252/7253
    } while (!Z); // 7254
    B=pull8(); (void)sub16(Y,0); // 7256/7257
    if (!Z) { // 725B
        test8(A); if (Z) goto recovery; // 725D/725E
    }
    A=nzv8(0x80); // 7260
    do {
        X=inc16_z(X); write8(X,nzv8(A)); B=dec8(B); // 7262/7263/7265
    } while (!Z); // 7266: 02F8..032B inclusive
    write8(0x003A,nzv8(read8(0x003A)|0x40)); // 7268
recovery:
    A=nzv8(read8(0x4132)); B=clear8(); write16(0x01F6,nzv16(D)); // 726B..726F
    // Source unrolled groups, six instructions each. No simulated loop counter.
    for_each_in_order((addr,limit) in {
        {0x1F,0x5B1E},{0x20,0x5B21},{0x21,0x5B42},{0x22,0x5B52},
        {0x23,0x5B58},{0x24,0x5B5E},{0x25,0x5B62},{0x26,0x5B75},
        {0x27,0x5B76},{0x28,0x5B7A},{0x29,0x5B8C},{0x2A,0x5B90},
        {0x2B,0x5BA3},{0x2C,0x5BA5},{0x2D,0x5BA7},{0x2E,0x5BA9},
        {0x2F,0x5BAB},{0x30,0x5BC0},{0x31,0x5BCA}
    }) { // 7272..7354, group start 7272 + 0x0C*i
        A=nzv8(read8(addr));
        if (!Z) {
            (void)sub8(A,read8(limit));
            if (C) { A=dec8(A); write8(addr,nzv8(A)); }
        }
    }
    if ((read8(0x001E)&4)!=0) { // 7356
        A=nzv8(read8(0x0031)); (void)sub8(A,read8(0x5BCA)); // 735A/735C
        if (C) { // 735F
            A=inc8(A); A=inc8(A); write8(0x0031,nzv8(A)); // 7361..7363
            write8(0x001E,nzv8(read8(0x001E)&0xFB)); // 7365
        }
    }
    write8(0x0019,nzv8(read8(0x0019)&0xFB)); // 7368
    write8(0x0019,nzv8(read8(0x0019)&0xFD)); // 736B
    X=nzv16(0x400F); // 736E
    if ((read8(X)&0x80)!=0) write8(0x0017,nzv8(read8(0x0017)&0xDF)); // 7371/7375
    X=nzv16(0x5B00); // 7378
    for_each_in_order(i in {0,1,2}) { // 737B..7391, group start 737B+8*i
        A=nzv8(read8(0x0032+i)); (void)sub8(A,read8(X+0xC7+i));
        if (!C) write8(0x0032+i,nzv8(B)); // B still zero from 726E
    }
    transfer(0x7393);
}

/* Exact reviewed PC/byte anchors:
 * 71C3  15 05 10  BCLR
 * 71C6  B6 30 3F  LDAA
 * 71C9  81 0B  CMPA
 * 71CB  27 05  BEQ
 * 71CD  14 3A 04  BSET
 * 71D0  20 1A  BRA
 * 71D2  CE 40 08  LDX
 * 71D5  BD F2 AA  JSR
 * 71D8  B6 40 08  LDAA
 * 71DB  18 BC 40 06  CPY
 * 71DF  26 04  BNE
 * 71E1  81 31  CMPA
 * 71E3  27 27  BEQ
 * 71E5  81 AA  CMPA
 * 71E7  27 23  BEQ
 * 71E9  14 3A 02  BSET
 * 71EC  14 05 10  BSET
 * 71EF  FC 3F FC  LDD
 * 71F2  BD F3 ED  JSR
 * 71F5  C4 F7  ANDB
 * 71F7  FD 3F FC  STD
 * 71FA  14 1A 20  BSET
 * 71FD  14 0F 20  BSET
 * 7200  BD F3 26  JSR
 * 7203  97 15  STAA
 * 7205  B6 08 2F  LDAA
 * 7208  81 64  CMPA
 * 720A  24 FC  BCC
 * 720C  BD F3 26  JSR
 * 720F  91 15  CMPA
 * 7211  27 29  BEQ
 * 7213  CE 00 00  LDX
 * 7216  CC 00 0B  LDD
 * 7219  BD F2 FD  JSR
 * 721C  CE 00 0B  LDX
 * 721F  CC 00 2B  LDD
 * 7222  BD F2 FD  JSR
 * 7225  CE 02 9D  LDX
 * 7228  CC 00 B1  LDD
 * 722B  BD F2 FD  JSR
 * 722E  B6 5B 24  LDAA
 * 7231  C6 80  LDAB
 * 7233  FD 02 F6  STD
 * 7236  BD F2 80  JSR
 * 7239  14 46 40  BSET
 * 723C  14 86 08  BSET
 * 723F  18 CE 00 00  LDY
 * 7243  CE 03 2B  LDX
 * 7246  C6 34  LDAB
 * 7248  4F  CLRA
 * 7249  37  PSHB
 * 724A  AB 00  ADDA
 * 724C  27 04  BEQ
 * 724E  18 CE 00 01  LDY
 * 7252  09  DEX
 * 7253  5A  DECB
 * 7254  26 F4  BNE
 * 7256  33  PULB
 * 7257  18 8C 00 00  CPY
 * 725B  27 03  BEQ
 * 725D  4D  TSTA
 * 725E  27 0B  BEQ
 * 7260  86 80  LDAA
 * 7262  08  INX
 * 7263  A7 00  STAA
 * 7265  5A  DECB
 * 7266  26 FA  BNE
 * 7268  14 3A 40  BSET
 * 726B  B6 41 32  LDAA
 * 726E  5F  CLRB
 * 726F  FD 01 F6  STD
 * 7272  96 1F  LDAA
 * 7274  27 08  BEQ
 * 7276  B1 5B 1E  CMPA
 * 7279  24 03  BCC
 * 727B  4A  DECA
 * 727C  97 1F  STAA
 * 727E  96 20  LDAA
 * 7280  27 08  BEQ
 * 7282  B1 5B 21  CMPA
 * 7285  24 03  BCC
 * 7287  4A  DECA
 * 7288  97 20  STAA
 * 728A  96 21  LDAA
 * 728C  27 08  BEQ
 * 728E  B1 5B 42  CMPA
 * 7291  24 03  BCC
 * 7293  4A  DECA
 * 7294  97 21  STAA
 * 7296  96 22  LDAA
 * 7298  27 08  BEQ
 * 729A  B1 5B 52  CMPA
 * 729D  24 03  BCC
 * 729F  4A  DECA
 * 72A0  97 22  STAA
 * 72A2  96 23  LDAA
 * 72A4  27 08  BEQ
 * 72A6  B1 5B 58  CMPA
 * 72A9  24 03  BCC
 * 72AB  4A  DECA
 * 72AC  97 23  STAA
 * 72AE  96 24  LDAA
 * 72B0  27 08  BEQ
 * 72B2  B1 5B 5E  CMPA
 * 72B5  24 03  BCC
 * 72B7  4A  DECA
 * 72B8  97 24  STAA
 * 72BA  96 25  LDAA
 * 72BC  27 08  BEQ
 * 72BE  B1 5B 62  CMPA
 * 72C1  24 03  BCC
 * 72C3  4A  DECA
 * 72C4  97 25  STAA
 * 72C6  96 26  LDAA
 * 72C8  27 08  BEQ
 * 72CA  B1 5B 75  CMPA
 * 72CD  24 03  BCC
 * 72CF  4A  DECA
 * 72D0  97 26  STAA
 * 72D2  96 27  LDAA
 * 72D4  27 08  BEQ
 * 72D6  B1 5B 76  CMPA
 * 72D9  24 03  BCC
 * 72DB  4A  DECA
 * 72DC  97 27  STAA
 * 72DE  96 28  LDAA
 * 72E0  27 08  BEQ
 * 72E2  B1 5B 7A  CMPA
 * 72E5  24 03  BCC
 * 72E7  4A  DECA
 * 72E8  97 28  STAA
 * 72EA  96 29  LDAA
 * 72EC  27 08  BEQ
 * 72EE  B1 5B 8C  CMPA
 * 72F1  24 03  BCC
 * 72F3  4A  DECA
 * 72F4  97 29  STAA
 * 72F6  96 2A  LDAA
 * 72F8  27 08  BEQ
 * 72FA  B1 5B 90  CMPA
 * 72FD  24 03  BCC
 * 72FF  4A  DECA
 * 7300  97 2A  STAA
 * 7302  96 2B  LDAA
 * 7304  27 08  BEQ
 * 7306  B1 5B A3  CMPA
 * 7309  24 03  BCC
 * 730B  4A  DECA
 * 730C  97 2B  STAA
 * 730E  96 2C  LDAA
 * 7310  27 08  BEQ
 * 7312  B1 5B A5  CMPA
 * 7315  24 03  BCC
 * 7317  4A  DECA
 * 7318  97 2C  STAA
 * 731A  96 2D  LDAA
 * 731C  27 08  BEQ
 * 731E  B1 5B A7  CMPA
 * 7321  24 03  BCC
 * 7323  4A  DECA
 * 7324  97 2D  STAA
 * 7326  96 2E  LDAA
 * 7328  27 08  BEQ
 * 732A  B1 5B A9  CMPA
 * 732D  24 03  BCC
 * 732F  4A  DECA
 * 7330  97 2E  STAA
 * 7332  96 2F  LDAA
 * 7334  27 08  BEQ
 * 7336  B1 5B AB  CMPA
 * 7339  24 03  BCC
 * 733B  4A  DECA
 * 733C  97 2F  STAA
 * 733E  96 30  LDAA
 * 7340  27 08  BEQ
 * 7342  B1 5B C0  CMPA
 * 7345  24 03  BCC
 * 7347  4A  DECA
 * 7348  97 30  STAA
 * 734A  96 31  LDAA
 * 734C  27 08  BEQ
 * 734E  B1 5B CA  CMPA
 * 7351  24 03  BCC
 * 7353  4A  DECA
 * 7354  97 31  STAA
 * 7356  13 1E 04 0E  BRCLR
 * 735A  96 31  LDAA
 * 735C  B1 5B CA  CMPA
 * 735F  24 07  BCC
 * 7361  4C  INCA
 * 7362  4C  INCA
 * 7363  97 31  STAA
 * 7365  15 1E 04  BCLR
 * 7368  15 19 04  BCLR
 * 736B  15 19 02  BCLR
 * 736E  CE 40 0F  LDX
 * 7371  1F 00 80 03  BRCLR
 * 7375  15 17 20  BCLR
 * 7378  CE 5B 00  LDX
 * 737B  96 32  LDAA
 * 737D  A1 C7  CMPA
 * 737F  25 02  BCS
 * 7381  D7 32  STAB
 * 7383  96 33  LDAA
 * 7385  A1 C8  CMPA
 * 7387  25 02  BCS
 * 7389  D7 33  STAB
 * 738B  96 34  LDAA
 * 738D  A1 C9  CMPA
 * 738F  25 02  BCS
 * 7391  D7 34  STAB
 */
