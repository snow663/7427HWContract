/* BMHM $31 — CA6B..CB11;72 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/spark/spark_auxiliary.c;pseudo-source/src/spark/spark_mat.c;pseudo-source/src/spark/spark_pe.c;pseudo-source/src/spark/knock_gains.c
 * Finding: Legacy scalar matches stable inputs. MAT disabled/cold leaves prior sign bit unchanged while storing zero magnitude; sign uses wrapped subtraction N, not widened signed comparison. PE spark is zero unless strict coolant threshold, no fault and PE flag; knock gains always run, with distinct RPM rereads and a conditional vacuum read. Shared CB14 RTS belongs to C9F7 module; no host status short circuit.
 * Open scope: physical temperature and load units, alias producers, live F4DE/F4BD stack and bus replay, interrupt and scheduler histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state spark_auxiliary_CA6B()
{
    A=clear8(); X=nzv16(0x400B); // CA6B/CA6C
    if(!(read8(X)&0x40)) goto L_CAB1; // CA6F
    A=nzv8(read8(0x022F)); compare8(A,0xC0); // CA73/CA76
    if(!C) A=nzv8(0xC0); // CA78..CA7C
    else {
        compare8(A,0x50); // CA7E
        if(C) { A=clear8(); goto L_CAB1; } // CA80..CA83
    }
    X=nzv16(0x4439); B=nzv8(read8(X)); // CA85/CA88
    if(!Z) { // CA8A
        B=nzv8(read8(0x0062)); compare8(B,0xB0);
        if(!(C||Z)) B=nzv8(0xB0); // CA8C..CA94
    } else {
        B=nzv8(read8(0x01C9)); B=sub8(B,0x50);
        if(C) B=nzv8(0); // CA96..CA9D
    }
    X=inc16_z(X); call_resident(0xF4DE,0xCAA3); // CA9F/CAA0
    A=sub8(A,read8(0x413F)); // CAA3
    if(N) { // CAA6
        write8(0x0041,nzv8(read8(0x0041)|0x02)); A=neg8(A); // CAAD/CAB0
    } else {
        write8(0x0041,nzv8(read8(0x0041)&0xFD)); // CAA8; CAAB BRA
    }
L_CAB1:
    store8_nzv(0x01FA,A); // CAB1
L_CAB4:
    A=clear8(); B=nzv8(read8(0x0006)); compare8(B,read8(0x45DA)); // CAB4..CAB7
    if(C||Z) goto L_CAD2; // CABA
    if(read8(0x0019)&0x10) goto L_CAD2; // CABC
    if(!(read8(0x003D)&0x20)) goto L_CAD2; // CAC0
    X=nzv16(0x44BF); A=nzv8(read8(0x0062));
    call_resident(0xF4C1,0xCACC); B=nzv8(read8(0x0278));
    D=u16(A*B); C=bit(D,7); A=add8(A,0,C); // CAC4..CAD0
L_CAD2:
    store8_nzv(0x01FC,A);
L_CAD5:
    A=nzv8(read8(0x0062)); A=lsr8(A); X=nzv16(0x45BE);
    call_resident(0xF4C1,0xCADE); store8_nzv(0x0841,A); // CAD5..CADE
    X=nzv16(0x4594); A=nzv8(read8(0x0062));
    call_resident(0xF4C1,0xCAE9); store8_nzv(0x0843,A); // CAE1..CAE9
    if(read8(0x003D)&0x20) { // CAEC
        X=nzv16(0x4585); A=nzv8(read8(0x0062)); A=lsr8(A);
        B=nzv8(0x10); call_resident(0xF4BD,0xCAFB); // CAF0..CAF8
        // CAFB BRA CB11
    } else {
        A=nzv8(0xFF); B=nzv8(read8(0x006F)); (void)nzv8(B&0x48); // CAFD..CB01
        if(Z) A=nzv8(read8(0x01C9)); // CB03/CB05
        A=lsr8(A); B=nzv8(0x20); X=nzv16(0x458D);
        call_resident(0xF4BD,0xCB11); // CB08..CB0E
    }
    store8_nzv(0x0844,A); // CB11
    transfer(0xCB14); // fall-through to shared RTS owned by C9F7
}

/* Exact reviewed PC/byte anchors:
 * CA6B  4F  CLRA
 * CA6C  CE 40 0B  LDX
 * CA6F  1F 00 40 3E  BRCLR
 * CA73  B6 02 2F  LDAA
 * CA76  81 C0  CMPA
 * CA78  25 04  BCS
 * CA7A  86 C0  LDAA
 * CA7C  20 07  BRA
 * CA7E  81 50  CMPA
 * CA80  24 03  BCC
 * CA82  4F  CLRA
 * CA83  20 2C  BRA
 * CA85  CE 44 39  LDX
 * CA88  E6 00  LDAB
 * CA8A  27 0A  BEQ
 * CA8C  D6 62  LDAB
 * CA8E  C1 B0  CMPB
 * CA90  23 0D  BLS
 * CA92  C6 B0  LDAB
 * CA94  20 09  BRA
 * CA96  F6 01 C9  LDAB
 * CA99  C0 50  SUBB
 * CA9B  24 02  BCC
 * CA9D  C6 00  LDAB
 * CA9F  08  INX
 * CAA0  BD F4 DE  JSR
 * CAA3  B0 41 3F  SUBA
 * CAA6  2B 05  BMI
 * CAA8  15 41 02  BCLR
 * CAAB  20 04  BRA
 * CAAD  14 41 02  BSET
 * CAB0  40  NEGA
 * CAB1  B7 01 FA  STAA
 * CAB4  4F  CLRA
 * CAB5  D6 06  LDAB
 * CAB7  F1 45 DA  CMPB
 * CABA  23 16  BLS
 * CABC  12 19 10 12  BRSET
 * CAC0  13 3D 20 0E  BRCLR
 * CAC4  CE 44 BF  LDX
 * CAC7  96 62  LDAA
 * CAC9  BD F4 C1  JSR
 * CACC  F6 02 78  LDAB
 * CACF  3D  MUL
 * CAD0  89 00  ADCA
 * CAD2  B7 01 FC  STAA
 * CAD5  96 62  LDAA
 * CAD7  44  LSRA
 * CAD8  CE 45 BE  LDX
 * CADB  BD F4 C1  JSR
 * CADE  B7 08 41  STAA
 * CAE1  CE 45 94  LDX
 * CAE4  96 62  LDAA
 * CAE6  BD F4 C1  JSR
 * CAE9  B7 08 43  STAA
 * CAEC  13 3D 20 0D  BRCLR
 * CAF0  CE 45 85  LDX
 * CAF3  96 62  LDAA
 * CAF5  44  LSRA
 * CAF6  C6 10  LDAB
 * CAF8  BD F4 BD  JSR
 * CAFB  20 14  BRA
 * CAFD  86 FF  LDAA
 * CAFF  D6 6F  LDAB
 * CB01  C5 48  BITB
 * CB03  26 03  BNE
 * CB05  B6 01 C9  LDAA
 * CB08  44  LSRA
 * CB09  C6 20  LDAB
 * CB0B  CE 45 8D  LDX
 * CB0E  BD F4 BD  JSR
 * CB11  B7 08 44  STAA
 */
