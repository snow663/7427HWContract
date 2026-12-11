/* BMHM $31 — $B91D–$B960.
 * Retain the existing correction for qualified active shifts or select the gear bank and publish the lookup and cell coordinate.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_adaptive_cell_B91D() {
LB91D: B=nzv8(read8(0x00D9));
LB91F: if ((read8(0x0083) & 0x02) == 0x02) goto LB92A;
LB923: if ((read8(0x0083) & 0x10) == 0) goto LB936;
LB927: B=inc8(B);
LB928: goto LB936;
LB92A: if ((read8(0x0083) & 0x01) == 0x01) goto LB936;
LB92E: A=nzv8(read8(0x0090));
LB930: A=nzv8(A | read8(0x0091));
LB932: A=nzv8(A | read8(0x0092));
LB934: if (Z) goto LB95D;
LB936: A=clear8();
LB937: B=dec8(B);
LB938: if (N) goto LB943;
LB93A: X=nzv16(0xBC65);
LB93D: B=asl8(B);
LB93E: X=u16(X+B);
LB93F: X=nzv16(read16(X));
LB941: if (!Z) goto LB948;
LB943: write8(0x0149,nzv8(A));
LB946: goto LB95A;
LB948: A=nzv8(read8(0x00B2));
LB94A: A=lsr8(A);
LB94B: A=lsr8(A);
LB94C: A=lsr8(A);
LB94D: A=lsr8(A);
LB94E: A=add8(A,0x00,C);
LB950: write8(0x0149,nzv8(A));
LB953: A=nzv8(read8(0x00B2));
LB955: call_resident(0xF4C1,0xB958);
LB958: A=sub8(A,0x80);
LB95A: write8(0x0148,nzv8(A));
LB95D: A=nzv8(read8(0x0148));
LB960: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B91D  D6 D9  LDAB
 * B91F  12 83 02 07  BRSET
 * B923  13 83 10 0F  BRCLR
 * B927  5C  INCB
 * B928  20 0C  BRA
 * B92A  12 83 01 08  BRSET
 * B92E  96 90  LDAA
 * B930  9A 91  ORAA
 * B932  9A 92  ORAA
 * B934  27 27  BEQ
 * B936  4F  CLRA
 * B937  5A  DECB
 * B938  2B 09  BMI
 * B93A  CE BC 65  LDX
 * B93D  58  ASLB
 * B93E  3A  ABX
 * B93F  EE 00  LDX
 * B941  26 05  BNE
 * B943  B7 01 49  STAA
 * B946  20 12  BRA
 * B948  96 B2  LDAA
 * B94A  44  LSRA
 * B94B  44  LSRA
 * B94C  44  LSRA
 * B94D  44  LSRA
 * B94E  89 00  ADCA
 * B950  B7 01 49  STAA
 * B953  96 B2  LDAA
 * B955  BD F4 C1  JSR
 * B958  80 80  SUBA
 * B95A  B7 01 48  STAA
 * B95D  B6 01 48  LDAA
 * B960  39  RTS
 */
