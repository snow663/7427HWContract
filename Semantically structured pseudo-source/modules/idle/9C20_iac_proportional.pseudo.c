/* BMHM $31 — $9C20–$9C95.
 * Apply drive/overspeed VSS hysteresis and use the eight pointer words without decoding them as executable instructions.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_proportional_9C20() {
L9C20: if ((read8(0x0036) & 0x02) == 0x02) goto L9C30;
L9C24: X=nzv16(0x4FCC);
L9C27: if ((read8(0x0036) & 0x80) == 0) goto L9C70;
L9C2B: X=nzv16(0x4FD7);
L9C2E: goto L9C70;
L9C30: B=clear8();
L9C31: if ((read8(0x0036) & 0x01) == 0) goto L9C37;
L9C35: B=add8(B,0x08);
L9C37: if ((read8(0x0036) & 0x08) == 0) goto L9C3D;
L9C3B: B=add8(B,0x04);
L9C3D: if ((read8(0x0036) & 0x80) == 0) goto L9C43;
L9C41: B=add8(B,0x02);
L9C43: X=nzv16(0x9C96);
L9C46: X=u16(X+B);
L9C47: X=nzv16(read16(X));
L9C49: if ((read8(0x0036) & 0x80) == 0) goto L9C70;
L9C4D: A=nzv8(read8(0x0284));
L9C50: sub8(A,read8(0x4FC9));
L9C53: if (C) goto L9C5A;
L9C55: write8(0x0037,nzv8(read8(0x0037) | 0x40));
L9C58: goto L9C68;
L9C5A: sub8(A,read8(0x4FCA));
L9C5D: if (!C) goto L9C64;
L9C5F: write8(0x0037,nzv8(read8(0x0037) & 0xBF));
L9C62: goto L9C70;
L9C64: if ((read8(0x0037) & 0x40) == 0) goto L9C70;
L9C68: A=nzv8(read8(0x4FCB));
L9C6B: sub8(A,read8(0x0858));
L9C6E: if (C || Z) goto L9C73;
L9C70: A=nzv8(read8(0x0858));
L9C73: sub8(A,0x28);
L9C75: if (C || Z) goto L9C7B;
L9C77: A=nzv8(0xA0);
L9C79: goto L9C8F;
L9C7B: A=asl8(A);
L9C7C: sub8(A,0x20);
L9C7E: if (C || Z) goto L9C84;
L9C80: A=add8(A,0x50);
L9C82: goto L9C8F;
L9C84: A=asl8(A);
L9C85: sub8(A,0x10);
L9C87: if (C || Z) goto L9C8D;
L9C89: A=add8(A,0x30);
L9C8B: goto L9C8F;
L9C8D: A=asl8(A);
L9C8E: A=asl8(A);
L9C8F: call_resident(0xF4C1,0x9C92);
L9C92: write8(0x086D,nzv8(A));
L9C95: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9C20  12 36 02 0C  BRSET
 * 9C24  CE 4F CC  LDX
 * 9C27  13 36 80 45  BRCLR
 * 9C2B  CE 4F D7  LDX
 * 9C2E  20 40  BRA
 * 9C30  5F  CLRB
 * 9C31  13 36 01 02  BRCLR
 * 9C35  CB 08  ADDB
 * 9C37  13 36 08 02  BRCLR
 * 9C3B  CB 04  ADDB
 * 9C3D  13 36 80 02  BRCLR
 * 9C41  CB 02  ADDB
 * 9C43  CE 9C 96  LDX
 * 9C46  3A  ABX
 * 9C47  EE 00  LDX
 * 9C49  13 36 80 23  BRCLR
 * 9C4D  B6 02 84  LDAA
 * 9C50  B1 4F C9  CMPA
 * 9C53  25 05  BCS
 * 9C55  14 37 40  BSET
 * 9C58  20 0E  BRA
 * 9C5A  B1 4F CA  CMPA
 * 9C5D  24 05  BCC
 * 9C5F  15 37 40  BCLR
 * 9C62  20 0C  BRA
 * 9C64  13 37 40 08  BRCLR
 * 9C68  B6 4F CB  LDAA
 * 9C6B  B1 08 58  CMPA
 * 9C6E  23 03  BLS
 * 9C70  B6 08 58  LDAA
 * 9C73  81 28  CMPA
 * 9C75  23 04  BLS
 * 9C77  86 A0  LDAA
 * 9C79  20 14  BRA
 * 9C7B  48  ASLA
 * 9C7C  81 20  CMPA
 * 9C7E  23 04  BLS
 * 9C80  8B 50  ADDA
 * 9C82  20 0B  BRA
 * 9C84  48  ASLA
 * 9C85  81 10  CMPA
 * 9C87  23 04  BLS
 * 9C89  8B 30  ADDA
 * 9C8B  20 02  BRA
 * 9C8D  48  ASLA
 * 9C8E  48  ASLA
 * 9C8F  BD F4 C1  JSR
 * 9C92  B7 08 6D  STAA
 * 9C95  39  RTS
 */
