/* BMHM $31 — $983D–$989B.
 * Apply BARO and kicker scaling, then use the native byte-wrapped table delta to publish the target. Expose direct store and return entries.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_convert_983D() {
L983D: write16(0x0889,nzv16(D));
L9840: X=nzv16(0x4EA3);
L9843: A=nzv8(read8(0x01CC));
L9846: call_resident(0xF4A4,0x9849);
L9849: X=nzv16(0x0889);
L984C: call_resident(0xF550,0x984F);
L984F: D=asld(D);
L9850: if (!C) goto L9855;
L9852: D=nzv16(0xFFFF);
L9855: X=nzv16(0x4E8F);
L9858: if ((read8(X) & 0x04) == 0) goto L9880;
L985C: if ((read8(0x0037) & 0x04) == 0) goto L986C;
L9860: A=sub8(A,read8(0x50C8));
L9863: if (!C) goto L986C;
L9865: write8(0x0037,nzv8(read8(0x0037) | 0x08));
L9868: A=clear8();
L9869: B=clear8();
L986A: goto L9880;
L986C: swap(D,X);
L986D: push16(X);
L986E: push16(X);
L986F: X=u16(SP+1);
L9870: A=nzv8(read8(0x50C9));
L9873: call_resident(0xF550,0x9876);
L9876: X=pull16();
L9877: X=u16(SP+1);
L9878: D=add16(D,read16(X));
L987A: X=pull16();
L987B: if (!C) goto L9880;
L987D: D=nzv16(0xFFFF);
L9880: write16(0x088B,nzv16(D));
L9883: X=nzv16(0x4E92);
L9886: D=lsrd(D);
L9887: D=lsrd(D);
L9888: D=lsrd(D);
L9889: D=lsrd(D);
L988A: B=add8(B,0x00,C);
L988C: A=add8(A,0x00,C);
L988E: push8(B);
L988F: B=nzv8(A);
L9890: X=u16(X+B);
L9891: D=nzv16(read16(X));
L9893: A=sub8(A,B);
L9894: B=pull8();
L9895: A=neg8(A);
L9896: D=u16(A*B); C=bit(D,7);
L9897: A=add8(A,read8(X),C);
L9899: write8(0x0008,nzv8(A));
L989B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 983D  FD 08 89  STD
 * 9840  CE 4E A3  LDX
 * 9843  B6 01 CC  LDAA
 * 9846  BD F4 A4  JSR
 * 9849  CE 08 89  LDX
 * 984C  BD F5 50  JSR
 * 984F  05  ASLD
 * 9850  24 03  BCC
 * 9852  CC FF FF  LDD
 * 9855  CE 4E 8F  LDX
 * 9858  1F 00 04 24  BRCLR
 * 985C  13 37 04 0C  BRCLR
 * 9860  B0 50 C8  SUBA
 * 9863  24 07  BCC
 * 9865  14 37 08  BSET
 * 9868  4F  CLRA
 * 9869  5F  CLRB
 * 986A  20 14  BRA
 * 986C  8F  XGDX
 * 986D  3C  PSHX
 * 986E  3C  PSHX
 * 986F  30  TSX
 * 9870  B6 50 C9  LDAA
 * 9873  BD F5 50  JSR
 * 9876  38  PULX
 * 9877  30  TSX
 * 9878  E3 00  ADDD
 * 987A  38  PULX
 * 987B  24 03  BCC
 * 987D  CC FF FF  LDD
 * 9880  FD 08 8B  STD
 * 9883  CE 4E 92  LDX
 * 9886  04  LSRD
 * 9887  04  LSRD
 * 9888  04  LSRD
 * 9889  04  LSRD
 * 988A  C9 00  ADCB
 * 988C  89 00  ADCA
 * 988E  37  PSHB
 * 988F  16  TAB
 * 9890  3A  ABX
 * 9891  EC 00  LDD
 * 9893  10  SBA
 * 9894  33  PULB
 * 9895  40  NEGA
 * 9896  3D  MUL
 * 9897  A9 00  ADCA
 * 9899  97 08  STAA
 * 989B  39  RTS
 */
