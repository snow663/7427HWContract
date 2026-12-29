/* BMHM $31 — 989C..99C4;125 rooted starts.
 * Service override retains both published values. Four curve views feed an eight-bit sum. Battery and roughness truncate their products. The BLM count increment and adder are mutually exclusive on a given invocation.
 * Flags, register aliases and ordered bus operations follow contracts/machine_state.md.
 * ASL sets C from the old top bit, NZ from the result and V to N xor C.
 */
machine_state iac_desired_989C() {
L989C: if ((read8(0x38) & 0x40) == 0) goto L98A3;
L98A0: goto L99C4;
L98A3: A = nzv8(read8(0x0283));
L98A6: (void)sub8(A, 0xA0);
L98A8: if (C || Z) goto L98AF;
L98AA: A = sub8(A, 0xA0);
L98AC: A = asl8(A);
L98AD: A = add8(A, 0xA0, 0);

    /* Select the coolant curve for AC and range. */
L98AF: if ((read8(0x36) & 0x01) == 0) goto L98BF;
L98B3: X = nzv16(0x4F41);
L98B6: if ((read8(0x36) & 0x02) == 0) goto L98C9;
L98BA: X = nzv16(0x4F5F);
L98BD: goto L98C9;
L98BF: X = nzv16(0x4F32);
L98C2: if ((read8(0x36) & 0x02) == 0) goto L98C9;
L98C6: X = nzv16(0x4F50);
L98C9: call_resident(0xF4C1, 0x98CC);
L98CC: push8(A);
L98CD: B = nzv8(read8(0x4F84));
L98D0: B = sub8(B, read8(0xA7));
L98D2: if (C || Z) goto L98E3;
L98D4: A = nzv8(read8(0x4F85));
L98D7: D = u16(A * B); C = bit(D,7);
L98D8: (void)sub8(A, read8(0x4F86));
L98DB: if (C) goto L98E0;
L98DD: A = nzv8(read8(0x4F86));
L98E0: B = pull8();
L98E1: A = add8(A, B, 0);
L98E2: push8(A);
L98E3: B = nzv8(read8(0x0859));
L98E6: A = nzv8(read8(0x4F7D));
L98E9: D = u16(A * B); C = bit(D,7);
L98EA: (void)sub8(A, read8(0x4F83));
L98ED: if (C) goto L98F2;
L98EF: A = nzv8(read8(0x4F83));
L98F2: B = pull8();
L98F3: A = add8(A, B, 0);
L98F4: B = nzv8(read8(0x0247));
L98F7: (void)sub8(B, 0x10);
L98F9: if (C) goto L990A;
L98FB: B = nzv8(read8(0x0248));
L98FE: (void)sub8(B, read8(0x4F87));
L9901: if (!C) goto L990A;
L9903: B = nzv8(read8(0x06));
L9905: (void)sub8(B, read8(0x4F89));
L9908: if (!C && !Z) goto L990F;
L990A: clear_memory8(0x085B);
L990D: goto L993D;

    /* Use the old count to decide whether this invocation adds the BLM correction. */
L990F: B = nzv8(read8(0x085B));
L9912: (void)sub8(B, read8(0x4F88));
L9915: if (!C) goto L9922;
L9917: if ((read8(0x02) & 0xF0) == 0) goto L991D;
L991B: goto L993D;
L991D: write8(0x085B, inc8(read8(0x085B)));
L9920: goto L993D;
L9922: if ((read8(0x36) & 0x02) == 0x02) goto L9932;
L9926: B = nzv8(read8(0x4F8A));
L9929: if ((read8(0x36) & 0x01) == 0) goto L993C;
L992D: B = nzv8(read8(0x4F8B));
L9930: goto L993C;
L9932: B = nzv8(read8(0x4F8C));
L9935: if ((read8(0x36) & 0x01) == 0) goto L993C;
L9939: B = nzv8(read8(0x4F8D));
L993C: A = add8(A, B, 0);
L993D: push8(A);
L993E: A = nzv8(read8(0x085C));
L9941: if (Z) goto L994E;
L9943: if ((read8(0x36) & 0x02) == 0x02) goto L994E;
L9947: A = asl8(A);
L9948: B = nzv8(read8(0x4EBC));
L994B: D = u16(A * B); C = bit(D,7);
L994C: A = add8(A, 0x00, C);
L994E: B = pull8();
L994F: A = add8(A, B, 0);

    /* A falling base slews by one count before switch compensation. */
L9950: (void)sub8(A, read8(0x085F));
L9953: if (!C) goto L9959;
L9955: A = nzv8(read8(0x085F));
L9958: A = dec8(A);
L9959: write8(0x085F, nzv8(A));
L995C: X = nzv16(0x4E8F);
L995F: if ((read8(u16(X + 0x00)) & 0x10) == 0) goto L99A8;
L9963: B = nzv8(read8(0x4F8E));
L9966: if ((read8(0x36) & 0x02) == 0) goto L996D;
L996A: B = nzv8(read8(0x4F8F));
L996D: (void)sub8(A, B);
L996E: if (C) goto L9973;
L9970: A = clear8();
L9971: goto L999C;

    /* B holds the threshold across the PORTD read. Later reads of the published target and base are live. */
L9973: call_resident(0x9250, 0x9976);
L9976: if (C) goto L9988;
L9978: A = nzv8(read8(0x0860));
L997B: if (Z) goto L9983;
L997D: B = nzv8(read8(0x0861));
L9980: if (!Z) goto L9998;
L9982: A = dec8(A);
L9983: B = nzv8(read8(0x4F91));
L9986: goto L999F;
L9988: (void)sub8(B, read8(0x0857));
L998B: if (!C && !Z) goto L9990;
L998D: A = nzv8(B);
L998E: goto L99A8;
L9990: A = nzv8(read8(0x0860));
L9993: B = nzv8(read8(0x0861));
L9996: if (Z) goto L999B;
L9998: B = dec8(B);
L9999: goto L999F;
L999B: A = inc8(A);
L999C: B = nzv8(read8(0x4F90));
L999F: write8(0x0860, nzv8(A));
L99A2: A = add8(A, read8(0x085F), 0);
L99A5: write8(0x0861, nzv8(B));

    /* Publish desired speed; the stall selector uses a fresh context byte. */
L99A8: write8(0x0857, nzv8(A));
L99AB: X = nzv16(0x504D);
L99AE: B = nzv8(0x03);
L99B0: B = nzv8(B & read8(0x36));
L99B2: X = u16(X + B);
L99B3: B = nzv8(read8(0x4E8F));
L99B6: (void)nzv8(B & 0x80);
L99B8: if (Z) goto L99BE;
L99BA: A = nzv8(read8(u16(X + 0x00)));
L99BC: goto L99C1;
L99BE: B = nzv8(read8(u16(X + 0x00)));
L99C0: D = u16(A * B); C = bit(D,7);
L99C1: write8(0x0868, nzv8(A));
L99C4: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 989C  13 38 40 03  BRCLR
 * 98A0  7E 99 C4  JMP
 * 98A3  B6 02 83  LDAA
 * 98A6  81 A0  CMPA
 * 98A8  23 05  BLS
 * 98AA  80 A0  SUBA
 * 98AC  48  ASLA
 * 98AD  8B A0  ADDA
 * 98AF  13 36 01 0C  BRCLR
 * 98B3  CE 4F 41  LDX
 * 98B6  13 36 02 0F  BRCLR
 * 98BA  CE 4F 5F  LDX
 * 98BD  20 0A  BRA
 * 98BF  CE 4F 32  LDX
 * 98C2  13 36 02 03  BRCLR
 * 98C6  CE 4F 50  LDX
 * 98C9  BD F4 C1  JSR
 * 98CC  36  PSHA
 * 98CD  F6 4F 84  LDAB
 * 98D0  D0 A7  SUBB
 * 98D2  23 0F  BLS
 * 98D4  B6 4F 85  LDAA
 * 98D7  3D  MUL
 * 98D8  B1 4F 86  CMPA
 * 98DB  25 03  BCS
 * 98DD  B6 4F 86  LDAA
 * 98E0  33  PULB
 * 98E1  1B  ABA
 * 98E2  36  PSHA
 * 98E3  F6 08 59  LDAB
 * 98E6  B6 4F 7D  LDAA
 * 98E9  3D  MUL
 * 98EA  B1 4F 83  CMPA
 * 98ED  25 03  BCS
 * 98EF  B6 4F 83  LDAA
 * 98F2  33  PULB
 * 98F3  1B  ABA
 * 98F4  F6 02 47  LDAB
 * 98F7  C1 10  CMPB
 * 98F9  25 0F  BCS
 * 98FB  F6 02 48  LDAB
 * 98FE  F1 4F 87  CMPB
 * 9901  24 07  BCC
 * 9903  D6 06  LDAB
 * 9905  F1 4F 89  CMPB
 * 9908  22 05  BHI
 * 990A  7F 08 5B  CLR
 * 990D  20 2E  BRA
 * 990F  F6 08 5B  LDAB
 * 9912  F1 4F 88  CMPB
 * 9915  24 0B  BCC
 * 9917  13 02 F0 02  BRCLR
 * 991B  20 20  BRA
 * 991D  7C 08 5B  INC
 * 9920  20 1B  BRA
 * 9922  12 36 02 0C  BRSET
 * 9926  F6 4F 8A  LDAB
 * 9929  13 36 01 0F  BRCLR
 * 992D  F6 4F 8B  LDAB
 * 9930  20 0A  BRA
 * 9932  F6 4F 8C  LDAB
 * 9935  13 36 01 03  BRCLR
 * 9939  F6 4F 8D  LDAB
 * 993C  1B  ABA
 * 993D  36  PSHA
 * 993E  B6 08 5C  LDAA
 * 9941  27 0B  BEQ
 * 9943  12 36 02 07  BRSET
 * 9947  48  ASLA
 * 9948  F6 4E BC  LDAB
 * 994B  3D  MUL
 * 994C  89 00  ADCA
 * 994E  33  PULB
 * 994F  1B  ABA
 * 9950  B1 08 5F  CMPA
 * 9953  24 04  BCC
 * 9955  B6 08 5F  LDAA
 * 9958  4A  DECA
 * 9959  B7 08 5F  STAA
 * 995C  CE 4E 8F  LDX
 * 995F  1F 00 10 45  BRCLR
 * 9963  F6 4F 8E  LDAB
 * 9966  13 36 02 03  BRCLR
 * 996A  F6 4F 8F  LDAB
 * 996D  11  CBA
 * 996E  25 03  BCS
 * 9970  4F  CLRA
 * 9971  20 29  BRA
 * 9973  BD 92 50  JSR
 * 9976  25 10  BCS
 * 9978  B6 08 60  LDAA
 * 997B  27 06  BEQ
 * 997D  F6 08 61  LDAB
 * 9980  26 16  BNE
 * 9982  4A  DECA
 * 9983  F6 4F 91  LDAB
 * 9986  20 17  BRA
 * 9988  F1 08 57  CMPB
 * 998B  22 03  BHI
 * 998D  17  TBA
 * 998E  20 18  BRA
 * 9990  B6 08 60  LDAA
 * 9993  F6 08 61  LDAB
 * 9996  27 03  BEQ
 * 9998  5A  DECB
 * 9999  20 04  BRA
 * 999B  4C  INCA
 * 999C  F6 4F 90  LDAB
 * 999F  B7 08 60  STAA
 * 99A2  BB 08 5F  ADDA
 * 99A5  F7 08 61  STAB
 * 99A8  B7 08 57  STAA
 * 99AB  CE 50 4D  LDX
 * 99AE  C6 03  LDAB
 * 99B0  D4 36  ANDB
 * 99B2  3A  ABX
 * 99B3  F6 4E 8F  LDAB
 * 99B6  C5 80  BITB
 * 99B8  27 04  BEQ
 * 99BA  A6 00  LDAA
 * 99BC  20 03  BRA
 * 99BE  E6 00  LDAB
 * 99C0  3D  MUL
 * 99C1  B7 08 68  STAA
 * 99C4  39  RTS
 */
