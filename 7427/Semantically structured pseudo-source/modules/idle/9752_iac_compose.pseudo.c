/* BMHM $31 — $9752–$983A.
 * Apply ordered limits and compute acceleration enrichment from the base composite before follower, DFCO and BARO.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_compose_9752() {
L9752: D=nzv16(read16(0x0862));
L9755: D=add16(D,read16(0x0871));
L9758: if (!C) goto L975D;
L975A: D=nzv16(0xFFFF);
L975D: if ((read8(0x0036) & 0x80) == 0x80) goto L976B;
L9761: A=add8(A,read8(0x086D));
L9764: if (!C) goto L9772;
L9766: D=nzv16(0xFFFF);
L9769: goto L9772;
L976B: A=sub8(A,read8(0x086D));
L976E: if (!C) goto L9772;
L9770: A=clear8();
L9771: B=clear8();
L9772: if ((read8(0x0037) & 0x80) == 0) goto L9780;
L9776: A=add8(A,read8(0x0870));
L9779: if (!C) goto L9787;
L977B: D=nzv16(0xFFFF);
L977E: goto L9787;
L9780: A=sub8(A,read8(0x0870));
L9783: if (!C) goto L9787;
L9785: A=clear8();
L9786: B=clear8();
L9787: A=add8(A,read8(0x086B));
L978A: if (C) goto L9791;
L978C: A=add8(A,read8(0x087B));
L978F: if (!C) goto L9794;
L9791: D=nzv16(0xFFFF);
L9794: test8(read8(0x0876));
L9797: if (Z) goto L97AE;
L9799: if ((read8(0x0036) & 0x01) == 0) goto L97A7;
L979D: A=add8(A,read8(0x0876));
L97A0: if (!C) goto L97AE;
L97A2: D=nzv16(0xFFFF);
L97A5: goto L97AE;
L97A7: A=sub8(A,read8(0x0876));
L97AA: if (!C) goto L97AE;
L97AC: A=clear8();
L97AD: B=clear8();
L97AE: A=add8(A,read8(0x0879));
L97B1: if (!C) goto L97B6;
L97B3: D=nzv16(0xFFFF);
L97B6: X=nzv16(read16(0x087D));
L97B9: write16(0x087D,nzv16(D));
L97BC: push8(A);
L97BD: A=nzv8(read8(0x01D9));
L97C0: sub8(A,read8(0x50A9));
L97C3: A=pull8();
L97C4: if (!C) goto L97D2;
L97C6: push16(X);
L97C7: X=u16(SP+1);
L97C8: D=sub16(D,read16(X));
L97CA: X=pull16();
L97CB: if (C) goto L97D2;
L97CD: sub8(A,read8(0x50A8));
L97D0: if (!C) goto L97D5;
L97D2: A=clear8();
L97D3: goto L97E3;
L97D5: D=asld(D);
L97D6: if (C) goto L97DB;
L97D8: D=asld(D);
L97D9: if (!C) goto L97DD;
L97DB: A=nzv8(0xFF);
L97DD: X=nzv16(0x50A2);
L97E0: call_resident(0xF4B6,0x97E3);
L97E3: write8(0x087F,nzv8(A));
L97E6: D=nzv16(read16(0x087D));
L97E9: A=add8(A,read8(0x0880));
L97EC: if (!C) goto L97F3;
L97EE: D=nzv16(0xFFFF);
L97F1: goto L9830;
L97F3: if ((read8(0x0046) & 0x08) == 0) goto L981A;
L97F7: push8(B);
L97F8: push8(A);
L97F9: X=nzv16(0x50AD);
L97FC: A=nzv8(read8(0x0062));
L97FE: call_resident(0xF4C1,0x9801);
L9801: A=sub8(A,read8(0x50AC));
L9804: if (C) goto L980B;
L9806: write8(0x0038,nzv8(read8(0x0038) & 0xDF));
L9809: goto L980F;
L980B: write8(0x0038,nzv8(read8(0x0038) | 0x20));
L980E: A=neg8(A);
L980F: write8(0x0887,nzv8(A));
L9812: A=nzv8(read8(0x50BF));
L9815: write8(0x0888,nzv8(A));
L9818: A=pull8();
L9819: B=pull8();
L981A: if ((read8(0x0038) & 0x20) == 0x20) goto L9828;
L981E: A=add8(A,read8(0x0887));
L9821: if (!C) goto L9830;
L9823: D=nzv16(0xFFFF);
L9826: goto L9830;
L9828: A=sub8(A,read8(0x0887));
L982B: if (!C) goto L9830;
L982D: D=nzv16(0x0000);
L9830: if ((read8(0x003D) & 0x20) == 0) transfer(0x983D);
L9834: sub16(D,read16(0x50AA));
L9838: if (C || Z) transfer(0x983D);
L983A: D=nzv16(read16(0x50AA));
    transfer(0x983D); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 9752  FC 08 62  LDD
 * 9755  F3 08 71  ADDD
 * 9758  24 03  BCC
 * 975A  CC FF FF  LDD
 * 975D  12 36 80 0A  BRSET
 * 9761  BB 08 6D  ADDA
 * 9764  24 0C  BCC
 * 9766  CC FF FF  LDD
 * 9769  20 07  BRA
 * 976B  B0 08 6D  SUBA
 * 976E  24 02  BCC
 * 9770  4F  CLRA
 * 9771  5F  CLRB
 * 9772  13 37 80 0A  BRCLR
 * 9776  BB 08 70  ADDA
 * 9779  24 0C  BCC
 * 977B  CC FF FF  LDD
 * 977E  20 07  BRA
 * 9780  B0 08 70  SUBA
 * 9783  24 02  BCC
 * 9785  4F  CLRA
 * 9786  5F  CLRB
 * 9787  BB 08 6B  ADDA
 * 978A  25 05  BCS
 * 978C  BB 08 7B  ADDA
 * 978F  24 03  BCC
 * 9791  CC FF FF  LDD
 * 9794  7D 08 76  TST
 * 9797  27 15  BEQ
 * 9799  13 36 01 0A  BRCLR
 * 979D  BB 08 76  ADDA
 * 97A0  24 0C  BCC
 * 97A2  CC FF FF  LDD
 * 97A5  20 07  BRA
 * 97A7  B0 08 76  SUBA
 * 97AA  24 02  BCC
 * 97AC  4F  CLRA
 * 97AD  5F  CLRB
 * 97AE  BB 08 79  ADDA
 * 97B1  24 03  BCC
 * 97B3  CC FF FF  LDD
 * 97B6  FE 08 7D  LDX
 * 97B9  FD 08 7D  STD
 * 97BC  36  PSHA
 * 97BD  B6 01 D9  LDAA
 * 97C0  B1 50 A9  CMPA
 * 97C3  32  PULA
 * 97C4  24 0C  BCC
 * 97C6  3C  PSHX
 * 97C7  30  TSX
 * 97C8  A3 00  SUBD
 * 97CA  38  PULX
 * 97CB  25 05  BCS
 * 97CD  B1 50 A8  CMPA
 * 97D0  24 03  BCC
 * 97D2  4F  CLRA
 * 97D3  20 0E  BRA
 * 97D5  05  ASLD
 * 97D6  25 03  BCS
 * 97D8  05  ASLD
 * 97D9  24 02  BCC
 * 97DB  86 FF  LDAA
 * 97DD  CE 50 A2  LDX
 * 97E0  BD F4 B6  JSR
 * 97E3  B7 08 7F  STAA
 * 97E6  FC 08 7D  LDD
 * 97E9  BB 08 80  ADDA
 * 97EC  24 05  BCC
 * 97EE  CC FF FF  LDD
 * 97F1  20 3D  BRA
 * 97F3  13 46 08 23  BRCLR
 * 97F7  37  PSHB
 * 97F8  36  PSHA
 * 97F9  CE 50 AD  LDX
 * 97FC  96 62  LDAA
 * 97FE  BD F4 C1  JSR
 * 9801  B0 50 AC  SUBA
 * 9804  25 05  BCS
 * 9806  15 38 20  BCLR
 * 9809  20 04  BRA
 * 980B  14 38 20  BSET
 * 980E  40  NEGA
 * 980F  B7 08 87  STAA
 * 9812  B6 50 BF  LDAA
 * 9815  B7 08 88  STAA
 * 9818  32  PULA
 * 9819  33  PULB
 * 981A  12 38 20 0A  BRSET
 * 981E  BB 08 87  ADDA
 * 9821  24 0D  BCC
 * 9823  CC FF FF  LDD
 * 9826  20 08  BRA
 * 9828  B0 08 87  SUBA
 * 982B  24 03  BCC
 * 982D  CC 00 00  LDD
 * 9830  13 3D 20 09  BRCLR
 * 9834  1A B3 50 AA  CPD
 * 9838  23 03  BLS
 * 983A  FC 50 AA  LDD
 */
