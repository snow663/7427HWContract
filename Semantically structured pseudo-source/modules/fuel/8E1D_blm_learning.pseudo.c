/* BMHM $31 — $8E1D–$8EB3.
 * Preserve counter wrap, indexed cell write and final speed and raw oxygen samples.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state blm_learning_8E1D() {
L8E1D: if ((read8(0x003E) & 0x02) == 0) goto L8E68;
L8E21: if ((read8(0x003D) & 0x08) == 0x08) goto L8E68;
L8E25: A=nzv8(read8(0x020F));
L8E28: sub8(A,0x80);
L8E2A: if (Z) goto L8E68;
L8E2C: B=nzv8(read8(0x0274));
L8E2F: B=inc8(B);
L8E30: if (N) goto L8E3B;
L8E32: write8(0x0274,nzv8(B));
L8E35: B=asl8(B);
L8E36: sub8(B,read8(0x026B));
L8E39: if (C) goto L8EA6;
L8E3B: B=nzv8(read8(0x0273));
L8E3E: B=inc8(B);
L8E3F: if (Z) goto L8E49;
L8E41: write8(0x0273,nzv8(B));
L8E44: sub8(B,read8(0x48ED));
L8E47: if (C) goto L8EA6;
L8E49: X=nzv16(0x48F7);
L8E4C: Y=nzv16(0x48F9);
L8E50: B=nzv8(read8(0x0247));
L8E53: sub8(B,0x10);
L8E55: if (C) goto L8E5A;
L8E57: X=inc16_z(X);
L8E58: Y=inc16_z(Y);
L8E5A: A=sub8(A,0x80);
L8E5C: if (C) goto L8E6B;
L8E5E: sub8(A,read8(X));
L8E60: if (C || Z) goto L8EA6;
L8E62: if ((read8(0x003E) & 0x40) == 0x40) goto L8EA6;
L8E66: goto L8E74;
L8E68: goto L8E9F;
L8E6B: A=neg8(A);
L8E6C: sub8(A,read8(X));
L8E6E: if (C || Z) goto L8EA6;
L8E70: if ((read8(0x003E) & 0x40) == 0) goto L8EA6;
L8E74: X=nzv16(0x02B3);
L8E77: X=u16(X+B);
L8E78: A=nzv8(read8(X));
L8E7A: if ((read8(0x003E) & 0x40) == 0) goto L8E8D;
L8E7E: A=sub8(A,read8(0x48FB));
L8E81: if (C) goto L8E88;
L8E83: sub8(A,read8(Y));
L8E86: if (!C) goto L8E9A;
L8E88: A=nzv8(read8(Y));
L8E8B: goto L8E9A;
L8E8D: A=add8(A,read8(0x48FB));
L8E90: if (C) goto L8E97;
L8E92: sub8(A,read8(0x48FC));
L8E95: if (C || Z) goto L8E9A;
L8E97: A=nzv8(read8(0x48FC));
L8E9A: write8(X,nzv8(A));
L8E9C: write8(0x0248,nzv8(A));
L8E9F: B=clear8();
L8EA0: write8(0x0274,nzv8(B));
L8EA3: write8(0x0273,nzv8(B));
L8EA6: write8(0x003D,nzv8(read8(0x003D) & 0xF7));
L8EA9: A=nzv8(read8(0x0063));
L8EAB: write8(0x0065,nzv8(A));
L8EAD: A=nzv8(read8(0x01D5));
L8EB0: write8(0x01D4,nzv8(A));
L8EB3: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 8E1D  13 3E 02 47  BRCLR
 * 8E21  12 3D 08 43  BRSET
 * 8E25  B6 02 0F  LDAA
 * 8E28  81 80  CMPA
 * 8E2A  27 3C  BEQ
 * 8E2C  F6 02 74  LDAB
 * 8E2F  5C  INCB
 * 8E30  2B 09  BMI
 * 8E32  F7 02 74  STAB
 * 8E35  58  ASLB
 * 8E36  F1 02 6B  CMPB
 * 8E39  25 6B  BCS
 * 8E3B  F6 02 73  LDAB
 * 8E3E  5C  INCB
 * 8E3F  27 08  BEQ
 * 8E41  F7 02 73  STAB
 * 8E44  F1 48 ED  CMPB
 * 8E47  25 5D  BCS
 * 8E49  CE 48 F7  LDX
 * 8E4C  18 CE 48 F9  LDY
 * 8E50  F6 02 47  LDAB
 * 8E53  C1 10  CMPB
 * 8E55  25 03  BCS
 * 8E57  08  INX
 * 8E58  18 08  INY
 * 8E5A  80 80  SUBA
 * 8E5C  25 0D  BCS
 * 8E5E  A1 00  CMPA
 * 8E60  23 44  BLS
 * 8E62  12 3E 40 40  BRSET
 * 8E66  20 0C  BRA
 * 8E68  7E 8E 9F  JMP
 * 8E6B  40  NEGA
 * 8E6C  A1 00  CMPA
 * 8E6E  23 36  BLS
 * 8E70  13 3E 40 32  BRCLR
 * 8E74  CE 02 B3  LDX
 * 8E77  3A  ABX
 * 8E78  A6 00  LDAA
 * 8E7A  13 3E 40 0F  BRCLR
 * 8E7E  B0 48 FB  SUBA
 * 8E81  25 05  BCS
 * 8E83  18 A1 00  CMPA
 * 8E86  24 12  BCC
 * 8E88  18 A6 00  LDAA
 * 8E8B  20 0D  BRA
 * 8E8D  BB 48 FB  ADDA
 * 8E90  25 05  BCS
 * 8E92  B1 48 FC  CMPA
 * 8E95  23 03  BLS
 * 8E97  B6 48 FC  LDAA
 * 8E9A  A7 00  STAA
 * 8E9C  B7 02 48  STAA
 * 8E9F  5F  CLRB
 * 8EA0  F7 02 74  STAB
 * 8EA3  F7 02 73  STAB
 * 8EA6  15 3D 08  BCLR
 * 8EA9  96 63  LDAA
 * 8EAB  97 65  STAA
 * 8EAD  B6 01 D5  LDAA
 * 8EB0  B7 01 D4  STAA
 * 8EB3  39  RTS
 */
