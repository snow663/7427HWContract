/* BMHM $31 — C614..C667;34 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/baro_seed.c;pseudo-source/src/math/lookup16.c
 * Finding: Interior BARO seed entry uses retained high byte 02F4; only zero triggers default 4E68 and full word seed with B=0. Below 13 selects literal 8F; otherwise rounded 151/256 scaling. Four independent live lookup calls preserve separate reads and raw output stores. No new MAP acquisition here.
 * Open scope: BARO runtime upstream and RAM ownership; interrupt histories; lookup caller joins
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state baro_seed_C614()
{
    A=nzv8(read8(0x02F4)); // C614
    if (Z) { // C617
        A=nzv8(read8(0x4E68)); B=clear8(); // C619/C61C
        write8(0x02F3,nzv8(A)); write16(0x02F4,nzv16(D)); // C61D/C620
    }
    B=nzv8(A); A=nzv8(0x8F); B=sub8(B,0x0D); // C623/C624/C626
    if (!C) { // C628
        A=nzv8(0x97); D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // C62A..C62D
    }
    write8(0x01CC,nzv8(A)); // C62F
    B=nzv8(0x60); X=nzv16(0x4B60); call_resident(0xF4BD,0xC63A); // C632..C637
    write8(0x01E4,nzv8(A)); // C63A
    A=nzv8(read8(0x01CC)); B=nzv8(0x60); X=nzv16(0x4C89); // C63D..C642
    call_resident(0xF4BD,0xC648); write8(0x01E3,nzv8(A)); // C645/C648
    A=nzv8(read8(0x01CC)); B=nzv8(0x60); X=nzv16(0x4975); // C64B..C650
    call_resident(0xF4BD,0xC656); write8(0x01CD,nzv8(A)); // C653/C656
    A=nzv8(read8(0x01CC)); B=nzv8(0x60); X=nzv16(0x49D1); // C659..C65E
    call_resident(0xF4BD,0xC664); write8(0x01CE,nzv8(A)); // C661/C664
    PC=pull16(); transfer(PC); // C667
}

/* Exact reviewed PC/byte anchors:
 * C614  B6 02 F4  LDAA
 * C617  26 0A  BNE
 * C619  B6 4E 68  LDAA
 * C61C  5F  CLRB
 * C61D  B7 02 F3  STAA
 * C620  FD 02 F4  STD
 * C623  16  TAB
 * C624  86 8F  LDAA
 * C626  C0 0D  SUBB
 * C628  25 05  BCS
 * C62A  86 97  LDAA
 * C62C  3D  MUL
 * C62D  89 00  ADCA
 * C62F  B7 01 CC  STAA
 * C632  C6 60  LDAB
 * C634  CE 4B 60  LDX
 * C637  BD F4 BD  JSR
 * C63A  B7 01 E4  STAA
 * C63D  B6 01 CC  LDAA
 * C640  C6 60  LDAB
 * C642  CE 4C 89  LDX
 * C645  BD F4 BD  JSR
 * C648  B7 01 E3  STAA
 * C64B  B6 01 CC  LDAA
 * C64E  C6 60  LDAB
 * C650  CE 49 75  LDX
 * C653  BD F4 BD  JSR
 * C656  B7 01 CD  STAA
 * C659  B6 01 CC  LDAA
 * C65C  C6 60  LDAB
 * C65E  CE 49 D1  LDX
 * C661  BD F4 BD  JSR
 * C664  B7 01 CE  STAA
 * C667  39  RTS
 */
