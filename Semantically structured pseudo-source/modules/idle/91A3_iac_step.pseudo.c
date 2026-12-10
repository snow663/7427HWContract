/* BMHM $31 — IAC count and ring step, $91A3–$920D.
 * $7B6D pushes $7B70. The step writes the shared RAM output shadow; the
 * caller then masks interrupts and starts the current ADC acquisition.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state iac_step_91A3() {
    // High battery clears enable. Low-limit rejection keeps its prior value.
L91A3: B=nzv8(read8(0x000A));
L91A5: A=nzv8(read8(0x00A7));
L91A7: sub8(A,0xA9);
L91A9: if (C || Z) goto L91AF;
L91AB: B=nzv8(B & 0xEF);
L91AD: goto L91B8;
L91AF: if (read8(0x0044) & 0x10) goto L91BD;
L91B3: sub8(A,read8(0x4EB6));
L91B6: if (!C && !Z) goto L91BD;
L91B8: write8(0x003E,nzv8(read8(0x003E) | 0x04));
L91BB: goto L9200;

    // Preserve the position comparison carry across the reset/phase gates.
L91BD: write8(0x003E,nzv8(read8(0x003E) & 0xFB));
L91C0: B=nzv8(B | 0x10);
L91C2: A=nzv8(read8(0x0007));
L91C4: sub8(A,read8(0x0008));
L91C6: if (!Z) goto L91CC;
L91C8: B=nzv8(B & 0xFE);
L91CA: goto L9200;
L91CC: if (!(read8(0x0009) & 0x01)) goto L91D4;
L91D0: if ((read8(0x0002) & 0x03) == 0x03) goto L9200;
L91D4: if (!C) goto L91DF;

    // A change of direction updates the bit on this call without a count step.
L91D6: B=nzv8(B & 0xFE);
L91D8: if (read8(0x000A) & 0x01) goto L9200;
L91DC: A=inc8(A);
L91DD: goto L91E6;
L91DF: B=nzv8(B | 0x01);
L91E1: if (!(read8(0x000A) & 0x01)) goto L9200;
L91E5: A=dec8(A);
L91E6: write8(0x0007,nzv8(A));

    // Read the retained ring separately for all-set and all-clear tests.
L91E8: if ((read8(0x000A) & 0x0C) == 0x0C) goto L91F6;
L91EC: if (!(read8(0x000A) & 0x0C)) goto L91F6;
L91F0: nzv8(B & 0x01);
L91F2: if (!Z) goto L91FA;
L91F4: goto L91FE;
L91F6: nzv8(B & 0x01);
L91F8: if (!Z) goto L91FE;
L91FA: B=nzv8(B ^ 0x04);
L91FC: goto L9200;
L91FE: B=nzv8(B ^ 0x08);

    // Commit mode before SEI, then merge the register copy into live shadow.
L9200: write8(0x000A,nzv8(B));
L9202: I=1;
L9203: A=nzv8(read8(0x004C));
L9205: A=nzv8(A & 0xE3);
L9207: B=nzv8(B & 0x1C);
L9209: A=add8(A,B);
L920A: write8(0x004C,nzv8(A));
L920C: cli_with_admission_rule();
L920D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 91A3  D6 0A  LDAB
 * 91A5  96 A7  LDAA
 * 91A7  81 A9  CMPA
 * 91A9  23 04  BLS
 * 91AB  C4 EF  ANDB
 * 91AD  20 09  BRA
 * 91AF  12 44 10 0A  BRSET
 * 91B3  B1 4E B6  CMPA
 * 91B6  22 05  BHI
 * 91B8  14 3E 04  BSET
 * 91BB  20 43  BRA
 * 91BD  15 3E 04  BCLR
 * 91C0  CA 10  ORAB
 * 91C2  96 07  LDAA
 * 91C4  91 08  CMPA
 * 91C6  26 04  BNE
 * 91C8  C4 FE  ANDB
 * 91CA  20 34  BRA
 * 91CC  13 09 01 04  BRCLR
 * 91D0  12 02 03 2C  BRSET
 * 91D4  24 09  BCC
 * 91D6  C4 FE  ANDB
 * 91D8  12 0A 01 24  BRSET
 * 91DC  4C  INCA
 * 91DD  20 07  BRA
 * 91DF  CA 01  ORAB
 * 91E1  13 0A 01 1B  BRCLR
 * 91E5  4A  DECA
 * 91E6  97 07  STAA
 * 91E8  12 0A 0C 0A  BRSET
 * 91EC  13 0A 0C 06  BRCLR
 * 91F0  C5 01  BITB
 * 91F2  26 06  BNE
 * 91F4  20 08  BRA
 * 91F6  C5 01  BITB
 * 91F8  26 04  BNE
 * 91FA  C8 04  EORB
 * 91FC  20 02  BRA
 * 91FE  C8 08  EORB
 * 9200  D7 0A  STAB
 * 9202  0F  SEI
 * 9203  96 4C  LDAA
 * 9205  84 E3  ANDA
 * 9207  C4 1C  ANDB
 * 9209  1B  ABA
 * 920A  97 4C  STAA
 * 920C  0E  CLI
 * 920D  39  RTS
 */
