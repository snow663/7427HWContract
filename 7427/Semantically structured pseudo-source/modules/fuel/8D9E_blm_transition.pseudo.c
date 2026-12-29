/* BMHM $31 — $8D9E–$8DEC.
 * Classify the wrapped difference by its N bit and preserve option bypass.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state blm_transition_8D9E() {
L8D9E: X=nzv16(0x400C);
L8DA1: if ((read8(X) & 0x10) == 0x10) transfer(0x8DEF);
L8DA5: A=nzv8(read8(0x01D9));
L8DA8: sub8(A,read8(0x48DA));
L8DAB: if (C) goto L8DB6;
L8DAD: if ((read8(0x0052) & 0x04) == 0) goto L8DBF;
L8DB1: write8(0x0052,nzv8(read8(0x0052) & 0xFB));
L8DB4: goto L8DE9;
L8DB6: if ((read8(0x0052) & 0x04) == 0x04) goto L8DBF;
L8DBA: write8(0x0052,nzv8(read8(0x0052) | 0x04));
L8DBD: goto L8DE9;
L8DBF: A=nzv8(read8(0x0249));
L8DC2: A=sub8(A,read8(0x0248));
L8DC5: if (Z) goto L8DE6;
L8DC7: if (N) goto L8DD8;
L8DC9: sub8(A,read8(0x4909));
L8DCC: if (C) goto L8DE6;
L8DCE: A=nzv8(read8(0x020F));
L8DD1: sub8(A,read8(0x4907));
L8DD4: if (!C && !Z) goto L8DE6;
L8DD6: goto L8DE9;
L8DD8: A=neg8(A);
L8DD9: sub8(A,read8(0x490A));
L8DDC: if (C) goto L8DE6;
L8DDE: A=nzv8(read8(0x020F));
L8DE1: sub8(A,read8(0x4908));
L8DE4: if (!C) goto L8DE9;
L8DE6: write8(0x003D,nzv8(read8(0x003D) & 0xFB));
L8DE9: A=nzv8(read8(0x0248));
L8DEC: write8(0x0249,nzv8(A));
    transfer(0x8DEF); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8D9E  CE 40 0C  LDX
 * 8DA1  1E 00 10 4A  BRSET
 * 8DA5  B6 01 D9  LDAA
 * 8DA8  B1 48 DA  CMPA
 * 8DAB  25 09  BCS
 * 8DAD  13 52 04 0E  BRCLR
 * 8DB1  15 52 04  BCLR
 * 8DB4  20 33  BRA
 * 8DB6  12 52 04 05  BRSET
 * 8DBA  14 52 04  BSET
 * 8DBD  20 2A  BRA
 * 8DBF  B6 02 49  LDAA
 * 8DC2  B0 02 48  SUBA
 * 8DC5  27 1F  BEQ
 * 8DC7  2B 0F  BMI
 * 8DC9  B1 49 09  CMPA
 * 8DCC  25 18  BCS
 * 8DCE  B6 02 0F  LDAA
 * 8DD1  B1 49 07  CMPA
 * 8DD4  22 10  BHI
 * 8DD6  20 11  BRA
 * 8DD8  40  NEGA
 * 8DD9  B1 49 0A  CMPA
 * 8DDC  25 08  BCS
 * 8DDE  B6 02 0F  LDAA
 * 8DE1  B1 49 08  CMPA
 * 8DE4  24 03  BCC
 * 8DE6  15 3D 04  BCLR
 * 8DE9  B6 02 48  LDAA
 * 8DEC  B7 02 49  STAA
 */
