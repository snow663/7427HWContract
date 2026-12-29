/* BMHM $31 — $86B0–$86F0.
 * Use raw oxygen versus center bounds, then the previous AFR-task sample.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_direction_86B0() {
L86B0: B=nzv8(read8(0x003E));
L86B2: A=nzv8(read8(0x026C));
L86B5: A=add8(A,read8(0x4947));
L86B8: if (C) goto L86BF;
L86BA: sub8(A,read8(0x01D5));
L86BD: if (C) goto L86D8;
L86BF: A=nzv8(read8(0x026C));
L86C2: A=sub8(A,read8(0x4947));
L86C5: if (C) goto L86CC;
L86C7: sub8(A,read8(0x01D5));
L86CA: if (!C && !Z) goto L86D4;
L86CC: A=nzv8(read8(0x01D5));
L86CF: sub8(A,read8(0x01D4));
L86D2: if (!C && !Z) goto L86D8;
L86D4: B=nzv8(B & 0xBF);
L86D6: goto L86DA;
L86D8: B=nzv8(B | 0x40);
L86DA: sub8(B,read8(0x003E));
L86DC: if (Z) goto L86E7;
L86DE: write8(0x0275,inc8(read8(0x0275)));
L86E1: write8(0x0043,nzv8(read8(0x0043) | 0x10));
L86E4: A=clear8();
L86E5: goto L86ED;
L86E7: A=nzv8(read8(0x027C));
L86EA: A=inc8(A);
L86EB: if (Z) goto L86F0;
L86ED: write8(0x027C,nzv8(A));
L86F0: write8(0x003E,nzv8(B));
    transfer(0x86F2); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 86B0  D6 3E  LDAB
 * 86B2  B6 02 6C  LDAA
 * 86B5  BB 49 47  ADDA
 * 86B8  25 05  BCS
 * 86BA  B1 01 D5  CMPA
 * 86BD  25 19  BCS
 * 86BF  B6 02 6C  LDAA
 * 86C2  B0 49 47  SUBA
 * 86C5  25 05  BCS
 * 86C7  B1 01 D5  CMPA
 * 86CA  22 08  BHI
 * 86CC  B6 01 D5  LDAA
 * 86CF  B1 01 D4  CMPA
 * 86D2  22 04  BHI
 * 86D4  C4 BF  ANDB
 * 86D6  20 02  BRA
 * 86D8  CA 40  ORAB
 * 86DA  D1 3E  CMPB
 * 86DC  27 09  BEQ
 * 86DE  7C 02 75  INC
 * 86E1  14 43 10  BSET
 * 86E4  4F  CLRA
 * 86E5  20 06  BRA
 * 86E7  B6 02 7C  LDAA
 * 86EA  4C  INCA
 * 86EB  27 03  BEQ
 * 86ED  B7 02 7C  STAA
 * 86F0  D7 3E  STAB
 */
