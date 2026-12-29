/* BMHM $31 — $886F–$88CA.
 * Use equality stops and the retained update delay.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_integrator_886F() {
L886F: A=nzv8(read8(0x0046));
L8871: A=nzv8(A & 0x02);
L8873: B=nzv8(read8(0x003E));
L8875: B=nzv8(B & 0x40);
L8877: A=add8(A,B);
L8878: B=pull8();
L8879: if (Z) goto L887F;
L887B: sub8(A,0x42);
L887D: if (!Z) transfer(0x88CD);
L887F: A=nzv8(read8(0x0280));
L8882: A=asl8(A);
L8883: sub8(A,read8(0x4948));
L8886: if (!C && !Z) goto L888D;
L8888: clear_memory8(0x025F);
L888B: transfer(0x88CD);
L888D: A=nzv8(read8(0x025F));
L8890: sub8(A,read8(0x026B));
L8893: if (C) goto L8898;
L8895: A=clear8();
L8896: goto L8899;
L8898: A=inc8(A);
L8899: write8(0x025F,nzv8(A));
L889C: if (!Z) transfer(0x88CD);
L889E: A=nzv8(read8(0x020F));
L88A1: if ((read8(0x0046) & 0x02) == 0x02) goto L88B5;
L88A5: sub8(A,read8(0x4911));
L88A8: if (Z) goto L88CA;
L88AA: if ((read8(0x0052) & 0x80) == 0) goto L88B2;
L88AE: sub8(A,0x80);
L88B0: if (!C) goto L88CA;
L88B2: A=inc8(A);
L88B3: goto L88CA;
L88B5: X=nzv16(0x400B);
L88B8: if ((read8(X) & 0x08) == 0) goto L88C0;
L88BC: if ((read8(0x0044) & 0x02) == 0x02) transfer(0x88CD);
L88C0: sub8(A,read8(0x4910));
L88C3: if (Z) goto L88CA;
L88C5: if ((read8(0x003F) & 0x80) == 0x80) goto L88CA;
L88C9: A=dec8(A);
L88CA: write8(0x020F,nzv8(A));
    transfer(0x88CD); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 886F  96 46  LDAA
 * 8871  84 02  ANDA
 * 8873  D6 3E  LDAB
 * 8875  C4 40  ANDB
 * 8877  1B  ABA
 * 8878  33  PULB
 * 8879  27 04  BEQ
 * 887B  81 42  CMPA
 * 887D  26 4E  BNE
 * 887F  B6 02 80  LDAA
 * 8882  48  ASLA
 * 8883  B1 49 48  CMPA
 * 8886  22 05  BHI
 * 8888  7F 02 5F  CLR
 * 888B  20 40  BRA
 * 888D  B6 02 5F  LDAA
 * 8890  B1 02 6B  CMPA
 * 8893  25 03  BCS
 * 8895  4F  CLRA
 * 8896  20 01  BRA
 * 8898  4C  INCA
 * 8899  B7 02 5F  STAA
 * 889C  26 2F  BNE
 * 889E  B6 02 0F  LDAA
 * 88A1  12 46 02 10  BRSET
 * 88A5  B1 49 11  CMPA
 * 88A8  27 20  BEQ
 * 88AA  13 52 80 04  BRCLR
 * 88AE  81 80  CMPA
 * 88B0  24 18  BCC
 * 88B2  4C  INCA
 * 88B3  20 15  BRA
 * 88B5  CE 40 0B  LDX
 * 88B8  1F 00 08 04  BRCLR
 * 88BC  12 44 02 0D  BRSET
 * 88C0  B1 49 10  CMPA
 * 88C3  27 05  BEQ
 * 88C5  12 3F 80 01  BRSET
 * 88C9  4A  DECA
 * 88CA  B7 02 0F  STAA
 */
