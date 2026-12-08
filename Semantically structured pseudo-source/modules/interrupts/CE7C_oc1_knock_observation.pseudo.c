/* BMHM $31 — CE7C..CEBA;34 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/oc1_irq.c
 * Finding: Legacy scalar and ordered hardware effects agree under stable state and calibration binding. Actual sample uses PSHB/PSHA and PULX; TSTA clips any nonzero delta high byte. Baseline STX precedes floor gate. RPM is reread for bias, and first carry bypasses old accumulator read. Explicit A/B/X, stack, CCR and RTI.
 * Open scope: Native entry/RTI ABI, ordered physical bus and device timing, interrupt admission histories, joined producer/consumer execution and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * rti_restore_frame is literal RTI (CCR,B,A,X,Y,PC; X-mask restriction).
 * asld: D left one, N/Z from result, C from old bit15, V=N xor C.
 * lsrb: B right one, C from old bit0, N=0, Z from result, V=N xor C.
 * Not a compilable firmware translation.
 */
machine_state oc1_irq_CE7C() {
    A=nzv8(0x80); write8(0x3023,nzv8(A)); // CE7C/CE7E
    D=nzv16(read16(0x3FC8)); // CE81
    push8(B); push8(A); // CE84/CE85; preserve original sample
    D=sub16(D,read16(0x0203)); // CE86
    test8(A); if (!Z) B=nzv8(0xFF); // CE89/CE8A/CE8C
    X=pull16(); // CE8E PULX, no flags
    write16(0x0203,nzv16(X)); // CE8F always advances baseline
    A=nzv8(B); // CE92 TBA
    X=nzv16(0x45DB); B=nzv8(read8(0x0062)); // CE93/CE96
    B=lsrb(B); B=lsrb(B); X=u16(X+B); // CE98/CE99/CE9A
    A=sub8(A,read8(X)); // CE9B
    if (C||Z) goto done; // CE9D BLS
    X=nzv16(0x461C); B=nzv8(read8(0x0062)); // CE9F/CEA2
    B=lsrb(B); B=lsrb(B); X=u16(X+B); // CEA4/CEA5/CEA6
    A=add8(A,read8(X),0); // CEA7
    if (C) { B=nzv8(0xFF); goto publish; } // CEA9/CEAB/CEAD
    B=nzv8(A); // CEAF TAB
    B=add8(B,read8(0x020D),0); // CEB0
    if (C) B=nzv8(0xFF); // CEB3/CEB5
publish:
    write8(0x020D,nzv8(B)); // CEB7
done:
    rti_restore_frame(); // CEBA
}

/* Exact reviewed PC/byte anchors:
 * CE7C  86 80  LDAA
 * CE7E  B7 30 23  STAA
 * CE81  FC 3F C8  LDD
 * CE84  37  PSHB
 * CE85  36  PSHA
 * CE86  B3 02 03  SUBD
 * CE89  4D  TSTA
 * CE8A  27 02  BEQ
 * CE8C  C6 FF  LDAB
 * CE8E  38  PULX
 * CE8F  FF 02 03  STX
 * CE92  17  TBA
 * CE93  CE 45 DB  LDX
 * CE96  D6 62  LDAB
 * CE98  54  LSRB
 * CE99  54  LSRB
 * CE9A  3A  ABX
 * CE9B  A0 00  SUBA
 * CE9D  23 1B  BLS
 * CE9F  CE 46 1C  LDX
 * CEA2  D6 62  LDAB
 * CEA4  54  LSRB
 * CEA5  54  LSRB
 * CEA6  3A  ABX
 * CEA7  AB 00  ADDA
 * CEA9  24 04  BCC
 * CEAB  C6 FF  LDAB
 * CEAD  20 08  BRA
 * CEAF  16  TAB
 * CEB0  FB 02 0D  ADDB
 * CEB3  24 02  BCC
 * CEB5  C6 FF  LDAB
 * CEB7  F7 02 0D  STAB
 * CEBA  3B  RTI
 */
