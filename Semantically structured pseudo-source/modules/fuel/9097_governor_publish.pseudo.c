/* BMHM $31 — $9097–$90D2.
 * Publish target before testing the actuator integral high byte for mode release.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state governor_publish_9097() {
L9097: B=nzv8(read8(0x0075));
L9099: nzv8(B & 0x84);
L909B: if (Z) goto L90B7;
L909D: if ((read8(0x0075) & 0x40) == 0x40) goto L90AA;
L90A1: A=add8(A,read8(0x0292));
L90A4: if (!C) goto L90B7;
L90A6: A=nzv8(0xFF);
L90A8: goto L90B7;
L90AA: A=sub8(A,read8(0x0292));
L90AD: if (C) goto L90B4;
L90AF: sub8(A,read8(0x50E2));
L90B2: if (!C) goto L90B7;
L90B4: A=nzv8(read8(0x50E2));
L90B7: write8(0x0299,nzv8(A));
L90BA: nzv8(B & 0x11);
L90BC: if (Z) goto L90D2;
L90BE: B=nzv8(read8(0x0288));
L90C1: if (!Z) goto L90D2;
L90C3: if ((read8(0x0075) & 0x01) == 0) goto L90CF;
L90C7: A=nzv8(read8(0x028E));
L90CA: sub8(A,read8(0x50D9));
L90CD: if (!C) goto L90D2;
L90CF: write8(0x0075,nzv8(read8(0x0075) & 0xEC));
L90D2: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 9097  D6 75  LDAB
 * 9099  C5 84  BITB
 * 909B  27 1A  BEQ
 * 909D  12 75 40 09  BRSET
 * 90A1  BB 02 92  ADDA
 * 90A4  24 11  BCC
 * 90A6  86 FF  LDAA
 * 90A8  20 0D  BRA
 * 90AA  B0 02 92  SUBA
 * 90AD  25 05  BCS
 * 90AF  B1 50 E2  CMPA
 * 90B2  24 03  BCC
 * 90B4  B6 50 E2  LDAA
 * 90B7  B7 02 99  STAA
 * 90BA  C5 11  BITB
 * 90BC  27 14  BEQ
 * 90BE  F6 02 88  LDAB
 * 90C1  26 0F  BNE
 * 90C3  13 75 01 08  BRCLR
 * 90C7  B6 02 8E  LDAA
 * 90CA  B1 50 D9  CMPA
 * 90CD  24 03  BCC
 * 90CF  15 75 13  BCLR
 * 90D2  39  RTS
 */
