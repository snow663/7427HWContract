/* BMHM $31 — $84BC–$84F2.
 * Async bypass stores only raw pulse and clears the shaping flag.
 * Synchronous shaping joins the previously reviewed publisher at $84F5.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state synchronous_finalizer_84BC() {
L84BC: D=nzv16(read16(0x024E));
L84BF: if ((read8(0x003E) & 0x10) == 0) goto L84CB;
L84C3: write16(0x024C,nzv16(D));
L84C6: write8(0x003F,nzv8(read8(0x003F) & 0x7F));
L84C9: transfer(0x852C);
L84CB: if (Z) transfer(0x84F5);
L84CD: sub16(D,0x0100);
L84D1: if (!C) goto L84E6;
L84D3: A=nzv8(B);
L84D4: B=nzv8(0x20);
L84D6: X=nzv16(0x4979);
L84D9: call_resident(0xF4BD,0x84DC);
L84DC: B=nzv8(A);
L84DD: A=clear8();
L84DE: D=add16(D,read16(0x024E));
L84E1: D=sub16(D,read16(0x4971));
L84E4: if (C) goto L84EF;
L84E6: write8(0x003F,nzv8(read8(0x003F) & 0x7F));
L84E9: sub16(D,read16(0x496D));
L84ED: if (!C) transfer(0x84F5);
L84EF: write8(0x003F,nzv8(read8(0x003F) | 0x80));
L84F2: D=nzv16(read16(0x496F));
    transfer(0x84F5); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 84BC  FC 02 4E  LDD
 * 84BF  13 3E 10 08  BRCLR
 * 84C3  FD 02 4C  STD
 * 84C6  15 3F 80  BCLR
 * 84C9  20 61  BRA
 * 84CB  27 28  BEQ
 * 84CD  1A 83 01 00  CPD
 * 84D1  24 13  BCC
 * 84D3  17  TBA
 * 84D4  C6 20  LDAB
 * 84D6  CE 49 79  LDX
 * 84D9  BD F4 BD  JSR
 * 84DC  16  TAB
 * 84DD  4F  CLRA
 * 84DE  F3 02 4E  ADDD
 * 84E1  B3 49 71  SUBD
 * 84E4  25 09  BCS
 * 84E6  15 3F 80  BCLR
 * 84E9  1A B3 49 6D  CPD
 * 84ED  24 06  BCC
 * 84EF  14 3F 80  BSET
 * 84F2  FC 49 6F  LDD
 */
