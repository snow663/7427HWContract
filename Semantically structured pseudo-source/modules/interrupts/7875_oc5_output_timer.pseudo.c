/* BMHM $31 — 7875..78D8;40 rooted starts
 * Admission: scoped_verified (static ROM and legacy source review).
 * Legacy context: pseudo-source/src/interrupts/toc5_irq.c
 * Finding: Legacy shared output_timer_irq agrees under stable owner binding. Restore literal X/A/B/D/CCR operations, flag-gated shared reservoir reads, separate ADDD and ASLD saturation, wrapping timer offset, conditional deadline reload and actual RTI. PORTA-clear path leaves TMSK1 and reservoir untouched. No invented calls or interrupt unmasking.
 * Open scope: Native entry/RTI ABI, ordered physical bus and device timing, interrupt admission histories, joined producer/consumer execution and independent fidelity certificate remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * rti_restore_frame is literal RTI (CCR,B,A,X,Y,PC; X-mask restriction).
 * asld: D left one, N/Z from result, C from old bit15, V=N xor C.
 * lsrb: B right one, C from old bit0, N=0, Z from result, V=N xor C.
 * Not a compilable firmware translation.
 */
machine_state oc5_irq_7875() {
    X=nzv16(0x3000); A=nzv8(0x08); // 7875/7878
    write8(X+0x23,nzv8(A)); // 787A W1C; no read
    if ((read8(X)&0x08)==0) goto armed; // 787C
    write8(X+0x22,nzv8(read8(X+0x22)&0xF7)); // 7880
    write8(X+0x20,nzv8(read8(X+0x20)&0xFE)); // 7883
    if ((read8(0x0046)&1)==0) goto base_only; // 7886
    D=nzv16(read16(0x0250)); // 788A
    D=add16(D,read16(0x023A)); // 788D
    if (C) goto combined_saturate; // 7890
    D=asld(D); if (!C) goto combined_offset; // 7892/7893
combined_saturate:
    D=nzv16(0xFFFF); // 7895
combined_offset:
    D=add16(D,read16(X+0x1E)); // 7898 modulo 65536
    write16(0x0825,nzv16(D)); // 789A
    A=clear8(); B=clear8(); // 789D/789E
    write16(0x023A,nzv16(D)); // 789F
    write8(0x0046,nzv8(read8(0x0046)&0xFE)); // 78A2
    goto extended; // 78A5
base_only:
    D=nzv16(read16(0x0250)); D=asld(D); // 78A7/78AA
    if (C) D=nzv16(0xFFFF); // 78AB/78AD
    D=add16(D,read16(X+0x1E)); // 78B0
    write16(0x0825,nzv16(D)); // 78B2
extended:
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 78B5/78B7
    (void)sub16(D,read16(0x0825)); // 78BA CPD
    if (!N) goto publish; // 78BE BPL, not N xor V
    D=nzv16(read16(0x0825)); goto publish; // 78C0/78C3
armed:
    write8(X+0x20,nzv8(read8(X+0x20)|0x01)); // 78C5
    D=nzv16(read16(X+0x0E)); D=add16(D,2); // 78C8/78CA
    (void)sub16(D,read16(0x0821)); // 78CD CPD
    if (N) D=nzv16(read16(0x0821)); // 78D1/78D3
publish:
    write16(X+0x1E,nzv16(D)); // 78D6
    rti_restore_frame(); // 78D8
}

/* Exact reviewed PC/byte anchors:
 * 7875  CE 30 00  LDX
 * 7878  86 08  LDAA
 * 787A  A7 23  STAA
 * 787C  1F 00 08 45  BRCLR
 * 7880  1D 22 08  BCLR
 * 7883  1D 20 01  BCLR
 * 7886  13 46 01 1D  BRCLR
 * 788A  FC 02 50  LDD
 * 788D  F3 02 3A  ADDD
 * 7890  25 03  BCS
 * 7892  05  ASLD
 * 7893  24 03  BCC
 * 7895  CC FF FF  LDD
 * 7898  E3 1E  ADDD
 * 789A  FD 08 25  STD
 * 789D  4F  CLRA
 * 789E  5F  CLRB
 * 789F  FD 02 3A  STD
 * 78A2  15 46 01  BCLR
 * 78A5  20 0E  BRA
 * 78A7  FC 02 50  LDD
 * 78AA  05  ASLD
 * 78AB  24 03  BCC
 * 78AD  CC FF FF  LDD
 * 78B0  E3 1E  ADDD
 * 78B2  FD 08 25  STD
 * 78B5  EC 0E  LDD
 * 78B7  C3 00 02  ADDD
 * 78BA  1A B3 08 25  CPD
 * 78BE  2A 16  BPL
 * 78C0  FC 08 25  LDD
 * 78C3  20 11  BRA
 * 78C5  1C 20 01  BSET
 * 78C8  EC 0E  LDD
 * 78CA  C3 00 02  ADDD
 * 78CD  1A B3 08 21  CPD
 * 78D1  2A 03  BPL
 * 78D3  FC 08 21  LDD
 * 78D6  ED 1E  STD
 * 78D8  3B  RTI
 */
