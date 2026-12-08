/* BMHM $31 — 7696..7763;76 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/fuel/reference_run.c
 * Finding: Split latch 0053.6, packet-updated 0051.0 and bank latch 0051.7 remain distinct. Explicit wrap increment and reread of split counter 0829, separate 082A clear, threshold reads on different paths and calibration rereads via live Y. Actual calls alternate through 773B/7754 with live bank-latch check; no abstract loop counter.
 * Open scope: Joined persistent state and live alias replay, actual interrupt entry/return histories, physical device acceptance and independent full review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * ASLA/ASLD set N/Z/C and V=N xor C; memory INC sets NZV, preserves C.
 * BITA is nzv8(A&operand) without changing A; RTI restores the real frame.
 * Not compilable firmware.
 */
machine_state reference_run_7696() {
    A=nzv8(read8(0x400C)); (void)nzv8(A&8); // 7696/7699 BITA
    if (Z) goto common_jump;
    if (read8(0x0019)&0x40) goto common_jump;
    if (read8(0x0051)&1) goto new_packet; // 769B..76A1
    if (!(read8(0x0053)&0x40)) goto dispatch;
    write8(0x0053,nzv8(read8(0x0053)&0xBF)); // 76A5/76A9
    D=nzv16(read16(0x0254)); D=asld(D);
    if (C) D=nzv16(0xFFFF);
    write16(0x0254,nzv16(D)); goto sum; // 76AC..76B8
new_packet:
    write8(0x0829,inc8(read8(0x0829))); // 76BA
    A=nzv8(read8(0x0829)); (void)sub8(A,3);
    if (!C) goto third_or_later; // 76BD..76C2
    D=nzv16(read16(0x0254)); (void)sub16(D,read16(0x492A));
    if (C) goto dispatch; // 76C4..76CB
    A=nzv8(read8(0x0829)); (void)sub8(A,1);
    if (Z) write8(0x0053,nzv8(read8(0x0053)|0x40));
    goto reset_counts; // 76CD..76D7
common_jump:
    transfer(0x7765); // 76D9
third_or_later:
    X=nzv16(0x3000); A=nzv8(1); write8(X+0x23,nzv8(A));
    D=nzv16(read16(0x0254)); (void)sub16(D,read16(0x492A));
    if (!C) goto sufficient; // 76DC..76EA
    A=nzv8(read8(0x0829)); (void)sub8(A,4);
    if (!Z) transfer(0x7765);
    clear_memory8(0x0829); transfer(0x7765); // 76EC..76F6
sufficient:
    A=nzv8(read8(0x0829)); (void)sub8(A,4);
    if (Z) write8(0x0053,nzv8(read8(0x0053)|0x40)); // 76F8..76FF
sum:
    D=nzv16(read16(0x0254)); B=add8(B,read8(0x0256),0); A=add8(A,0,C);
    if (N) D=nzv16(0x7FFF);
    write16(0x0250,nzv16(D)); // 7702..770F
reset_counts:
    write8(0x0051,nzv8(read8(0x0051)&0xFE));
    A=clear8(); write8(0x082A,nzv8(A)); write8(0x0829,nzv8(A)); // 7712..7719
dispatch:
    Y=nzv16(0x400B);
    if (!(read8(Y)&0x20)) write8(0x0051,nzv8(read8(0x0051)|0x80)); // 771C..7725
    X=nzv16(0x3000);
    if (!(read8(X+0x23)&1)) goto guard; // 7728/772B
    A=nzv8(1); write8(X+0x23,nzv8(A)); clear_memory8(0x084E);
    if (read8(Y)&0x20) goto arm_a; // 772F..7736
arm_b:
    call_resident(0x77F7,0x773E);
    if (read8(0x0051)&0x80) transfer(0x7765);
    write8(0x0051,nzv8(read8(0x0051)|0x80));
    A=clear8(); B=clear8(); write16(0x081F,nzv16(D)); goto arm_a; // 773B..774A
guard:
    call_resident(0x785A,0x774F);
    if (read8(Y)&0x20) goto arm_b; // 774C/774F
arm_a:
    call_resident(0x77C7,0x7757);
    if (read8(0x0051)&0x80) transfer(0x7765);
    write8(0x0051,nzv8(read8(0x0051)|0x80));
    A=clear8(); B=clear8(); write16(0x081F,nzv16(D)); goto arm_b; // 7754..7763
}

/* Exact reviewed PC/byte anchors:
 * 7696  B6 40 0C  LDAA
 * 7699  85 08  BITA
 * 769B  27 3C  BEQ
 * 769D  12 19 40 38  BRSET
 * 76A1  12 51 01 15  BRSET
 * 76A5  13 53 40 73  BRCLR
 * 76A9  15 53 40  BCLR
 * 76AC  FC 02 54  LDD
 * 76AF  05  ASLD
 * 76B0  24 03  BCC
 * 76B2  CC FF FF  LDD
 * 76B5  FD 02 54  STD
 * 76B8  20 48  BRA
 * 76BA  7C 08 29  INC
 * 76BD  B6 08 29  LDAA
 * 76C0  81 03  CMPA
 * 76C2  24 18  BCC
 * 76C4  FC 02 54  LDD
 * 76C7  1A B3 49 2A  CPD
 * 76CB  25 4F  BCS
 * 76CD  B6 08 29  LDAA
 * 76D0  81 01  CMPA
 * 76D2  26 3E  BNE
 * 76D4  14 53 40  BSET
 * 76D7  20 39  BRA
 * 76D9  7E 77 65  JMP
 * 76DC  CE 30 00  LDX
 * 76DF  86 01  LDAA
 * 76E1  A7 23  STAA
 * 76E3  FC 02 54  LDD
 * 76E6  1A B3 49 2A  CPD
 * 76EA  24 0C  BCC
 * 76EC  B6 08 29  LDAA
 * 76EF  81 04  CMPA
 * 76F1  26 72  BNE
 * 76F3  7F 08 29  CLR
 * 76F6  20 6D  BRA
 * 76F8  B6 08 29  LDAA
 * 76FB  81 04  CMPA
 * 76FD  26 03  BNE
 * 76FF  14 53 40  BSET
 * 7702  FC 02 54  LDD
 * 7705  FB 02 56  ADDB
 * 7708  89 00  ADCA
 * 770A  2A 03  BPL
 * 770C  CC 7F FF  LDD
 * 770F  FD 02 50  STD
 * 7712  15 51 01  BCLR
 * 7715  4F  CLRA
 * 7716  B7 08 2A  STAA
 * 7719  B7 08 29  STAA
 * 771C  18 CE 40 0B  LDY
 * 7720  18 1E 00 20 03  BRSET
 * 7725  14 51 80  BSET
 * 7728  CE 30 00  LDX
 * 772B  1F 23 01 1D  BRCLR
 * 772F  86 01  LDAA
 * 7731  A7 23  STAA
 * 7733  7F 08 4E  CLR
 * 7736  18 1E 00 20 19  BRSET
 * 773B  BD 77 F7  JSR
 * 773E  12 51 80 23  BRSET
 * 7742  14 51 80  BSET
 * 7745  4F  CLRA
 * 7746  5F  CLRB
 * 7747  FD 08 1F  STD
 * 774A  20 08  BRA
 * 774C  BD 78 5A  JSR
 * 774F  18 1E 00 20 E7  BRSET
 * 7754  BD 77 C7  JSR
 * 7757  12 51 80 0A  BRSET
 * 775B  14 51 80  BSET
 * 775E  4F  CLRA
 * 775F  5F  CLRB
 * 7760  FD 08 1F  STD
 * 7763  20 D6  BRA
 */
