/* BMHM $31 — $ADAA–$ADE5.
 * Gate on option bit 6, use entry lock for the load floor and upper speed select, and give low load priority over immediate lock.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_nonelectronic_ADAA() {
LADAA: A=nzv8(read8(0x400F));
LADAD: nzv8(A & 0x40);
LADAF: if (!Z) goto LADB4;
LADB1: transfer(0xAE5B);
LADB4: A=nzv8(read8(0x0284));
LADB7: B=nzv8(0xCD);
LADB9: D=u16(A*B); C=bit(D,7);
LADBA: A=asl8(A);
LADBB: X=nzv16(0x5168);
LADBE: call_resident(0xF4C1,0xADC1);
LADC1: B=nzv8(A);
LADC2: X=nzv16(0x5160);
LADC5: if ((read8(0x0089) & 0x20) == 0) goto LADD0;
LADC9: X=inc16_z(X);
LADCA: B=sub8(B,read8(0x515B));
LADCD: if (!C) goto LADD0;
LADCF: B=clear8();
LADD0: A=nzv8(read8(0x01D9));
LADD3: sub8(A,B);
LADD4: if (!C) goto LADDE;
LADD6: A=nzv8(read8(0x515F));
LADD9: write8(0x0853,nzv8(A));
LADDC: transfer(0xAE52);
LADDE: A=nzv8(read8(0x0284));
LADE1: sub8(A,read8(X));
LADE3: if (C) transfer(0xADE7);
LADE5: transfer(0xAE47);
}

/* Exact reviewed PC/byte anchors:
 * ADAA  B6 40 0F  LDAA
 * ADAD  85 40  BITA
 * ADAF  26 03  BNE
 * ADB1  7E AE 5B  JMP
 * ADB4  B6 02 84  LDAA
 * ADB7  C6 CD  LDAB
 * ADB9  3D  MUL
 * ADBA  48  ASLA
 * ADBB  CE 51 68  LDX
 * ADBE  BD F4 C1  JSR
 * ADC1  16  TAB
 * ADC2  CE 51 60  LDX
 * ADC5  13 89 20 07  BRCLR
 * ADC9  08  INX
 * ADCA  F0 51 5B  SUBB
 * ADCD  24 01  BCC
 * ADCF  5F  CLRB
 * ADD0  B6 01 D9  LDAA
 * ADD3  11  CBA
 * ADD4  24 08  BCC
 * ADD6  B6 51 5F  LDAA
 * ADD9  B7 08 53  STAA
 * ADDC  20 74  BRA
 * ADDE  B6 02 84  LDAA
 * ADE1  A1 00  CMPA
 * ADE3  25 02  BCS
 * ADE5  20 60  BRA
 */
