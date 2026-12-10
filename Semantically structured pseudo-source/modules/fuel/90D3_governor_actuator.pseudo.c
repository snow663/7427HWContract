/* BMHM $31 — $90D3–$9166.
 * Keep fresh error and throttle reads around both curve calls. Positive and
 * negative duty corrections saturate differently. Target FF clears the
 * integrator after duty calculation; the output gate precedes override.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state governor_actuator_90D3() {
L90D3: B=nzv8(read8(0x0299));
L90D6: B=sub8(B,read8(0x01D9));
L90D9: if (!C) goto L90DC;
L90DB: B=neg8(B);
L90DC: write8(0x029A,nzv8(B));
L90DF: X=nzv16(0x50FF);
L90E2: A=nzv8(read8(0x029A));
L90E5: call_resident(0xF4B6,0x90E8);
L90E8: B=nzv8(read8(0x029A));
L90EB: D=u16(A*B); C=bit(D,7);
L90EC: D=asld(D);
L90ED: if (C) goto L90F2;
L90EF: D=asld(D);
L90F0: if (!C) goto L90F5;
L90F2: D=nzv16(0xFFFF);
L90F5: write16(0x0295,nzv16(D));
L90F8: X=nzv16(0x5109);
L90FB: A=nzv8(read8(0x029A));
L90FE: call_resident(0xF4B6,0x9101);
L9101: B=nzv8(read8(0x029A));
L9104: D=u16(A*B); C=bit(D,7);
L9105: write16(0x0297,nzv16(D));
L9108: swap(D,X);
L9109: A=nzv8(read8(0x0299));
L910C: sub8(A,read8(0x01D9));
L910F: swap(D,X);
L9110: if (!C) goto L912B;
L9112: D=add16(D,read16(0x0288));
L9115: if (!C) goto L911A;
L9117: D=nzv16(0xFF00);
L911A: write16(0x0288,nzv16(D));
L911D: D=add16(D,read16(0x0295));
L9120: if (C) goto L9127;
L9122: D=add16(D,0x0080);
L9125: if (!C) goto L913E;
L9127: A=nzv8(0xFF);
L9129: goto L913E;
L912B: D=nzv16(read16(0x0288));
L912E: D=sub16(D,read16(0x0297));
L9131: if (!C) goto L9135;
L9133: A=clear8();
L9134: B=clear8();
L9135: write16(0x0288,nzv16(D));
L9138: D=sub16(D,read16(0x0295));
L913B: if (!C) goto L9122;
L913D: A=clear8();
L913E: B=nzv8(read8(0x0299));
L9141: sub8(B,0xFF);
L9143: if (!Z) goto L914B;
L9145: X=nzv16(0x0000);
L9148: write16(0x0288,nzv16(X));
L914B: B=nzv8(A);
L914C: if (!(read8(0x0051) & 0x10)) goto L9153;
L9150: B=clear8();
L9151: goto L9161;
L9153: if (!(read8(0x003B) & 0x10)) goto L9161;
L9157: A=nzv8(read8(0x0393));
L915A: nzv8(A & 0x01);
L915C: if (Z) goto L9161;
L915E: B=nzv8(read8(0x0394));
L9161: A=nzv8(0x1F);
L9163: write16(0x306C,nzv16(D));
L9166: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 90D3  F6 02 99  LDAB
 * 90D6  F0 01 D9  SUBB
 * 90D9  24 01  BCC
 * 90DB  50  NEGB
 * 90DC  F7 02 9A  STAB
 * 90DF  CE 50 FF  LDX
 * 90E2  B6 02 9A  LDAA
 * 90E5  BD F4 B6  JSR
 * 90E8  F6 02 9A  LDAB
 * 90EB  3D  MUL
 * 90EC  05  ASLD
 * 90ED  25 03  BCS
 * 90EF  05  ASLD
 * 90F0  24 03  BCC
 * 90F2  CC FF FF  LDD
 * 90F5  FD 02 95  STD
 * 90F8  CE 51 09  LDX
 * 90FB  B6 02 9A  LDAA
 * 90FE  BD F4 B6  JSR
 * 9101  F6 02 9A  LDAB
 * 9104  3D  MUL
 * 9105  FD 02 97  STD
 * 9108  8F  XGDX
 * 9109  B6 02 99  LDAA
 * 910C  B1 01 D9  CMPA
 * 910F  8F  XGDX
 * 9110  24 19  BCC
 * 9112  F3 02 88  ADDD
 * 9115  24 03  BCC
 * 9117  CC FF 00  LDD
 * 911A  FD 02 88  STD
 * 911D  F3 02 95  ADDD
 * 9120  25 05  BCS
 * 9122  C3 00 80  ADDD
 * 9125  24 17  BCC
 * 9127  86 FF  LDAA
 * 9129  20 13  BRA
 * 912B  FC 02 88  LDD
 * 912E  B3 02 97  SUBD
 * 9131  24 02  BCC
 * 9133  4F  CLRA
 * 9134  5F  CLRB
 * 9135  FD 02 88  STD
 * 9138  B3 02 95  SUBD
 * 913B  24 E5  BCC
 * 913D  4F  CLRA
 * 913E  F6 02 99  LDAB
 * 9141  C1 FF  CMPB
 * 9143  26 06  BNE
 * 9145  CE 00 00  LDX
 * 9148  FF 02 88  STX
 * 914B  16  TAB
 * 914C  13 51 10 03  BRCLR
 * 9150  5F  CLRB
 * 9151  20 0E  BRA
 * 9153  13 3B 10 0A  BRCLR
 * 9157  B6 03 93  LDAA
 * 915A  85 01  BITA
 * 915C  27 03  BEQ
 * 915E  F6 03 94  LDAB
 * 9161  86 1F  LDAA
 * 9163  FD 30 6C  STD
 * 9166  39  RTS
 */
