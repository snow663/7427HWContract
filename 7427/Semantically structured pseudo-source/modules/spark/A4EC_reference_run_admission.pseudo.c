/* BMHM $31 — A4EC..A57F;A59B..A5C4;A5DA..A5E2;80 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_admit.c
 * Finding: Pending latch consumption is not atomic; live RMW clears 0050.5 then sets fresh 0050.2. Adaptive decay rereads 01EA after three LSRD and complements; sign clamp. Fuel and spark admission independent, first REF bypasses both counters. No-REF path uses old X at age limit, incremented X otherwise; literal CLI even if SEI skipped; missing count checked before spark-running gate. AC51 and A5E5 are transfers, not C returns.
 * Open scope: Joined runtime histories of the new representation, all live alias/interrupt permutations, physical acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; COM sets NZ, V=0, C=1; SBCA subtracts operand+incoming C, sets NZVC.
 * compare leaves operand unchanged. FDIV follows existing machine-state contract.
 * Not compilable firmware.
 */
machine_state spark_admit_A4EC() {
    if (!(read8(0x0050)&0x20)) transfer(0xA59B); // A4EC/A53D
    write8(0x0050,nzv8(read8(0x0050)&0xDF)); // A4F0
    write8(0x0050,nzv8(read8(0x0050)|4)); // A4F3
    A=clear8(); B=clear8(); write16(0x0260,nzv16(D)); // A4F6..A4F8
    D=nzv16(read16(0x01EA)); D=lsrd(D); D=lsrd(D); D=lsrd(D); // A4FB..A500
    A=nzv8(~A); C=1; B=nzv8(~B); C=1; // A501/A502 COMA/COMB
    D=add16(D,read16(0x01EA)); // A503
    if (N) { A=clear8(); B=clear8(); } // A506..A509
    write16(0x01EA,nzv16(D)); clear_memory8(0x0202); // A50A/A50D
    if (!(read8(0x004F)&0x80)) goto not_running; // A510
    if (!(read8(0x004F)&0x10)) call_resident(0xA581,0xA51B); // A514/A518
    if (!(read8(0x004F)&0x40)) transfer(0xA5E5); // A51B/A57F
    if (read8(0x0051)&0x40) transfer(0xA5E5); // A51F/A57F
    B=nzv8(read8(0x414E)); X=nzv16(read16(0x01F2)); // A523/A526
    (void)sub16(X,0xFEF0); // A529
    if (!C&&!Z) { write8(0x0051,nzv8(read8(0x0051)|0x40)); transfer(0xA5E5); } // A52C/A538/A53B/A57F
    A=nzv8(0xFF); call_resident(0xF459,0xA533); // A52E/A530
    write16(0x01F2,nzv16(D)); transfer(0xA5E5); // A533/A536/A57F
not_running:
    if (!(read8(0x0044)&8)) { write8(0x0044,nzv8(read8(0x0044)|8)); transfer(0xAC51); } // A540..A547
    if (!(read8(0x004F)&0x10)) call_resident(0xA581,0xA551); // A54A/A54E
    D=nzv16(read16(0x3FC0)); (void)sub16(D,read16(0x4133)); // A551/A554
    if (!C) { clear_memory8(0x0210); transfer(0xAC51); } // A558..A55D
    write8(0x0210,inc8(read8(0x0210))); // A560
    A=nzv8(read8(0x0210)); (void)sub8(A,read8(0x4142)); // A563/A566
    if (C) transfer(0xAC51); // A569/A56B
    write8(0x004F,nzv8(read8(0x004F)|0x80)); clear_memory8(0x0210); // A56E/A571
    write8(0x0004,nzv8(read8(0x0004)|8)); write8(0x0051,nzv8(read8(0x0051)&0xBF)); // A574/A577
    A=clear8(); B=clear8(); write16(0x01F2,nzv16(D)); transfer(0xA5E5); // A57A..A57F
}
machine_state spark_no_reference_A59B() {
    X=nzv16(read16(0x0260)); (void)sub16(X,read16(0x4962)); // A59B/A59E
    if (C) { X=inc16_z(X); write16(0x0260,nzv16(X)); } // A5A1..A5A7
    else { A=clear8(); write8(0x306F,nzv8(A)); } // A5A9/A5AA
    (void)sub16(X,0x00A0); // A5AD
    if (!C) { // A5B0
        I=1; // A5B2 SEI
        A=nzv8(read8(0x4D96)); (void)sub8(A,read8(0x02CE)); // A5B3/A5B6
        if (C) write8(0x02CE,nzv8(A)); // A5B9/A5BB
    }
    cli_with_admission_rule(); // A5BE; always executed
    A=nzv8(read8(0x0202)); (void)sub8(A,0x17); // A5BF/A5C2
    if (!C) transfer(0xA5C6); // A5C4
    if (!(read8(0x004F)&0x80)) transfer(0xAC51); // A5DA/A5DE
    A=inc8(A); write8(0x0202,nzv8(A)); transfer(0xA5E5); // A5E1/A5E2
}

