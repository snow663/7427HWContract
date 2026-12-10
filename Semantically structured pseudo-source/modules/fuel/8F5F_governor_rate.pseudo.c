/* BMHM $31 — $8F5F–$8FC9.
 * Use the old target for gain and store the fixed-point step separately from lead.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_rate_8F5F() {
L8F5F: X=nzv16(0x50E8);
L8F62: A=nzv8(read8(0x0299));
L8F65: A=lsr8(A);
L8F66: call_resident(0xF499,0x8F69);
L8F69: B=nzv8(read8(0x0294));
L8F6C: X=nzv16(0x50DF);
L8F6F: if ((read8(0x0075) & 0x01) == 0) goto L8F77;
L8F73: X=inc16_z(X);
L8F74: B=nzv8(read8(0x0293));
L8F77: D=u16(A*B); C=bit(D,7);
L8F78: D=asld(D);
L8F79: if (C) goto L8F81;
L8F7B: D=asld(D);
L8F7C: if (C) goto L8F81;
L8F7E: D=asld(D);
L8F7F: if (!C) goto L8F84;
L8F81: D=nzv16(0xFFFF);
L8F84: write16(0x028A,nzv16(D));
L8F87: A=nzv8(read8(X));
L8F89: X=nzv16(0x028A);
L8F8C: call_resident(0xF550,0x8F8F);
L8F8F: write16(0x028A,nzv16(D));
L8F92: A=nzv8(read8(0x50DD));
L8F95: B=nzv8(read8(0x0293));
L8F98: D=u16(A*B); C=bit(D,7);
L8F99: D=asld(D);
L8F9A: if (C) goto L8F9F;
L8F9C: D=asld(D);
L8F9D: if (!C) goto L8FA2;
L8F9F: D=nzv16(0xFFFF);
L8FA2: write16(0x0290,nzv16(D));
L8FA5: clear_memory8(0x0292);
L8FA8: if ((read8(0x0075) & 0x80) == 0) transfer(0x8FCC);
L8FAC: A=nzv8(read8(0x0294));
L8FAF: B=nzv8(read8(0x50DE));
L8FB2: D=u16(A*B); C=bit(D,7);
L8FB3: D=asld(D);
L8FB4: if (C) goto L8FBF;
L8FB6: D=asld(D);
L8FB7: if (C) goto L8FBF;
L8FB9: D=asld(D);
L8FBA: if (C) goto L8FBF;
L8FBC: D=asld(D);
L8FBD: if (!C) goto L8FC2;
L8FBF: D=nzv16(0xFFFF);
L8FC2: write8(0x0292,nzv8(A));
L8FC5: if ((read8(0x0075) & 0x04) == 0x04) transfer(0x8FCC);
L8FC9: write16(0x0290,nzv16(D));
    transfer(0x8FCC); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8F5F  CE 50 E8  LDX
 * 8F62  B6 02 99  LDAA
 * 8F65  44  LSRA
 * 8F66  BD F4 99  JSR
 * 8F69  F6 02 94  LDAB
 * 8F6C  CE 50 DF  LDX
 * 8F6F  13 75 01 04  BRCLR
 * 8F73  08  INX
 * 8F74  F6 02 93  LDAB
 * 8F77  3D  MUL
 * 8F78  05  ASLD
 * 8F79  25 06  BCS
 * 8F7B  05  ASLD
 * 8F7C  25 03  BCS
 * 8F7E  05  ASLD
 * 8F7F  24 03  BCC
 * 8F81  CC FF FF  LDD
 * 8F84  FD 02 8A  STD
 * 8F87  A6 00  LDAA
 * 8F89  CE 02 8A  LDX
 * 8F8C  BD F5 50  JSR
 * 8F8F  FD 02 8A  STD
 * 8F92  B6 50 DD  LDAA
 * 8F95  F6 02 93  LDAB
 * 8F98  3D  MUL
 * 8F99  05  ASLD
 * 8F9A  25 03  BCS
 * 8F9C  05  ASLD
 * 8F9D  24 03  BCC
 * 8F9F  CC FF FF  LDD
 * 8FA2  FD 02 90  STD
 * 8FA5  7F 02 92  CLR
 * 8FA8  13 75 80 20  BRCLR
 * 8FAC  B6 02 94  LDAA
 * 8FAF  F6 50 DE  LDAB
 * 8FB2  3D  MUL
 * 8FB3  05  ASLD
 * 8FB4  25 09  BCS
 * 8FB6  05  ASLD
 * 8FB7  25 06  BCS
 * 8FB9  05  ASLD
 * 8FBA  25 03  BCS
 * 8FBC  05  ASLD
 * 8FBD  24 03  BCC
 * 8FBF  CC FF FF  LDD
 * 8FC2  B7 02 92  STAA
 * 8FC5  12 75 04 03  BRSET
 * 8FC9  FD 02 90  STD
 */
