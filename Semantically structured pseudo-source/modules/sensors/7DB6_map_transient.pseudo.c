/* BMHM $31 — MAP gain hold producer. This is inline fuel work and falls
 * through to $7DF1 on the existing frame. Any selected coolant bit suffices.
 */
machine_state map_transient_7DB6() {
L7DB6: A=nzv8(read8(0x0041));
L7DB8: A=nzv8(A & 0x10);
L7DBA: test8(read8(0x400F));
L7DBD: if (N) goto L7DC4;
L7DBF: B=nzv8(read8(0x0089));
L7DC1: B=nzv8(B & 0x20);
L7DC3: A=add8(A,B);
L7DC4: B=nzv8(read8(0x0047));
L7DC6: B=nzv8(B & 0xFE);
L7DC8: sub8(A,B);
L7DC9: if (!Z) goto L7DE7;
L7DCB: B=nzv8(read8(0x0063));
L7DCD: B=sub8(B,read8(0x0065));
L7DCF: if (!C) goto L7DD2;
L7DD1: B=neg8(B);
L7DD2: sub8(B,read8(0x413A));
L7DD5: if (!C && !Z) goto L7DE7;
L7DD7: if (!(read8(0x0050) & 0x80)) goto L7DE7;
L7DDB: if (!(read8(0x003E) & 0xA0)) goto L7DE7;
L7DDF: B=nzv8(read8(0x01C5));
L7DE2: if (Z) goto L7DEF;
L7DE4: B=dec8(B);
L7DE5: goto L7DEA;
L7DE7: B=nzv8(read8(0x4139));
L7DEA: write8(0x01C5,nzv8(B));
L7DED: A=nzv8(A | 1);
L7DEF: write8(0x0047,nzv8(A));
    transfer(0x7DF1); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7DB6  96 41  LDAA
 * 7DB8  84 10  ANDA
 * 7DBA  7D 40 0F  TST
 * 7DBD  2B 05  BMI
 * 7DBF  D6 89  LDAB
 * 7DC1  C4 20  ANDB
 * 7DC3  1B  ABA
 * 7DC4  D6 47  LDAB
 * 7DC6  C4 FE  ANDB
 * 7DC8  11  CBA
 * 7DC9  26 1C  BNE
 * 7DCB  D6 63  LDAB
 * 7DCD  D0 65  SUBB
 * 7DCF  24 01  BCC
 * 7DD1  50  NEGB
 * 7DD2  F1 41 3A  CMPB
 * 7DD5  22 10  BHI
 * 7DD7  13 50 80 0C  BRCLR
 * 7DDB  13 3E A0 08  BRCLR
 * 7DDF  F6 01 C5  LDAB
 * 7DE2  27 0B  BEQ
 * 7DE4  5A  DECB
 * 7DE5  20 03  BRA
 * 7DE7  F6 41 39  LDAB
 * 7DEA  F7 01 C5  STAB
 * 7DED  8A 01  ORAA
 * 7DEF  97 47  STAA
 */
