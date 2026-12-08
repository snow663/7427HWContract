/* BMHM $31 — ABCB..AC4F;47 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_monitor.c
 * Finding: Initial qualification uses independent first-reference, fresh, already-qualified and lock flags. Original sample copied into X through stack before delta; high byte test and low threshold; good/bad histories separate. Qualified path preserves prior count/baseline when entering AC25 directly. F3ED real call precedes handoff store. Shared ACA0/ACA3 exits remain separate.
 * Open scope: Joined runtime histories of the new representation, all live alias/interrupt permutations, physical acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; COM sets NZ, V=0, C=1; SBCA subtracts operand+incoming C, sets NZVC.
 * compare leaves operand unchanged. FDIV follows existing machine-state contract.
 * Not compilable firmware.
 */
machine_state est_monitor_ABCB() {
    if (!(read8(0x0044)&8)) goto request; // ABCB
    if (!(read8(0x0050)&4)) transfer(0xACA3); // ABCF/AC10
    D=nzv16(read16(0x3FCA)); push8(B); push8(A); X=pull16(); // ABD3..ABD8
    Y=nzv16(0x5B03); // ABD9
    if (!(read8(Y)&0x20)) goto enable; // ABDD
    if (read8(0x004F)&0x40) goto handoff; // ABE2
    if (read8(0x0044)&0x80) goto fault; // ABE6
    D=sub16(D,read16(0x0205)); test8(A); // ABEA/ABED
    if (!Z) goto bad; // ABEE
    (void)sub8(B,read8(0x4E71)); if (!C&&!Z) goto bad; // ABF0/ABF3
    if (read8(0x0044)&0x40) goto enable; // ABF5
    write8(0x0044,nzv8(read8(0x0044)|0x40)); goto save; // ABF9/ABFC
bad:
    B=nzv8(read8(0x022C)); (void)sub8(B,read8(0x4E72)); // ABFE/AC01
    if (!C&&!Z) goto lock; // AC04
    B=inc8(B); write8(0x022C,nzv8(B)); // AC06/AC07
    write8(0x0044,nzv8(read8(0x0044)&0xBF)); // AC0A
save:
    write16(0x0205,nzv16(X)); transfer(0xACA3); // AC0D/AC10
lock:
    write8(0x0044,nzv8(read8(0x0044)|0x80)); // AC13
fault:
    write8(0x0019,nzv8(read8(0x0019)|0x20)); transfer(0xACA3); // AC16/AC19
enable:
    write8(0x004F,nzv8(read8(0x004F)|0x40)); clear_memory8(0x022C); // AC1C/AC1F
    write16(0x0205,nzv16(X)); // AC22
handoff:
    write8(0x0044,nzv8(read8(0x0044)&0xF7)); // AC25
    X=nzv16(read16(0x3FEC)); call_resident(0xF3ED,0xAC2E); write16(0x3FE4,nzv16(X)); // AC28..AC2E
request:
    write8(0x004B,nzv8(read8(0x004B)|0x10)); // AC31
    if ((read8(0x0004)&0x80)&&!(read8(0x0044)&4)) { // AC34/AC38
        write8(0x0019,nzv8(read8(0x0019)|0x20)); transfer(0xACA0); // AC3C/AC3F
    }
    if (!(read8(0x003B)&0x10)) transfer(0xACA3); // AC41
    A=nzv8(read8(0x0391)); (void)nzv8(A&8); // AC45/AC48
    if (Z) transfer(0xACA3); // AC4A
    write8(0x0044,nzv8(read8(0x0044)|4)); transfer(0xACA0); // AC4C/AC4F
}

/* Exact reviewed PC/byte anchors:
 * ABCB  13 44 08 62  BRCLR
 * ABCF  13 50 04 3D  BRCLR
 * ABD3  FC 3F CA  LDD
 * ABD6  37  PSHB
 * ABD7  36  PSHA
 * ABD8  38  PULX
 * ABD9  18 CE 5B 03  LDY
 * ABDD  18 1F 00 20 3A  BRCLR
 * ABE2  12 4F 40 3F  BRSET
 * ABE6  12 44 80 2C  BRSET
 * ABEA  B3 02 05  SUBD
 * ABED  4D  TSTA
 * ABEE  26 0E  BNE
 * ABF0  F1 4E 71  CMPB
 * ABF3  22 09  BHI
 * ABF5  12 44 40 23  BRSET
 * ABF9  14 44 40  BSET
 * ABFC  20 0F  BRA
 * ABFE  F6 02 2C  LDAB
 * AC01  F1 4E 72  CMPB
 * AC04  22 0D  BHI
 * AC06  5C  INCB
 * AC07  F7 02 2C  STAB
 * AC0A  15 44 40  BCLR
 * AC0D  FF 02 05  STX
 * AC10  7E AC A3  JMP
 * AC13  14 44 80  BSET
 * AC16  14 19 20  BSET
 * AC19  7E AC A3  JMP
 * AC1C  14 4F 40  BSET
 * AC1F  7F 02 2C  CLR
 * AC22  FF 02 05  STX
 * AC25  15 44 08  BCLR
 * AC28  FE 3F EC  LDX
 * AC2B  BD F3 ED  JSR
 * AC2E  FF 3F E4  STX
 * AC31  14 4B 10  BSET
 * AC34  13 04 80 09  BRCLR
 * AC38  12 44 04 05  BRSET
 * AC3C  14 19 20  BSET
 * AC3F  20 5F  BRA
 * AC41  13 3B 10 5E  BRCLR
 * AC45  B6 03 91  LDAA
 * AC48  85 08  BITA
 * AC4A  27 57  BEQ
 * AC4C  14 44 04  BSET
 * AC4F  20 4F  BRA
 */
