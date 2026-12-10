/* BMHM $31 — $C8FD–$C969.
 * Qualify replacement and filter the raw coordinate. Publish transmission-hot and coolant-dependent cold weight with separate hysteresis.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_temperature_filter_C8FD() {
LC8FD: X=nzv16(0x5B00);
LC900: A=nzv8(read8(0x00B4));
LC902: if ((read8(u16(X+0x30)) & 0x40) == 0) goto LC90A;
LC906: if ((read8(0x001B) & 0x40) == 0x40) goto LC912;
LC90A: if ((read8(u16(X+0x30)) & 0x20) == 0) goto LC914;
LC90E: if ((read8(0x001B) & 0x20) == 0) goto LC914;
LC912: A=nzv8(read8(u16(X+0x6A)));
LC914: B=nzv8(0x80);
LC916: X=nzv16(read16(0x00B5));
LC918: Y=nzv16(0x5D0B);
LC91C: call_resident(0xF436,0xC91F);
LC91F: write16(0x00B5,nzv16(D));
LC921: B=nzv8(read8(0x6ABB));
LC924: if ((read8(0x0087) & 0x02) == 0x02) goto LC92B;
LC928: B=nzv8(read8(0x6ABA));
LC92B: write8(0x0087,nzv8(read8(0x0087) & 0xFD));
LC92E: sub8(A,B);
LC92F: if (C) goto LC934;
LC931: write8(0x0087,nzv8(read8(0x0087) | 0x02));
LC934: B=nzv8(read8(0x00A9));
LC937: sub8(B,read8(0x5D34));
LC93A: if (!C) goto LC93F;
LC93C: write8(0x0087,nzv8(read8(0x0087) | 0x01));
LC93F: sub8(B,read8(0x5D35));
LC942: if (C || Z) goto LC947;
LC944: write8(0x0087,nzv8(read8(0x0087) & 0xFE));
LC947: A=clear8();
LC948: sub8(B,read8(0x5D36));
LC94B: if (!C && !Z) goto LC950;
LC94D: A=nzv8(~A); C=1;
LC94E: goto LC967;
LC950: sub8(B,read8(0x5D37));
LC953: if (!C) goto LC967;
LC955: A=nzv8(read8(0x5D37));
LC958: A=sub8(A,read8(0x5D36));
LC95B: B=clear8();
LC95C: swap(D,X);
LC95D: A=nzv8(read8(0x00A9));
LC960: A=sub8(A,read8(0x5D36));
LC963: B=clear8();
LC964: fdiv();
LC965: swap(D,X);
LC966: A=nzv8(~A); C=1;
LC967: write8(0x00AB,nzv8(A));
LC969: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C8FD  CE 5B 00  LDX
 * C900  96 B4  LDAA
 * C902  1F 30 40 04  BRCLR
 * C906  12 1B 40 08  BRSET
 * C90A  1F 30 20 06  BRCLR
 * C90E  13 1B 20 02  BRCLR
 * C912  A6 6A  LDAA
 * C914  C6 80  LDAB
 * C916  DE B5  LDX
 * C918  18 CE 5D 0B  LDY
 * C91C  BD F4 36  JSR
 * C91F  DD B5  STD
 * C921  F6 6A BB  LDAB
 * C924  12 87 02 03  BRSET
 * C928  F6 6A BA  LDAB
 * C92B  15 87 02  BCLR
 * C92E  11  CBA
 * C92F  25 03  BCS
 * C931  14 87 02  BSET
 * C934  F6 00 A9  LDAB
 * C937  F1 5D 34  CMPB
 * C93A  24 03  BCC
 * C93C  14 87 01  BSET
 * C93F  F1 5D 35  CMPB
 * C942  23 03  BLS
 * C944  15 87 01  BCLR
 * C947  4F  CLRA
 * C948  F1 5D 36  CMPB
 * C94B  22 03  BHI
 * C94D  43  COMA
 * C94E  20 17  BRA
 * C950  F1 5D 37  CMPB
 * C953  24 12  BCC
 * C955  B6 5D 37  LDAA
 * C958  B0 5D 36  SUBA
 * C95B  5F  CLRB
 * C95C  8F  XGDX
 * C95D  B6 00 A9  LDAA
 * C960  B0 5D 36  SUBA
 * C963  5F  CLRB
 * C964  03  FDIV
 * C965  8F  XGDX
 * C966  43  COMA
 * C967  97 AB  STAA
 * C969  39  RTS
 */
