/* BMHM $31 — D14E..D1F5;70 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/emissions/egr_feedback.c;pseudo-source/src/math/lag16.c;pseudo-source/src/math/lag8.c;pseudo-source/src/drivers/adc_mux.c;pseudo-source/src/drivers/adc_convert.c
 * Finding: Disabled path clears only 01B9 and jumps to RTS. Enabled body inlines mux and ADC operations under SEI, then CLI before ADR4 read; timeout still publishes sample. Closed-zero tracking uses F459 and lower bound; F436 target derives from high byte of sample:80 minus zero, with negative clamp and product cap 3FC0 before two shifts. Publication adds 0080 with word wrap. Position >80 sets 0041.0; when command zero and flag set, clear flag then add literal 2 to zero high byte with byte wrap before upper cap. Legacy scalar agrees; restore literal register and bus effects.
 * Open scope: F436/F459 nested ABI, physical feedback sensor/ADC, RAM aliases, timing and interrupt histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state egr_feedback_D14E()
{
    A=nzv8(read8(0x400D)); (void)nzv8(A&2); // D14E/D151
    if(Z) { A=clear8(); store8_nzv(0x01B9,A); goto L_D1F5; } // D153..D159
    X=nzv16(0x3000); I=1; A=nzv8(3); // D15C..D160
    write8(u16(X+8),nzv8(read8(u16(X+8))&0xC7)); // D162
    A=asl8(A); A=asl8(A); A=asl8(A); // D165..D167
    A=nzv8(A|read8(u16(X+8))); store8_nzv(u16(X+8),A); // D168/D16A
    A=nzv8(1); write8(0x001A,nzv8(read8(0x001A)&0xFD));
    store8_nzv(0x3030,A); B=nzv8(0x0C); // D16C..D174
    do { // D176
        if(read8(u16(X+0x30))&0x80) goto L_D183;
        B=dec8(B); // D17A
    } while(!Z); // D17B
    write8(0x003A,nzv8(read8(0x003A)|1)); write8(0x001A,nzv8(read8(0x001A)|2)); // D17D/D180
L_D183:
    cli_with_admission_rule(); A=nzv8(read8(u16(X+0x34))); // D183/D184
    store8_nzv(0x01B4,A); compare8(A,read8(0x01B5)); // D186/D189
    if(C) { // D18C
        X=nzv16(read16(0x01B5)); B=nzv8(read8(0x48A7));
        call_resident(0xF459,0xD197); // D18E..D194
        compare8(A,read8(0x48A6)); // D197
        if(C) { A=nzv8(read8(0x48A6)); B=clear8(); } // D19A..D19F
        write16(0x01B5,nzv16(D)); // D1A0
    }
    A=nzv8(read8(0x01B4)); B=nzv8(0x80);
    D=sub16(D,read16(0x01B5)); if(C) A=clear8(); // D1A3..D1AD
    B=nzv8(read8(0x48A4)); D=u16(A*B); C=bit(D,7); // D1AE/D1B1
    (void)sub16(D,0x3FC0); if(!(C||Z)) D=nzv16(0x3FC0); // D1B2..D1B8
    D=asld(D); D=asld(D); // D1BB/D1BC
    X=nzv16(read16(0x01B7)); Y=nzv16(0x48A8);
    call_resident(0xF436,0xD1C7); // D1BD..D1C4
    write16(0x01B7,nzv16(D)); D=add16(D,0x0080);
    store8_nzv(0x01B9,A); compare8(A,0x80); // D1C7..D1D0
    if(!(C||Z)) { // D1D2
        write8(0x0041,nzv8(read8(0x0041)|1)); goto L_D1F5; // D1D4/D1D7
    }
    test8(read8(0x01AE)); if(!Z) goto L_D1F5; // D1D9/D1DC
    if(!(read8(0x0041)&1)) goto L_D1F5; // D1DE
    write8(0x0041,nzv8(read8(0x0041)&0xFE)); // D1E2
    A=nzv8(2); A=add8(A,read8(0x01B5),0); // D1E5/D1E7
    compare8(A,read8(0x48A5)); if(!(C||Z)) A=nzv8(read8(0x48A5)); // D1EA..D1EF
    store8_nzv(0x01B5,A); // D1F2
L_D1F5:
    PC=pull16(); transfer(PC); // D1F5
}

/* Exact reviewed PC/byte anchors:
 * D14E  B6 40 0D  LDAA
 * D151  85 02  BITA
 * D153  26 07  BNE
 * D155  4F  CLRA
 * D156  B7 01 B9  STAA
 * D159  7E D1 F5  JMP
 * D15C  CE 30 00  LDX
 * D15F  0F  SEI
 * D160  86 03  LDAA
 * D162  1D 08 38  BCLR
 * D165  48  ASLA
 * D166  48  ASLA
 * D167  48  ASLA
 * D168  AA 08  ORAA
 * D16A  A7 08  STAA
 * D16C  86 01  LDAA
 * D16E  15 1A 02  BCLR
 * D171  B7 30 30  STAA
 * D174  C6 0C  LDAB
 * D176  1E 30 80 09  BRSET
 * D17A  5A  DECB
 * D17B  26 F9  BNE
 * D17D  14 3A 01  BSET
 * D180  14 1A 02  BSET
 * D183  0E  CLI
 * D184  A6 34  LDAA
 * D186  B7 01 B4  STAA
 * D189  B1 01 B5  CMPA
 * D18C  24 15  BCC
 * D18E  FE 01 B5  LDX
 * D191  F6 48 A7  LDAB
 * D194  BD F4 59  JSR
 * D197  B1 48 A6  CMPA
 * D19A  24 04  BCC
 * D19C  B6 48 A6  LDAA
 * D19F  5F  CLRB
 * D1A0  FD 01 B5  STD
 * D1A3  B6 01 B4  LDAA
 * D1A6  C6 80  LDAB
 * D1A8  B3 01 B5  SUBD
 * D1AB  24 01  BCC
 * D1AD  4F  CLRA
 * D1AE  F6 48 A4  LDAB
 * D1B1  3D  MUL
 * D1B2  1A 83 3F C0  CPD
 * D1B6  23 03  BLS
 * D1B8  CC 3F C0  LDD
 * D1BB  05  ASLD
 * D1BC  05  ASLD
 * D1BD  FE 01 B7  LDX
 * D1C0  18 CE 48 A8  LDY
 * D1C4  BD F4 36  JSR
 * D1C7  FD 01 B7  STD
 * D1CA  C3 00 80  ADDD
 * D1CD  B7 01 B9  STAA
 * D1D0  81 80  CMPA
 * D1D2  23 05  BLS
 * D1D4  14 41 01  BSET
 * D1D7  20 1C  BRA
 * D1D9  7D 01 AE  TST
 * D1DC  26 17  BNE
 * D1DE  13 41 01 13  BRCLR
 * D1E2  15 41 01  BCLR
 * D1E5  86 02  LDAA
 * D1E7  BB 01 B5  ADDA
 * D1EA  B1 48 A5  CMPA
 * D1ED  23 03  BLS
 * D1EF  B6 48 A5  LDAA
 * D1F2  B7 01 B5  STAA
 * D1F5  39  RTS
 */
