/* BMHM $31 — $8A22–$8A8F.
 * Apply REF bias after the upper cap. Stopped fuel jumps directly to AFR publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state afr_bias_8A22() {
L8A22: if ((read8(0x003E) & 0x80) == 0x80) goto L8A5C;
L8A26: if ((read8(0x0004) & 0x10) == 0) goto L8A30;
L8A2A: A=sub8(A,read8(0x495C));
L8A2D: if (!C) goto L8A30;
L8A2F: A=clear8();
L8A30: B=nzv8(read8(0x0006));
L8A32: sub8(B,read8(0x48E4));
L8A35: if (C || Z) goto L8A5C;
L8A37: sub8(B,read8(0x48E5));
L8A3A: if (!C) goto L8A5C;
L8A3C: if ((read8(0x0041) & 0x20) == 0x20) goto L8A56;
L8A40: B=nzv8(read8(0x082C));
L8A43: sub8(B,read8(0x48E6));
L8A46: if (!C && !Z) goto L8A5C;
L8A48: B=inc8(B);
L8A49: if (Z) goto L8A4E;
L8A4B: write8(0x082C,nzv8(B));
L8A4E: A=sub8(A,read8(0x48EA));
L8A51: if (!C) goto L8A5C;
L8A53: A=clear8();
L8A54: goto L8A5C;
L8A56: A=sub8(A,read8(0x48EB));
L8A59: if (!C) goto L8A5C;
L8A5B: A=clear8();
L8A5C: B=nzv8(read8(0x4913));
L8A5F: if ((read8(0x0072) & 0x40) == 0) goto L8A66;
L8A63: B=nzv8(read8(0x4E7B));
L8A66: sub8(A,B);
L8A67: if (C || Z) goto L8A6A;
L8A69: A=nzv8(B);
L8A6A: B=nzv8(read8(0x0268));
L8A6D: sub8(B,read8(0x495F));
L8A70: if (C) goto L8A88;
L8A72: B=nzv8(read8(0x0006));
L8A74: sub8(B,read8(0x4961));
L8A77: if (!C && !Z) goto L8A81;
L8A79: A=sub8(A,read8(0x02C9));
L8A7C: if (!C) goto L8A88;
L8A7E: A=clear8();
L8A7F: goto L8A88;
L8A81: A=add8(A,read8(0x02C9));
L8A84: if (!C) goto L8A88;
L8A86: A=nzv8(0xFF);
L8A88: write8(0x024A,nzv8(A));
L8A8B: if ((read8(0x004F) & 0x10) == 0x10) transfer(0x8A92);
L8A8F: transfer(0x8C6D);
}

/* Exact reviewed PC/byte anchors:
 * 8A22  12 3E 80 36  BRSET
 * 8A26  13 04 10 06  BRCLR
 * 8A2A  B0 49 5C  SUBA
 * 8A2D  24 01  BCC
 * 8A2F  4F  CLRA
 * 8A30  D6 06  LDAB
 * 8A32  F1 48 E4  CMPB
 * 8A35  23 25  BLS
 * 8A37  F1 48 E5  CMPB
 * 8A3A  24 20  BCC
 * 8A3C  12 41 20 16  BRSET
 * 8A40  F6 08 2C  LDAB
 * 8A43  F1 48 E6  CMPB
 * 8A46  22 14  BHI
 * 8A48  5C  INCB
 * 8A49  27 03  BEQ
 * 8A4B  F7 08 2C  STAB
 * 8A4E  B0 48 EA  SUBA
 * 8A51  24 09  BCC
 * 8A53  4F  CLRA
 * 8A54  20 06  BRA
 * 8A56  B0 48 EB  SUBA
 * 8A59  24 01  BCC
 * 8A5B  4F  CLRA
 * 8A5C  F6 49 13  LDAB
 * 8A5F  13 72 40 03  BRCLR
 * 8A63  F6 4E 7B  LDAB
 * 8A66  11  CBA
 * 8A67  23 01  BLS
 * 8A69  17  TBA
 * 8A6A  F6 02 68  LDAB
 * 8A6D  F1 49 5F  CMPB
 * 8A70  25 16  BCS
 * 8A72  D6 06  LDAB
 * 8A74  F1 49 61  CMPB
 * 8A77  22 08  BHI
 * 8A79  B0 02 C9  SUBA
 * 8A7C  24 0A  BCC
 * 8A7E  4F  CLRA
 * 8A7F  20 07  BRA
 * 8A81  BB 02 C9  ADDA
 * 8A84  24 02  BCC
 * 8A86  86 FF  LDAA
 * 8A88  B7 02 4A  STAA
 * 8A8B  12 4F 10 03  BRSET
 * 8A8F  7E 8C 6D  JMP
 */
