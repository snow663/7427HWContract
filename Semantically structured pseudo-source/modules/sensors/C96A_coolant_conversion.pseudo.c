/* BMHM $31 — C96A..C9BF;37 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/sensors/coolant_input.c;pseudo-source/src/sensors/temperature_internal.h
 * Finding: Existing table selection and 106/120 hysteresis agree. Preserve short-circuit 0043.7 then 004E.0 reads; converted sample published to A8 before range change. Fault fallback reads late default before runtime threshold and conditionally replaces it with early default; no-fault path rereads A8. Index is computed from fresh 0006 after first-conversion flag clear.
 * Open scope: table/flag ownership, asynchronous read changes and physical thermistor transfer behavior
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state coolant_input_C96A()
{
    A=nzv8(read8(0x082D)); X=nzv16(0xFC45); // C96A/C96D
    if ((read8(0x0043)&0x80)==0) { // C970
        if ((read8(0x004E)&1)==0) X=nzv16(0xFD45); // C974/C978
    }
    B=nzv8(A); X=u16(X+B); A=nzv8(read8(X)); // C97B..C97D
    write8(0x00A8,nzv8(A)); // C97F
    (void)sub8(A,0x78); // C981
    if (!C&&!Z) { // C983 -> C98E
        write8(0x004E,nzv8(read8(0x004E)&0xFE)); // C98E
    } else {
        (void)sub8(A,0x6A); // C985
        if (C||Z) write8(0x004E,nzv8(read8(0x004E)|1)); // C987/C989/C98C
    }
    if ((read8(0x0016)&0x60)!=0) { // C991
        A=nzv8(read8(0x5B1A)); // C995 late default read always
        X=nzv16(read16(0x00FD)); (void)sub16(X,read16(0x5B18)); // C998/C99A
        if (C||Z) A=nzv8(read8(0x5B1B)); // C99D/C99F
        write8(0x0006,nzv8(A)); // C9A2
        // C9A4 BRA C9AA
    } else {
        A=nzv8(read8(0x00A8)); write8(0x0006,nzv8(A)); // C9A6/C9A8
    }
    write8(0x0043,nzv8(read8(0x0043)&0x7F)); // C9AA
    A=nzv8(read8(0x0006)); A=sub8(A,0x10); // C9AD/C9AF
    if (C) { A=clear8(); } // C9B1/C9B3/C9B4
    else {
        (void)sub8(A,0xC0); if (!C&&!Z) A=nzv8(0xC0); // C9B6/C9B8/C9BA
    }
    write8(0x0283,nzv8(A)); // C9BC
    PC=pull16(); transfer(PC); // C9BF
}

/* Exact reviewed PC/byte anchors:
 * C96A  B6 08 2D  LDAA
 * C96D  CE FC 45  LDX
 * C970  12 43 80 07  BRSET
 * C974  12 4E 01 03  BRSET
 * C978  CE FD 45  LDX
 * C97B  16  TAB
 * C97C  3A  ABX
 * C97D  A6 00  LDAA
 * C97F  97 A8  STAA
 * C981  81 78  CMPA
 * C983  22 09  BHI
 * C985  81 6A  CMPA
 * C987  22 08  BHI
 * C989  14 4E 01  BSET
 * C98C  20 03  BRA
 * C98E  15 4E 01  BCLR
 * C991  13 16 60 11  BRCLR
 * C995  B6 5B 1A  LDAA
 * C998  DE FD  LDX
 * C99A  BC 5B 18  CPX
 * C99D  22 03  BHI
 * C99F  B6 5B 1B  LDAA
 * C9A2  97 06  STAA
 * C9A4  20 04  BRA
 * C9A6  96 A8  LDAA
 * C9A8  97 06  STAA
 * C9AA  15 43 80  BCLR
 * C9AD  96 06  LDAA
 * C9AF  80 10  SUBA
 * C9B1  24 03  BCC
 * C9B3  4F  CLRA
 * C9B4  20 06  BRA
 * C9B6  81 C0  CMPA
 * C9B8  23 02  BLS
 * C9BA  86 C0  LDAA
 * C9BC  B7 02 83  STAA
 * C9BF  39  RTS
 */
