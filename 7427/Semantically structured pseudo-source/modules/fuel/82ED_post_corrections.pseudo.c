/* BMHM $31 — $82ED–$83AE.
 * Apply RPM, BARO, battery, signed INT/P and MAP AE in source order.
 * Publish the corrected word before routing chooses delivery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state post_corrections_82ED() {
L82ED: A=nzv8(read8(0x0067));
L82EF: sub8(A,read8(0x4516));
L82F2: if (C) goto L830B;
L82F4: A=nzv8(read8(0x01D9));
L82F7: sub8(A,read8(0x48DB));
L82FA: if (!C && !Z) goto L830B;
L82FC: A=nzv8(read8(0x0284));
L82FF: sub8(A,read8(0x48DC));
L8302: if (!C && !Z) goto L830B;
L8304: A=nzv8(read8(0x0006));
L8306: sub8(A,read8(0x48DD));
L8309: if (!C) goto L8311;
L830B: A=nzv8(0x80);
L830D: write8(0x006C,nzv8(A));
L830F: goto L8342;
L8311: D=nzv16(read16(0x006A));
L8313: D=lsrd(D);
L8314: X=nzv16(read16(0x0068));
L8316: fdiv();
L8317: swap(D,X);
L8318: D=add16(D,0x0080);
L831B: if (!C) goto L831F;
L831D: A=nzv8(0xFF);
L831F: write8(0x006C,nzv8(A));
L8321: sub8(A,read8(0x451A));
L8324: if (C) goto L832B;
L8326: A=nzv8(read8(0x451A));
L8329: goto L8333;
L832B: sub8(A,read8(0x4519));
L832E: if (!C) goto L8333;
L8330: A=nzv8(read8(0x4519));
L8333: X=nzv16(0x024E);
L8336: call_resident(0xF550,0x8339);
L8339: D=asld(D);
L833A: if (!C) goto L833F;
L833C: D=nzv16(0xFFFF);
L833F: write16(0x024E,nzv16(D));
L8342: A=nzv8(read8(0x01C6));
L8345: sub8(A,0xD8);
L8347: if (C || Z) goto L834B;
L8349: A=nzv8(0xD8);
L834B: B=nzv8(0x97);
L834D: D=u16(A*B); C=bit(D,7);
L834E: D=add16(D,0x0091);
L8351: B=nzv8(read8(0x01CC));
L8354: X=nzv16(0x49AA);
L8357: call_resident(0xF4DE,0x835A);
L835A: X=nzv16(0x024E);
L835D: call_resident(0xF550,0x8360);
L8360: D=asld(D);
L8361: if (!C) goto L8366;
L8363: D=nzv16(0xFFFF);
L8366: D=asld(D);
L8367: if (!C) goto L836C;
L8369: D=nzv16(0xFFFF);
L836C: write16(0x024E,nzv16(D));
L836F: A=nzv8(read8(0x0055));
L8371: X=nzv16(0x4988);
L8374: call_resident(0xF4C1,0x8377);
L8377: X=nzv16(0x024E);
L837A: call_resident(0xF550,0x837D);
L837D: write16(0x024E,nzv16(D));
L8380: A=clear8();
L8381: B=nzv8(read8(0x026F));
L8384: if (N) goto L8390;
L8386: D=add16(D,read16(0x024E));
L8389: if (!C) goto L839C;
L838B: D=nzv16(0xFFFF);
L838E: goto L839C;
L8390: B=neg8(B);
L8391: D=sub16(D,read16(0x024E));
L8394: if (C) goto L8398;
L8396: A=clear8();
L8397: B=clear8();
L8398: A=neg8(A);
L8399: B=neg8(B);
L839A: A=sub8_with_borrow(A,0x00,C);
L839C: write16(0x024E,nzv16(D));
L839F: A=clear8();
L83A0: B=nzv8(read8(0x023E));
L83A3: D=add16(D,read16(0x024E));
L83A6: if (!C) goto L83AB;
L83A8: D=nzv16(0xFFFF);
L83AB: write16(0x024E,nzv16(D));
L83AE: write16(0x0254,nzv16(D));
    transfer(0x83B1); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 82ED  96 67  LDAA
 * 82EF  B1 45 16  CMPA
 * 82F2  25 17  BCS
 * 82F4  B6 01 D9  LDAA
 * 82F7  B1 48 DB  CMPA
 * 82FA  22 0F  BHI
 * 82FC  B6 02 84  LDAA
 * 82FF  B1 48 DC  CMPA
 * 8302  22 07  BHI
 * 8304  96 06  LDAA
 * 8306  B1 48 DD  CMPA
 * 8309  24 06  BCC
 * 830B  86 80  LDAA
 * 830D  97 6C  STAA
 * 830F  20 31  BRA
 * 8311  DC 6A  LDD
 * 8313  04  LSRD
 * 8314  DE 68  LDX
 * 8316  03  FDIV
 * 8317  8F  XGDX
 * 8318  C3 00 80  ADDD
 * 831B  24 02  BCC
 * 831D  86 FF  LDAA
 * 831F  97 6C  STAA
 * 8321  B1 45 1A  CMPA
 * 8324  25 05  BCS
 * 8326  B6 45 1A  LDAA
 * 8329  20 08  BRA
 * 832B  B1 45 19  CMPA
 * 832E  24 03  BCC
 * 8330  B6 45 19  LDAA
 * 8333  CE 02 4E  LDX
 * 8336  BD F5 50  JSR
 * 8339  05  ASLD
 * 833A  24 03  BCC
 * 833C  CC FF FF  LDD
 * 833F  FD 02 4E  STD
 * 8342  B6 01 C6  LDAA
 * 8345  81 D8  CMPA
 * 8347  23 02  BLS
 * 8349  86 D8  LDAA
 * 834B  C6 97  LDAB
 * 834D  3D  MUL
 * 834E  C3 00 91  ADDD
 * 8351  F6 01 CC  LDAB
 * 8354  CE 49 AA  LDX
 * 8357  BD F4 DE  JSR
 * 835A  CE 02 4E  LDX
 * 835D  BD F5 50  JSR
 * 8360  05  ASLD
 * 8361  24 03  BCC
 * 8363  CC FF FF  LDD
 * 8366  05  ASLD
 * 8367  24 03  BCC
 * 8369  CC FF FF  LDD
 * 836C  FD 02 4E  STD
 * 836F  96 55  LDAA
 * 8371  CE 49 88  LDX
 * 8374  BD F4 C1  JSR
 * 8377  CE 02 4E  LDX
 * 837A  BD F5 50  JSR
 * 837D  FD 02 4E  STD
 * 8380  4F  CLRA
 * 8381  F6 02 6F  LDAB
 * 8384  2B 0A  BMI
 * 8386  F3 02 4E  ADDD
 * 8389  24 11  BCC
 * 838B  CC FF FF  LDD
 * 838E  20 0C  BRA
 * 8390  50  NEGB
 * 8391  B3 02 4E  SUBD
 * 8394  25 02  BCS
 * 8396  4F  CLRA
 * 8397  5F  CLRB
 * 8398  40  NEGA
 * 8399  50  NEGB
 * 839A  82 00  SBCA
 * 839C  FD 02 4E  STD
 * 839F  4F  CLRA
 * 83A0  F6 02 3E  LDAB
 * 83A3  F3 02 4E  ADDD
 * 83A6  24 03  BCC
 * 83A8  CC FF FF  LDD
 * 83AB  FD 02 4E  STD
 * 83AE  FD 02 54  STD
 */
