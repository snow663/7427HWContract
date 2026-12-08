/* BMHM $31 — 78D9..793C;40 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/toc4_irq.c
 * Finding: Legacy shared output_timer_irq agrees under stable owner binding. Restore literal X/A/B/D/CCR operations, flag-gated shared reservoir reads, separate ADDD and ASLD saturation, wrapping timer offset, conditional deadline reload and actual RTI. PORTA-clear path leaves TMSK1 and reservoir untouched. No invented calls or interrupt unmasking.
 * Open scope: Native entry/RTI ABI, ordered physical bus and device timing, interrupt admission histories, joined producer/consumer execution and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * rti_restore_frame is literal RTI (CCR,B,A,X,Y,PC; X-mask restriction).
 * asld: D left one, N/Z from result, C from old bit15, V=N xor C.
 * lsrb: B right one, C from old bit0, N=0, Z from result, V=N xor C.
 * Not a compilable firmware translation.
 */
machine_state oc4_irq_78D9() {
    X=nzv16(0x3000); A=nzv8(0x10); // 78D9/78DC
    write8(X+0x23,nzv8(A)); // 78DE W1C; no read
    if ((read8(X)&0x10)==0) goto armed; // 78E0
    write8(X+0x22,nzv8(read8(X+0x22)&0xEF)); // 78E4
    write8(X+0x20,nzv8(read8(X+0x20)&0xFB)); // 78E7
    if ((read8(0x0046)&1)==0) goto base_only; // 78EA
    D=nzv16(read16(0x0250)); // 78EE
    D=add16(D,read16(0x023A)); // 78F1
    if (C) goto combined_saturate; // 78F4
    D=asld(D); if (!C) goto combined_offset; // 78F6/78F7
combined_saturate:
    D=nzv16(0xFFFF); // 78F9
combined_offset:
    D=add16(D,read16(X+0x1C)); // 78FC modulo 65536
    write16(0x0827,nzv16(D)); // 78FE
    A=clear8(); B=clear8(); // 7901/7902
    write16(0x023A,nzv16(D)); // 7903
    write8(0x0046,nzv8(read8(0x0046)&0xFE)); // 7906
    goto extended; // 7909
base_only:
    D=nzv16(read16(0x0250)); D=asld(D); // 790B/790E
    if (C) D=nzv16(0xFFFF); // 790F/7911
    D=add16(D,read16(X+0x1C)); // 7914
    write16(0x0827,nzv16(D)); // 7916
extended:
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 7919/791B
    (void)sub16(D,read16(0x0827)); // 791E CPD
    if (!N) goto publish; // 7922 BPL, not N xor V
    D=nzv16(read16(0x0827)); goto publish; // 7924/7927
armed:
    write8(X+0x20,nzv8(read8(X+0x20)|0x04)); // 7929
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 792C/792E
    (void)sub16(D,read16(0x0823)); // 7931 CPD
    if (N) D=nzv16(read16(0x0823)); // 7935/7937
publish:
    write16(X+0x1C,nzv16(D)); // 793A
    rti_restore_frame(); // 793C
}

/* Exact reviewed PC/byte anchors:
 * 78D9  CE 30 00  LDX
 * 78DC  86 10  LDAA
 * 78DE  A7 23  STAA
 * 78E0  1F 00 10 45  BRCLR
 * 78E4  1D 22 10  BCLR
 * 78E7  1D 20 04  BCLR
 * 78EA  13 46 01 1D  BRCLR
 * 78EE  FC 02 50  LDD
 * 78F1  F3 02 3A  ADDD
 * 78F4  25 03  BCS
 * 78F6  05  ASLD
 * 78F7  24 03  BCC
 * 78F9  CC FF FF  LDD
 * 78FC  E3 1C  ADDD
 * 78FE  FD 08 27  STD
 * 7901  4F  CLRA
 * 7902  5F  CLRB
 * 7903  FD 02 3A  STD
 * 7906  15 46 01  BCLR
 * 7909  20 0E  BRA
 * 790B  FC 02 50  LDD
 * 790E  05  ASLD
 * 790F  24 03  BCC
 * 7911  CC FF FF  LDD
 * 7914  E3 1C  ADDD
 * 7916  FD 08 27  STD
 * 7919  EC 0E  LDD
 * 791B  C3 00 02  ADDD
 * 791E  1A B3 08 27  CPD
 * 7922  2A 16  BPL
 * 7924  FC 08 27  LDD
 * 7927  20 11  BRA
 * 7929  1C 20 04  BSET
 * 792C  EC 0E  LDD
 * 792E  C3 00 02  ADDD
 * 7931  1A B3 08 23  CPD
 * 7935  2A 03  BPL
 * 7937  FC 08 23  LDD
 * 793A  ED 1C  STD
 * 793C  3B  RTI
 */
