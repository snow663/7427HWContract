/* BMHM $31 — $84F5–$8529.
 * Record unadjusted pulse before testing zero, then apply the wrapped offset
 * and unsigned limit. Select the injector word or period-derived delay on
 * the existing frame and continue to the scheduled tail.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state fuel_publication_84F5() {
L84F5: write16(0x024C,nzv16(D));
L84F8: if (Z) goto L8508;
L84FA: B=add8(B,read8(0x0256));
L84FD: A=add8(A,0x00,C);
L84FF: sub16(D,0x7FFF);
L8503: if (C) goto L8508;
L8505: D=nzv16(0x7FFF);
L8508: write16(0x0250,nzv16(D));
L850B: X=nzv16(0x400B);
L850E: if (read8(X) & 0x01) goto L8517;
L8512: write16(0x3FCE,nzv16(D));
L8515: transfer(0x852C);
L8517: A=nzv8(read8(0x4973));
L851A: X=nzv16(0x005F);
L851D: call_resident(0xF550,0x8520);
L8520: D=asld(D);
L8521: if (C) goto L8526;
L8523: D=asld(D);
L8524: if (!C) goto L8529;
L8526: D=nzv16(0xFFFF);
L8529: write16(0x081F,nzv16(D));
    transfer(0x852C); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 84F5  FD 02 4C  STD
 * 84F8  27 0E  BEQ
 * 84FA  FB 02 56  ADDB
 * 84FD  89 00  ADCA
 * 84FF  1A 83 7F FF  CPD
 * 8503  25 03  BCS
 * 8505  CC 7F FF  LDD
 * 8508  FD 02 50  STD
 * 850B  CE 40 0B  LDX
 * 850E  1E 00 01 05  BRSET
 * 8512  FD 3F CE  STD
 * 8515  20 15  BRA
 * 8517  B6 49 73  LDAA
 * 851A  CE 00 5F  LDX
 * 851D  BD F5 50  JSR
 * 8520  05  ASLD
 * 8521  25 03  BCS
 * 8523  05  ASLD
 * 8524  24 03  BCC
 * 8526  CC FF FF  LDD
 * 8529  FD 08 1F  STD
 */
