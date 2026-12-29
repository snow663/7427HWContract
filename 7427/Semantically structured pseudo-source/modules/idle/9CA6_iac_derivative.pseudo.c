/* BMHM $31 — $9CA6–$9CFC.
 * Select filtering by retained sign and RPM error. Equal target and prior high byte retain filter, sign and magnitude.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_derivative_9CA6() {
L9CA6: X=nzv16(0x503C);
L9CA9: A=nzv8(read8(0x006C));
L9CAB: A=sub8(A,0x60);
L9CAD: if (!C) goto L9CB2;
L9CAF: A=clear8();
L9CB0: goto L9CBC;
L9CB2: sub8(A,0x40);
L9CB4: if (C) goto L9CBA;
L9CB6: A=nzv8(0xFF);
L9CB8: goto L9CBC;
L9CBA: A=asl8(A);
L9CBB: A=asl8(A);
L9CBC: call_resident(0xF4C1,0x9CBF);
L9CBF: X=nzv16(read16(0x086E));
L9CC2: B=clear8();
L9CC3: sub8(A,read8(0x086E));
L9CC6: if (Z) goto L9CFC;
L9CC8: if ((read8(0x0037) & 0x80) == 0x80) goto L9CD4;
L9CCC: if (!C && !Z) goto L9CDF;
L9CCE: if ((read8(0x0036) & 0x80) == 0) goto L9CDF;
L9CD2: goto L9CE5;
L9CD4: if (C) goto L9CDA;
L9CD6: if ((read8(0x0036) & 0x80) == 0) goto L9CE5;
L9CDA: B=nzv8(read8(0x503A));
L9CDD: goto L9CE2;
L9CDF: B=nzv8(read8(0x503B));
L9CE2: call_resident(0xF459,0x9CE5);
L9CE5: write16(0x086E,nzv16(D));
L9CE8: A=sub8(A,0x80);
L9CEA: if (!C) goto L9CF2;
L9CEC: A=neg8(A);
L9CED: write8(0x0037,nzv8(read8(0x0037) & 0x7F));
L9CF0: goto L9CF5;
L9CF2: write8(0x0037,nzv8(read8(0x0037) | 0x80));
L9CF5: A=lsr8(A);
L9CF6: A=lsr8(A);
L9CF7: A=add8(A,0x00,C);
L9CF9: write8(0x0870,nzv8(A));
L9CFC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9CA6  CE 50 3C  LDX
 * 9CA9  96 6C  LDAA
 * 9CAB  80 60  SUBA
 * 9CAD  24 03  BCC
 * 9CAF  4F  CLRA
 * 9CB0  20 0A  BRA
 * 9CB2  81 40  CMPA
 * 9CB4  25 04  BCS
 * 9CB6  86 FF  LDAA
 * 9CB8  20 02  BRA
 * 9CBA  48  ASLA
 * 9CBB  48  ASLA
 * 9CBC  BD F4 C1  JSR
 * 9CBF  FE 08 6E  LDX
 * 9CC2  5F  CLRB
 * 9CC3  B1 08 6E  CMPA
 * 9CC6  27 34  BEQ
 * 9CC8  12 37 80 08  BRSET
 * 9CCC  22 11  BHI
 * 9CCE  13 36 80 0D  BRCLR
 * 9CD2  20 11  BRA
 * 9CD4  25 04  BCS
 * 9CD6  13 36 80 0B  BRCLR
 * 9CDA  F6 50 3A  LDAB
 * 9CDD  20 03  BRA
 * 9CDF  F6 50 3B  LDAB
 * 9CE2  BD F4 59  JSR
 * 9CE5  FD 08 6E  STD
 * 9CE8  80 80  SUBA
 * 9CEA  24 06  BCC
 * 9CEC  40  NEGA
 * 9CED  15 37 80  BCLR
 * 9CF0  20 03  BRA
 * 9CF2  14 37 80  BSET
 * 9CF5  44  LSRA
 * 9CF6  44  LSRA
 * 9CF7  89 00  ADCA
 * 9CF9  B7 08 70  STAA
 * 9CFC  39  RTS
 */
