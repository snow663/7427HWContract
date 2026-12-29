/* BMHM $31 — $8476–$84B9.
 * Compare the wrapped total, debit the packet before SEI, and use the
 * actual $8548 continuation. No emission occurs at minimum equality.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state async_packet_8476() {
L8476: D=nzv16(read16(0x0259));
L8479: D=add16(D,read16(0x023A));
L847C: sub16(D,read16(0x4932));
L8480: if (!C && !Z) goto L8493;
L8482: sub16(D,read16(0x4934));
L8486: if (C || Z) goto L84B6;
L8488: X=nzv16(0x0000);
L848B: write16(0x023A,nzv16(X));
L848E: write16(0x0259,nzv16(X));
L8491: goto L84A9;
L8493: D=nzv16(read16(0x0259));
L8496: D=sub16(D,read16(0x4932));
L8499: if (!C) goto L84A3;
L849B: D=add16(D,read16(0x023A));
L849E: write16(0x023A,nzv16(D));
L84A1: A=clear8();
L84A2: B=clear8();
L84A3: write16(0x0259,nzv16(D));
L84A6: D=nzv16(read16(0x4932));
L84A9: I=1;
L84AA: call_resident(0x8548,0x84AD);
L84AD: cli_with_admission_rule();
L84AE: write8(0x003D,nzv8(read8(0x003D) | 0x80));
L84B1: write8(0x0046,nzv8(read8(0x0046) & 0xFE));
L84B4: transfer(0x84BC);
L84B6: write8(0x0046,nzv8(read8(0x0046) | 0x01));
L84B9: write8(0x003D,nzv8(read8(0x003D) & 0x7F));
    transfer(0x84BC); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8476  FC 02 59  LDD
 * 8479  F3 02 3A  ADDD
 * 847C  1A B3 49 32  CPD
 * 8480  22 11  BHI
 * 8482  1A B3 49 34  CPD
 * 8486  23 2E  BLS
 * 8488  CE 00 00  LDX
 * 848B  FF 02 3A  STX
 * 848E  FF 02 59  STX
 * 8491  20 16  BRA
 * 8493  FC 02 59  LDD
 * 8496  B3 49 32  SUBD
 * 8499  24 08  BCC
 * 849B  F3 02 3A  ADDD
 * 849E  FD 02 3A  STD
 * 84A1  4F  CLRA
 * 84A2  5F  CLRB
 * 84A3  FD 02 59  STD
 * 84A6  FC 49 32  LDD
 * 84A9  0F  SEI
 * 84AA  BD 85 48  JSR
 * 84AD  0E  CLI
 * 84AE  14 3D 80  BSET
 * 84B1  15 46 01  BCLR
 * 84B4  20 06  BRA
 * 84B6  14 46 01  BSET
 * 84B9  15 3D 80  BCLR
 */
