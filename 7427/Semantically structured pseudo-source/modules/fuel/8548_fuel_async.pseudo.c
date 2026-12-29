/* BMHM $31 — 8548..858A;29 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/fuel/fuel_async.c
 * Finding: Short-packet shaping uses original D on stack, offset lookup and subtraction clamp; additive offset always applied even to zero. Three real JSR F3ED/RTS pairs surround the literal packet/control sequence, omitted by legacy host driver. One control word read, same sample reused, no invented second read or IRQ unmask.
 * Open scope: Physical output acceptance and timing, complete interrupt histories, stack and live alias replay, independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * LSRD: N=0, Z=result zero, C=old bit0, V=N xor C; ASLD sets NZVC.
 * INC/DEC update NZV only. XGDX does not change flags.
 * Not compilable firmware.
 */
machine_state fuel_async_8548() {
    X=nzv16(0x400E); // 8548
    if (!(read8(X)&0x10)) goto additive; // 854B
    (void)sub16(D,0x0100); if (!C) goto additive; // 854F/8553
    push8(B); push8(A); // 8555/8556
    A=nzv8(B); B=nzv8(0x20); X=nzv16(0x4979); // 8557..855A
    call_resident(0xF4BD,0x8560); // 855D
    B=nzv8(A); X=pull16(); X=u16(X+B); // 8560..8562
    swap(D,X); // 8563 XGDX, flags unchanged
    D=sub16(D,read16(0x4971)); if (C) D=nzv16(0); // 8564..8569
additive:
    B=add8(B,read8(0x0256),0); A=add8(A,0,C); // 856C/856F
    write16(0x3FF2,nzv16(D)); // 8571
    call_resident(0xF3ED,0x8577); // 8574
    D=nzv16(read16(0x3FFC)); A=nzv8(A&0xFB); // 8577/857A
    call_resident(0xF3ED,0x857F); // 857C
    write16(0x3FFC,nzv16(D)); A=nzv8(A|4); // 857F/8582
    call_resident(0xF3ED,0x8587); // 8584
    write16(0x3FFC,nzv16(D)); // 8587
    PC=pull16(); transfer(PC); // 858A
}

/* Exact reviewed PC/byte anchors:
 * 8548  CE 40 0E  LDX
 * 854B  1F 00 10 1D  BRCLR
 * 854F  1A 83 01 00  CPD
 * 8553  24 17  BCC
 * 8555  37  PSHB
 * 8556  36  PSHA
 * 8557  17  TBA
 * 8558  C6 20  LDAB
 * 855A  CE 49 79  LDX
 * 855D  BD F4 BD  JSR
 * 8560  16  TAB
 * 8561  38  PULX
 * 8562  3A  ABX
 * 8563  8F  XGDX
 * 8564  B3 49 71  SUBD
 * 8567  24 03  BCC
 * 8569  CC 00 00  LDD
 * 856C  FB 02 56  ADDB
 * 856F  89 00  ADCA
 * 8571  FD 3F F2  STD
 * 8574  BD F3 ED  JSR
 * 8577  FC 3F FC  LDD
 * 857A  84 FB  ANDA
 * 857C  BD F3 ED  JSR
 * 857F  FD 3F FC  STD
 * 8582  8A 04  ORAA
 * 8584  BD F3 ED  JSR
 * 8587  FD 3F FC  STD
 * 858A  39  RTS
 */
