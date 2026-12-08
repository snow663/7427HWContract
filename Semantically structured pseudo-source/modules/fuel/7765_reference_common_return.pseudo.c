/* BMHM $31 — 7765..77C6;37 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/fuel/reference_common.c
 * Finding: Read 3FFA word once, ORAA live 0073 then clear 0073.6 before testing request; preserves distinction between saved A and cleared memory. F479 intermediate store then final STD006A. Extra guard 003F.4 independently gates two real JSRs, strict greater-than packet clear. Shared literal RTI at 77C6 owns all crank/run exits.
 * Open scope: Joined persistent state and live alias replay, actual interrupt entry/return histories, physical device acceptance and independent full review remain open
 * Notation: machine_state.md/startup_operations.md. transfer is nonreturning.
 * ASLA/ASLD set N/Z/C and V=N xor C; memory INC sets NZV, preserves C.
 * BITA is nzv8(A&operand) without changing A; RTI restores the real frame.
 * Not compilable firmware.
 */
machine_state reference_common_7765() {
    D=nzv16(read16(0x3FFA)); A=nzv8(A|read8(0x0073)); // 7765/7768
    write8(0x0073,nzv8(read8(0x0073)&0xBF)); // 776A
    (void)nzv8(A&0x40); if (Z) goto done; // 776D/776F
    B=nzv8(read8(0x0067)); (void)sub8(B,read8(0x4516));
    if (C) goto direct_load; // 7771..7776
    B=nzv8(read8(0x01D9)); (void)sub8(B,read8(0x48DA));
    if (!C&&!Z) goto direct_load; // 7778..777E
    D=nzv16(read16(0x0068)); X=nzv16(0x006A); Y=nzv16(0x4518);
    call_resident(0xF479,0x778C); goto publish_load; // 7780..778C
direct_load:
    D=nzv16(read16(0x0068)); // 778E
publish_load:
    write16(0x006A,nzv16(D)); // 7790
    A=nzv8(read8(0x400B)); (void)nzv8(A&1); if (Z) goto done; // 7792..7797
    A=nzv8(read8(0x400C)); (void)nzv8(A&8);
    if (Z) goto packet; // 7799..779E
    if (!(read8(0x0019)&0x40)) goto done; // 77A0
packet:
    if (!(read8(0x0051)&1)) goto arm; // 77A4
    if (!(read8(0x003F)&0x10)) goto first_guard; // 77A8
    D=nzv16(read16(0x0254)); (void)sub16(D,read16(0x492A));
    if (!C&&!Z) write8(0x0051,nzv8(read8(0x0051)&0xFE)); // 77AC..77B5
arm:
    write8(0x003F,nzv8(read8(0x003F)&0xEF)); // 77B8
    call_resident(0x77C7,0x77BE); call_resident(0x77F7,0x77C1); goto done; // 77BB..77C1
first_guard:
    write8(0x003F,nzv8(read8(0x003F)|0x10)); // 77C3
done:
    rti_restore_frame(); // 77C6
}

/* Exact reviewed PC/byte anchors:
 * 7765  FC 3F FA  LDD
 * 7768  9A 73  ORAA
 * 776A  15 73 40  BCLR
 * 776D  85 40  BITA
 * 776F  27 55  BEQ
 * 7771  D6 67  LDAB
 * 7773  F1 45 16  CMPB
 * 7776  25 16  BCS
 * 7778  F6 01 D9  LDAB
 * 777B  F1 48 DA  CMPB
 * 777E  22 0E  BHI
 * 7780  DC 68  LDD
 * 7782  CE 00 6A  LDX
 * 7785  18 CE 45 18  LDY
 * 7789  BD F4 79  JSR
 * 778C  20 02  BRA
 * 778E  DC 68  LDD
 * 7790  DD 6A  STD
 * 7792  B6 40 0B  LDAA
 * 7795  85 01  BITA
 * 7797  27 2D  BEQ
 * 7799  B6 40 0C  LDAA
 * 779C  85 08  BITA
 * 779E  27 04  BEQ
 * 77A0  13 19 40 22  BRCLR
 * 77A4  13 51 01 10  BRCLR
 * 77A8  13 3F 10 17  BRCLR
 * 77AC  FC 02 54  LDD
 * 77AF  1A B3 49 2A  CPD
 * 77B3  23 03  BLS
 * 77B5  15 51 01  BCLR
 * 77B8  15 3F 10  BCLR
 * 77BB  BD 77 C7  JSR
 * 77BE  BD 77 F7  JSR
 * 77C1  20 03  BRA
 * 77C3  14 3F 10  BSET
 * 77C6  3B  RTI
 */
