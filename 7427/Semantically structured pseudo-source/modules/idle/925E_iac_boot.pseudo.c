/* BMHM $31 — 925E..92A3;28 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_boot.c
 * Finding: Legacy boot orchestration agrees for stable owner bindings. Two shifts wrap the 4EF2 seed into 0885; 0046.6 gates lost-memory seed. 0004.3 selects step-disable versus restore. Kicker enable requires ROM 4E8F.2 and BARO <= limit or coolant strictly below limit. Final 9240 call sets 004C.4 through X=004C, not an inline host update. Preserve call continuations and fresh reads.
 * Open scope: callee bodies 92A4/92F1/93C5/920E/9240, RAM ownership, IAC electrical and IRQ histories
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md and environment_operations.md.
 * Not a compilable firmware translation.
 */
machine_state iac_boot_925E()
{
    A=nzv8(read8(0x4EF2)); A=asl8(A); A=asl8(A);
    store8_nzv(0x0885,A); // 925E..9263
    if(read8(0x0046)&0x40) { // 9266
        A=nzv8(read8(0x4EB0)); store8_nzv(0x0007,A);
        call_resident(0x92A4,0x9272); // 926A..926F
    }
    if(read8(0x0004)&0x08) call_resident(0x93C5,0x927E); // 9272/927B
    else { call_resident(0x92F1,0x9279); } // 9276; 9279 BRA
    A=nzv8(read8(0x4E8F)); (void)nzv8(A&4); // 927E/9281
    if(!Z) { // 9283
        A=nzv8(read8(0x02F4)); compare8(A,read8(0x50CE));
        if(C||Z) goto L_9294; // 9285..928B
        A=nzv8(read8(0x0006)); compare8(A,read8(0x50C7));
        if(!C) { call_resident(0x920E,0x929C); goto L_929C; } // 928D..9292; 9299
L_9294:
        write8(0x0037,nzv8(read8(0x0037)|4)); // 9294; 9297 BRA
    }
L_929C:
    A=nzv8(read8(0x0007)); store8_nzv(0x0008,A);
    call_resident(0x9240,0x92A3); // 929C..92A0
    PC=pull16(); transfer(PC); // 92A3
}

/* Exact reviewed PC/byte anchors:
 * 925E  B6 4E F2  LDAA
 * 9261  48  ASLA
 * 9262  48  ASLA
 * 9263  B7 08 85  STAA
 * 9266  13 46 40 08  BRCLR
 * 926A  B6 4E B0  LDAA
 * 926D  97 07  STAA
 * 926F  BD 92 A4  JSR
 * 9272  12 04 08 05  BRSET
 * 9276  BD 92 F1  JSR
 * 9279  20 03  BRA
 * 927B  BD 93 C5  JSR
 * 927E  B6 4E 8F  LDAA
 * 9281  85 04  BITA
 * 9283  27 17  BEQ
 * 9285  B6 02 F4  LDAA
 * 9288  B1 50 CE  CMPA
 * 928B  23 07  BLS
 * 928D  96 06  LDAA
 * 928F  B1 50 C7  CMPA
 * 9292  24 05  BCC
 * 9294  14 37 04  BSET
 * 9297  20 03  BRA
 * 9299  BD 92 0E  JSR
 * 929C  96 07  LDAA
 * 929E  97 08  STAA
 * 92A0  BD 92 40  JSR
 * 92A3  39  RTS
 */
