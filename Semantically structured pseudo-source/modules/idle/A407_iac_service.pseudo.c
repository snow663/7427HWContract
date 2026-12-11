/* BMHM $31 — $A407–$A465.
 * Use the native service-frame escape for reset, direct position or kicker. Desired-RPM override returns to the controller.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_service_A407() {
LA407: if ((read8(0x0044) & 0x10) == 0x10) goto LA465;
LA40B: if ((read8(0x0009) & 0x01) == 0x01) goto LA465;
LA40F: B=nzv8(read8(0x0391));
LA412: nzv8(B & 0x20);
LA414: if (Z) goto LA41A;
LA416: X=pull16();
LA417: transfer(0xA3FA);
LA41A: B=nzv8(read8(0x0395));
LA41D: B=nzv8(B & 0x01);
LA41F: A=nzv8(read8(0x038F));
LA422: A=nzv8(A & 0x40);
LA424: A=add8(A,B);
LA425: if (Z) goto LA465;
LA427: sub8(A,0x41);
LA429: if (Z) goto LA465;
LA42B: nzv8(A & 0x01);
LA42D: if (Z) goto LA44B;
LA42F: A=nzv8(read8(0x0395));
LA432: nzv8(A & 0x02);
LA434: if (!Z) goto LA440;
LA436: write8(0x0036,nzv8(read8(0x0036) & 0xF3));
LA439: X=pull16();
LA43A: A=nzv8(read8(0x0396));
LA43D: transfer(0x9899);
LA440: A=nzv8(read8(0x0396));
LA443: write8(0x0857,nzv8(A));
LA446: write8(0x0038,nzv8(read8(0x0038) | 0x40));
LA449: goto LA465;
LA44B: X=pull16();
LA44C: A=nzv8(read8(0x0390));
LA44F: nzv8(A & 0x40);
LA451: if (Z) goto LA45C;
LA453: call_resident(0x923C,0xA456);
LA456: write8(0x0037,nzv8(read8(0x0037) | 0x04));
LA459: transfer(0x989B);
LA45C: call_resident(0x9222,0xA45F);
LA45F: write8(0x0037,nzv8(read8(0x0037) & 0xFB));
LA462: transfer(0x989B);
LA465: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * A407  12 44 10 5A  BRSET
 * A40B  12 09 01 56  BRSET
 * A40F  F6 03 91  LDAB
 * A412  C5 20  BITB
 * A414  27 04  BEQ
 * A416  38  PULX
 * A417  7E A3 FA  JMP
 * A41A  F6 03 95  LDAB
 * A41D  C4 01  ANDB
 * A41F  B6 03 8F  LDAA
 * A422  84 40  ANDA
 * A424  1B  ABA
 * A425  27 3E  BEQ
 * A427  81 41  CMPA
 * A429  27 3A  BEQ
 * A42B  85 01  BITA
 * A42D  27 1C  BEQ
 * A42F  B6 03 95  LDAA
 * A432  85 02  BITA
 * A434  26 0A  BNE
 * A436  15 36 0C  BCLR
 * A439  38  PULX
 * A43A  B6 03 96  LDAA
 * A43D  7E 98 99  JMP
 * A440  B6 03 96  LDAA
 * A443  B7 08 57  STAA
 * A446  14 38 40  BSET
 * A449  20 1A  BRA
 * A44B  38  PULX
 * A44C  B6 03 90  LDAA
 * A44F  85 40  BITA
 * A451  27 09  BEQ
 * A453  BD 92 3C  JSR
 * A456  14 37 04  BSET
 * A459  7E 98 9B  JMP
 * A45C  BD 92 22  JSR
 * A45F  15 37 04  BCLR
 * A462  7E 98 9B  JMP
 * A465  39  RTS
 */
