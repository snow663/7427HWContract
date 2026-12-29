/* BMHM $31 — $9010–$9094.
 * Signed BLT uses N xor V. Anticipation reduction clears the retained fraction.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_anticipation_9010() {
L9010: clear_memory8(0x0292);
L9013: if ((read8(0x0075) & 0x02) == 0x02) goto L903D;
L9017: A=nzv8(read8(0x028D));
L901A: if (N) goto L9061;
L901C: sub8(A,0x20);
L901E: if (C || Z) goto L9022;
L9020: A=nzv8(0x20);
L9022: X=nzv16(0x50EE);
L9025: call_resident(0xF4B6,0x9028);
L9028: sub8(A,read8(0x028E));
L902B: if (!C) goto L9061;
L902D: write8(0x0075,nzv8(read8(0x0075) | 0x02));
L9030: A=nzv8(read8(0x50E1));
L9033: sub8(A,read8(0x01D9));
L9036: if (C || Z) goto L908B;
L9038: A=nzv8(read8(0x01D9));
L903B: goto L908B;
L903D: if ((read8(0x0075) & 0x10) == 0x10) goto L9047;
L9041: A=clear8();
L9042: A=sub8(A,read8(0x028D));
L9045: if (N != V) goto L9065;
L9047: write8(0x0075,nzv8(read8(0x0075) | 0x10));
L904A: A=nzv8(read8(0x0299));
L904D: B=nzv8(read8(0x50E6));
L9050: sub8(A,read8(0x50E5));
L9053: if (!C) goto L9058;
L9055: B=nzv8(read8(0x50E7));
L9058: A=nzv8(read8(0x0293));
L905B: D=u16(A*B); C=bit(D,7);
L905C: D=add16(D,read16(0x0286));
L905F: if (!C) goto L9094;
L9061: A=nzv8(0xFF);
L9063: goto L9093;
L9065: X=nzv16(0x50FA);
L9068: A=nzv8(read8(0x0006));
L906A: sub8(A,0x80);
L906C: if (C || Z) goto L9070;
L906E: A=nzv8(0x80);
L9070: A=lsr8(A);
L9071: call_resident(0xF4C1,0x9074);
L9074: B=nzv8(read8(0x028D));
L9077: D=u16(A*B); C=bit(D,7);
L9078: D=asld(D);
L9079: if (C) goto L907E;
L907B: D=asld(D);
L907C: if (!C) goto L9081;
L907E: D=nzv16(0xFFFF);
L9081: B=nzv8(A);
L9082: A=nzv8(read8(0x0286));
L9085: A=sub8(A,B);
L9086: B=nzv8(read8(0x0287));
L9089: if (C) goto L9090;
L908B: sub8(A,read8(0x50E3));
L908E: if (!C) goto L9093;
L9090: A=nzv8(read8(0x50E3));
L9093: B=clear8();
L9094: write16(0x0286,nzv16(D));
    transfer(0x9097); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 9010  7F 02 92  CLR
 * 9013  12 75 02 26  BRSET
 * 9017  B6 02 8D  LDAA
 * 901A  2B 45  BMI
 * 901C  81 20  CMPA
 * 901E  23 02  BLS
 * 9020  86 20  LDAA
 * 9022  CE 50 EE  LDX
 * 9025  BD F4 B6  JSR
 * 9028  B1 02 8E  CMPA
 * 902B  24 34  BCC
 * 902D  14 75 02  BSET
 * 9030  B6 50 E1  LDAA
 * 9033  B1 01 D9  CMPA
 * 9036  23 53  BLS
 * 9038  B6 01 D9  LDAA
 * 903B  20 4E  BRA
 * 903D  12 75 10 06  BRSET
 * 9041  4F  CLRA
 * 9042  B0 02 8D  SUBA
 * 9045  2D 1E  BLT
 * 9047  14 75 10  BSET
 * 904A  B6 02 99  LDAA
 * 904D  F6 50 E6  LDAB
 * 9050  B1 50 E5  CMPA
 * 9053  24 03  BCC
 * 9055  F6 50 E7  LDAB
 * 9058  B6 02 93  LDAA
 * 905B  3D  MUL
 * 905C  F3 02 86  ADDD
 * 905F  24 33  BCC
 * 9061  86 FF  LDAA
 * 9063  20 2E  BRA
 * 9065  CE 50 FA  LDX
 * 9068  96 06  LDAA
 * 906A  81 80  CMPA
 * 906C  23 02  BLS
 * 906E  86 80  LDAA
 * 9070  44  LSRA
 * 9071  BD F4 C1  JSR
 * 9074  F6 02 8D  LDAB
 * 9077  3D  MUL
 * 9078  05  ASLD
 * 9079  25 03  BCS
 * 907B  05  ASLD
 * 907C  24 03  BCC
 * 907E  CC FF FF  LDD
 * 9081  16  TAB
 * 9082  B6 02 86  LDAA
 * 9085  10  SBA
 * 9086  F6 02 87  LDAB
 * 9089  25 05  BCS
 * 908B  B1 50 E3  CMPA
 * 908E  24 03  BCC
 * 9090  B6 50 E3  LDAA
 * 9093  5F  CLRB
 * 9094  FD 02 86  STD
 */
