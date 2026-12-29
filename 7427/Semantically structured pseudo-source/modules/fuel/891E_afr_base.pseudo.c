/* BMHM $31 — $891E–$8998.
 * Use entry idle state for departure initialization and preserve the rounded filter.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state afr_base_891E() {
L891E: A=nzv8(read8(0x48E7));
L8921: B=nzv8(read8(0x003E));
L8923: nzv8(B & 0xA0);
L8925: if (Z) goto L8938;
L8927: write8(0x024A,nzv8(A));
L892A: X=nzv16(0x400D);
L892D: if ((read8(X) & 0x01) == 0) goto L896D;
L8931: B=nzv8(read8(0x0006));
L8933: sub8(B,read8(0x48D1));
L8936: if (!C && !Z) goto L8952;
L8938: X=nzv16(0x4BBA);
L893B: B=nzv8(read8(0x01C9));
L893E: A=nzv8(read8(X));
L8940: if (Z) goto L8945;
L8942: B=nzv8(read8(0x01C0));
L8945: X=inc16_z(X);
L8946: B=lsr8(B);
L8947: A=nzv8(read8(0x0006));
L8949: sub8(A,0xC0);
L894B: if (C || Z) goto L894F;
L894D: A=nzv8(0xC0);
L894F: call_resident(0xF4DE,0x8952);
L8952: A=sub8(A,read8(0x02C8));
L8955: if (!C) goto L8958;
L8957: A=clear8();
L8958: if ((read8(0x0050) & 0x80) == 0) goto L896F;
L895C: sub8(A,read8(0x0272));
L895F: if (C || Z) goto L8964;
L8961: A=nzv8(read8(0x0272));
L8964: B=nzv8(0x3C);
L8966: write8(0x0266,nzv8(B));
L8969: B=clear8();
L896A: write16(0x0264,nzv16(D));
L896D: goto L8998;
L896F: B=nzv8(read8(0x0266));
L8972: if (Z) goto L8988;
L8974: B=dec8(B);
L8975: write8(0x0266,nzv8(B));
L8978: sub8(A,read8(0x0264));
L897B: if (C || Z) goto L8988;
L897D: X=nzv16(read16(0x0264));
L8980: B=nzv8(read8(0x48EC));
L8983: call_resident(0xF459,0x8986);
L8986: goto L898E;
L8988: B=clear8();
L8989: write16(0x0264,nzv16(D));
L898C: goto L8998;
L898E: write16(0x0264,nzv16(D));
L8991: B=asl8(B);
L8992: A=add8(A,0x00,C);
L8994: if (!C) goto L8998;
L8996: A=nzv8(0xFF);
L8998: write8(0x024A,nzv8(A));
    transfer(0x899B); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 891E  B6 48 E7  LDAA
 * 8921  D6 3E  LDAB
 * 8923  C5 A0  BITB
 * 8925  27 11  BEQ
 * 8927  B7 02 4A  STAA
 * 892A  CE 40 0D  LDX
 * 892D  1F 00 01 3C  BRCLR
 * 8931  D6 06  LDAB
 * 8933  F1 48 D1  CMPB
 * 8936  22 1A  BHI
 * 8938  CE 4B BA  LDX
 * 893B  F6 01 C9  LDAB
 * 893E  A6 00  LDAA
 * 8940  27 03  BEQ
 * 8942  F6 01 C0  LDAB
 * 8945  08  INX
 * 8946  54  LSRB
 * 8947  96 06  LDAA
 * 8949  81 C0  CMPA
 * 894B  23 02  BLS
 * 894D  86 C0  LDAA
 * 894F  BD F4 DE  JSR
 * 8952  B0 02 C8  SUBA
 * 8955  24 01  BCC
 * 8957  4F  CLRA
 * 8958  13 50 80 13  BRCLR
 * 895C  B1 02 72  CMPA
 * 895F  23 03  BLS
 * 8961  B6 02 72  LDAA
 * 8964  C6 3C  LDAB
 * 8966  F7 02 66  STAB
 * 8969  5F  CLRB
 * 896A  FD 02 64  STD
 * 896D  20 29  BRA
 * 896F  F6 02 66  LDAB
 * 8972  27 14  BEQ
 * 8974  5A  DECB
 * 8975  F7 02 66  STAB
 * 8978  B1 02 64  CMPA
 * 897B  23 0B  BLS
 * 897D  FE 02 64  LDX
 * 8980  F6 48 EC  LDAB
 * 8983  BD F4 59  JSR
 * 8986  20 06  BRA
 * 8988  5F  CLRB
 * 8989  FD 02 64  STD
 * 898C  20 0A  BRA
 * 898E  FD 02 64  STD
 * 8991  58  ASLB
 * 8992  89 00  ADCA
 * 8994  24 02  BCC
 * 8996  86 FF  LDAA
 * 8998  B7 02 4A  STAA
 */
