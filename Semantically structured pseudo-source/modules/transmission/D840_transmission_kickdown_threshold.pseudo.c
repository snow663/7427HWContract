/* BMHM $31 — $D840–$D8A6.
 * Keep the selected kickdown scalar, normal descriptor floor and separate cold corrections.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_kickdown_threshold_D840() {
LD840: push8(B);
LD841: A=clear8();
LD842: push8(A);
LD843: push8(A);
LD844: push8(A);
LD845: X=nzv16(read16(u16(Y+0x02)));
LD848: X=u16(X+B);
LD849: X=u16(X+B);
LD84A: X=nzv16(read16(X));
LD84C: if (Z) goto LD855;
LD84E: A=nzv8(read8(X));
LD850: A=sub8(A,0x80);
LD852: X=u16(SP+1);
LD853: write8(X,nzv8(A));
LD855: X=nzv16(read16(u16(Y+0x08)));
LD858: X=u16(X+B);
LD859: X=u16(X+B);
LD85A: X=nzv16(read16(X));
LD85C: if (Z) goto LD865;
LD85E: A=nzv8(read8(X));
LD860: A=sub8(A,0x80);
LD862: X=u16(SP+1);
LD863: write8(u16(X+0x02),nzv8(A));
LD865: X=nzv16(read16(u16(Y+0x06)));
LD868: A=nzv8(read8(0x0080));
LD86A: call_resident(0xD8FE,0xD86D);
LD86D: if (C) goto LD874;
LD86F: A=nzv8(read8(X));
LD871: X=u16(SP+1);
LD872: write8(u16(X+0x01),nzv8(A));
LD874: X=nzv16(read16(Y));
LD877: A=nzv8(read8(0x0081));
LD879: call_resident(0xD8FE,0xD87C);
LD87C: A=nzv8(0x00);
LD87E: if (!C) goto LD885;
LD880: B=pull8();
LD881: B=pull8();
LD882: B=pull8();
LD883: goto LD8A5;
LD885: A=nzv8(read8(X));
LD887: B=clear8();
LD888: swap(D,X);
LD889: A=pull8();
LD88A: B=clear8();
LD88B: call_resident(0xD980,0xD88E);
LD88E: X=nzv16(read16(u16(Y+0x04)));
LD891: call_resident(0xD92E,0xD894);
LD894: swap(D,X);
LD895: A=pull8();
LD896: B=clear8();
LD897: swap(D,X);
LD898: B=nzv8(A);
LD899: A=pull8();
LD89A: push8(B);
LD89B: B=clear8();
LD89C: call_resident(0xD980,0xD89F);
LD89F: B=pull8();
LD8A0: sub8(A,B);
LD8A1: if (!C) goto LD8A5;
LD8A3: A=nzv8(B);
LD8A4: C=0;
LD8A5: B=pull8();
LD8A6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D840  37  PSHB
 * D841  4F  CLRA
 * D842  36  PSHA
 * D843  36  PSHA
 * D844  36  PSHA
 * D845  CD EE 02  LDX
 * D848  3A  ABX
 * D849  3A  ABX
 * D84A  EE 00  LDX
 * D84C  27 07  BEQ
 * D84E  A6 00  LDAA
 * D850  80 80  SUBA
 * D852  30  TSX
 * D853  A7 00  STAA
 * D855  CD EE 08  LDX
 * D858  3A  ABX
 * D859  3A  ABX
 * D85A  EE 00  LDX
 * D85C  27 07  BEQ
 * D85E  A6 00  LDAA
 * D860  80 80  SUBA
 * D862  30  TSX
 * D863  A7 02  STAA
 * D865  CD EE 06  LDX
 * D868  96 80  LDAA
 * D86A  BD D8 FE  JSR
 * D86D  25 05  BCS
 * D86F  A6 00  LDAA
 * D871  30  TSX
 * D872  A7 01  STAA
 * D874  CD EE 00  LDX
 * D877  96 81  LDAA
 * D879  BD D8 FE  JSR
 * D87C  86 00  LDAA
 * D87E  24 05  BCC
 * D880  33  PULB
 * D881  33  PULB
 * D882  33  PULB
 * D883  20 20  BRA
 * D885  A6 00  LDAA
 * D887  5F  CLRB
 * D888  8F  XGDX
 * D889  32  PULA
 * D88A  5F  CLRB
 * D88B  BD D9 80  JSR
 * D88E  CD EE 04  LDX
 * D891  BD D9 2E  JSR
 * D894  8F  XGDX
 * D895  32  PULA
 * D896  5F  CLRB
 * D897  8F  XGDX
 * D898  16  TAB
 * D899  32  PULA
 * D89A  37  PSHB
 * D89B  5F  CLRB
 * D89C  BD D9 80  JSR
 * D89F  33  PULB
 * D8A0  11  CBA
 * D8A1  24 02  BCC
 * D8A3  17  TBA
 * D8A4  0C  CLC
 * D8A5  33  PULB
 * D8A6  39  RTS
 */