/* Exact reviewed PC/byte anchors:
 * A4EC  13 50 20 4D  BRCLR
 * A4F0  15 50 20  BCLR
 * A4F3  14 50 04  BSET
 * A4F6  4F  CLRA
 * A4F7  5F  CLRB
 * A4F8  FD 02 60  STD
 * A4FB  FC 01 EA  LDD
 * A4FE  04  LSRD
 * A4FF  04  LSRD
 * A500  04  LSRD
 * A501  43  COMA
 * A502  53  COMB
 * A503  F3 01 EA  ADDD
 * A506  2A 02  BPL
 * A508  4F  CLRA
 * A509  5F  CLRB
 * A50A  FD 01 EA  STD
 * A50D  7F 02 02  CLR
 * A510  13 4F 80 2C  BRCLR
 * A514  12 4F 10 03  BRSET
 * A518  BD A5 81  JSR
 * A51B  13 4F 40 60  BRCLR
 * A51F  12 51 40 5C  BRSET
 * A523  F6 41 4E  LDAB
 * A526  FE 01 F2  LDX
 * A529  8C FE F0  CPX
 * A52C  22 0A  BHI
 * A52E  86 FF  LDAA
 * A530  BD F4 59  JSR
 * A533  FD 01 F2  STD
 * A536  20 47  BRA
 * A538  14 51 40  BSET
 * A53B  20 42  BRA
 * A53D  7E A5 9B  JMP
 * A540  12 44 08 06  BRSET
 * A544  14 44 08  BSET
 * A547  7E AC 51  JMP
 * A54A  12 4F 10 03  BRSET
 * A54E  BD A5 81  JSR
 * A551  FC 3F C0  LDD
 * A554  1A B3 41 33  CPD
 * A558  25 06  BCS
 * A55A  7F 02 10  CLR
 * A55D  7E AC 51  JMP
 * A560  7C 02 10  INC
 * A563  B6 02 10  LDAA
 * A566  B1 41 42  CMPA
 * A569  24 03  BCC
 * A56B  7E AC 51  JMP
 * A56E  14 4F 80  BSET
 * A571  7F 02 10  CLR
 * A574  14 04 08  BSET
 * A577  15 51 40  BCLR
 * A57A  4F  CLRA
 * A57B  5F  CLRB
 * A57C  FD 01 F2  STD
 * A57F  20 64  BRA
 * A59B  FE 02 60  LDX
 * A59E  BC 49 62  CPX
 * A5A1  24 06  BCC
 * A5A3  08  INX
 * A5A4  FF 02 60  STX
 * A5A7  20 04  BRA
 * A5A9  4F  CLRA
 * A5AA  B7 30 6F  STAA
 * A5AD  8C 00 A0  CPX
 * A5B0  25 0C  BCS
 * A5B2  0F  SEI
 * A5B3  B6 4D 96  LDAA
 * A5B6  B1 02 CE  CMPA
 * A5B9  24 03  BCC
 * A5BB  B7 02 CE  STAA
 * A5BE  0E  CLI
 * A5BF  B6 02 02  LDAA
 * A5C2  81 17  CMPA
 * A5C4  25 14  BCS
 * A5DA  12 4F 80 03  BRSET
 * A5DE  7E AC 51  JMP
 * A5E1  4C  INCA
 * A5E2  B7 02 02  STAA
 */
