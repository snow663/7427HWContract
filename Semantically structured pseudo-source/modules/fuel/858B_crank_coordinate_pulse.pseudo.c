/* BMHM $31 — $858B–$8612.
 * 858B returns the crank period coordinate. The separate 85B2 entry stages
 * its pulse in a native stack word through the gain calls and removes it
 * before the overflow-gated TPS gain path.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state crank_coordinate_pulse_858B() {
L858B: X=nzv16(read16(0x3FC0));
L858E: A=nzv8(read8(0x4141));
L8591: B=nzv8(0x20);
L8593: D=u16(A*B); C=bit(D,7);
L8594: A=nzv8(B);
L8595: if (Z) goto L859E;
L8597: push16(X);
L8598: X=u16(SP+1);
L8599: call_resident(0xF550,0x859C);
L859C: X=pull16();
L859D: swap(D,X);
L859E: sub16(X,0x0000);
L85A1: if (!C && !Z) goto L85A6;
L85A3: A=clear8();
L85A4: goto L85B1;
L85A6: D=nzv16(0x0266);
L85A9: fdiv();
L85AA: swap(D,X);
L85AB: sub8(A,0x7F);
L85AD: if (C || Z) goto L85B1;
L85AF: A=nzv8(0x7F);
L85B1: PC=pull16(); transfer(PC);
}

machine_state crank_pulse_85B2() {
L85B2: A=nzv8(read8(0x0006));
L85B4: X=nzv16(0x4D9C);
L85B7: call_resident(0xF4C1,0x85BA);
L85BA: X=nzv16(0x4D9A);
L85BD: call_resident(0xF550,0x85C0);
L85C0: push8(B);
L85C1: push8(A);
L85C2: A=nzv8(read8(0x02CE));
L85C5: sub8(A,read8(0x4D95));
L85C8: if (C || Z) goto L85E1;
L85CA: call_resident(0x858B,0x85CD);
L85CD: X=nzv16(0x4DAD);
L85D0: if (!(read8(0x0004) & 0x10)) goto L85D7;
L85D4: X=nzv16(0x4DB6);
L85D7: call_resident(0xF4C1,0x85DA);
L85DA: X=u16(SP+1);
L85DB: call_resident(0xF550,0x85DE);
L85DE: X=pull16();
L85DF: push8(B);
L85E0: push8(A);
L85E1: A=nzv8(read8(0x01CC));
L85E4: B=nzv8(0x60);
L85E6: X=nzv16(0x4DBF);
L85E9: call_resident(0xF4BD,0x85EC);
L85EC: X=u16(SP+1);
L85ED: call_resident(0xF550,0x85F0);
L85F0: X=pull16();
L85F1: D=asld(D);
L85F2: if (!C) goto L85F7;
L85F4: D=nzv16(0xFFFF);
L85F7: if (C) goto L8612;
L85F9: push8(B);
L85FA: push8(A);
L85FB: A=nzv8(read8(0x01D9));
L85FE: X=nzv16(0x4DC3);
L8601: call_resident(0xF4B6,0x8604);
L8604: X=u16(SP+1);
L8605: call_resident(0xF550,0x8608);
L8608: X=pull16();
L8609: D=asld(D);
L860A: if (C) goto L860F;
L860C: D=asld(D);
L860D: if (!C) goto L8612;
L860F: D=nzv16(0xFFFF);
L8612: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 858B  FE 3F C0  LDX
 * 858E  B6 41 41  LDAA
 * 8591  C6 20  LDAB
 * 8593  3D  MUL
 * 8594  17  TBA
 * 8595  27 07  BEQ
 * 8597  3C  PSHX
 * 8598  30  TSX
 * 8599  BD F5 50  JSR
 * 859C  38  PULX
 * 859D  8F  XGDX
 * 859E  8C 00 00  CPX
 * 85A1  22 03  BHI
 * 85A3  4F  CLRA
 * 85A4  20 0B  BRA
 * 85A6  CC 02 66  LDD
 * 85A9  03  FDIV
 * 85AA  8F  XGDX
 * 85AB  81 7F  CMPA
 * 85AD  23 02  BLS
 * 85AF  86 7F  LDAA
 * 85B1  39  RTS
 * 85B2  96 06  LDAA
 * 85B4  CE 4D 9C  LDX
 * 85B7  BD F4 C1  JSR
 * 85BA  CE 4D 9A  LDX
 * 85BD  BD F5 50  JSR
 * 85C0  37  PSHB
 * 85C1  36  PSHA
 * 85C2  B6 02 CE  LDAA
 * 85C5  B1 4D 95  CMPA
 * 85C8  23 17  BLS
 * 85CA  BD 85 8B  JSR
 * 85CD  CE 4D AD  LDX
 * 85D0  13 04 10 03  BRCLR
 * 85D4  CE 4D B6  LDX
 * 85D7  BD F4 C1  JSR
 * 85DA  30  TSX
 * 85DB  BD F5 50  JSR
 * 85DE  38  PULX
 * 85DF  37  PSHB
 * 85E0  36  PSHA
 * 85E1  B6 01 CC  LDAA
 * 85E4  C6 60  LDAB
 * 85E6  CE 4D BF  LDX
 * 85E9  BD F4 BD  JSR
 * 85EC  30  TSX
 * 85ED  BD F5 50  JSR
 * 85F0  38  PULX
 * 85F1  05  ASLD
 * 85F2  24 03  BCC
 * 85F4  CC FF FF  LDD
 * 85F7  25 19  BCS
 * 85F9  37  PSHB
 * 85FA  36  PSHA
 * 85FB  B6 01 D9  LDAA
 * 85FE  CE 4D C3  LDX
 * 8601  BD F4 B6  JSR
 * 8604  30  TSX
 * 8605  BD F5 50  JSR
 * 8608  38  PULX
 * 8609  05  ASLD
 * 860A  25 03  BCS
 * 860C  05  ASLD
 * 860D  24 03  BCC
 * 860F  CC FF FF  LDD
 * 8612  39  RTS
 */
