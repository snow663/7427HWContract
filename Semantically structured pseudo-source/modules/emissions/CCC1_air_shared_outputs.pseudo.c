/* BMHM $31 — $CCC1–$CD2C.
 * Filter oxygen and preserve the optional AIR qualification, service branches and retained age.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state air_shared_outputs_CCC1() {
LCCC1: X=nzv16(read16(0x01D0));
LCCC4: B=nzv8(read8(0x4E89));
LCCC7: A=nzv8(read8(0x01D5));
LCCCA: call_resident(0xF459,0xCCCD);
LCCCD: write16(0x01D0,nzv16(D));
LCCD0: X=nzv16(0x400B);
LCCD3: if ((read8(X) & 0x02) == 0x02) goto LCCDA;
LCCD7: goto LCD2C;
LCCDA: B=clear8();
LCCDB: if ((read8(0x003B) & 0x10) == 0) goto LCCF0;
LCCDF: X=nzv16(0x038F);
LCCE2: if ((read8(X) & 0x02) == 0) goto LCCF0;
LCCE6: X=nzv16(0x0390);
LCCE9: if ((read8(X) & 0x02) == 0x02) goto LCD21;
LCCED: goto LCD26;
LCCF0: A=nzv8(read8(0x0006));
LCCF2: sub8(A,read8(0x4E8C));
LCCF5: if (C) goto LCD26;
LCCF7: if ((read8(0x0071) & 0x01) == 0x01) goto LCD26;
LCCFB: if ((read8(0x003D) & 0x20) == 0) goto LCD0A;
LCCFF: B=nzv8(read8(0x0279));
LCD02: sub8(B,read8(0x4E8D));
LCD05: if (!C && !Z) goto LCD26;
LCD07: B=inc8(B);
LCD08: goto LCD21;
LCD0A: A=nzv8(read8(0x0061));
LCD0C: sub8(A,read8(0x4E8A));
LCD0F: if (!C && !Z) goto LCD26;
LCD11: A=nzv8(read8(0x01C6));
LCD14: sub8(A,read8(0x4E8B));
LCD17: if (C) goto LCD26;
LCD19: if ((read8(0x0050) & 0x02) == 0x02) goto LCD21;
LCD1D: if ((read8(0x003E) & 0x80) == 0x80) goto LCD26;
LCD21: write8(0x0046,nzv8(read8(0x0046) | 0x04));
LCD24: goto LCD29;
LCD26: write8(0x0046,nzv8(read8(0x0046) & 0xFB));
LCD29: write8(0x0279,nzv8(B));
LCD2C: transfer(0xCD2E);
}

/* Exact reviewed PC/byte anchors:
 * CCC1  FE 01 D0  LDX
 * CCC4  F6 4E 89  LDAB
 * CCC7  B6 01 D5  LDAA
 * CCCA  BD F4 59  JSR
 * CCCD  FD 01 D0  STD
 * CCD0  CE 40 0B  LDX
 * CCD3  1E 00 02 03  BRSET
 * CCD7  7E CD 2C  JMP
 * CCDA  5F  CLRB
 * CCDB  13 3B 10 11  BRCLR
 * CCDF  CE 03 8F  LDX
 * CCE2  1F 00 02 0A  BRCLR
 * CCE6  CE 03 90  LDX
 * CCE9  1E 00 02 34  BRSET
 * CCED  7E CD 26  JMP
 * CCF0  96 06  LDAA
 * CCF2  B1 4E 8C  CMPA
 * CCF5  25 2F  BCS
 * CCF7  12 71 01 2B  BRSET
 * CCFB  13 3D 20 0B  BRCLR
 * CCFF  F6 02 79  LDAB
 * CD02  F1 4E 8D  CMPB
 * CD05  22 1F  BHI
 * CD07  5C  INCB
 * CD08  20 17  BRA
 * CD0A  96 61  LDAA
 * CD0C  B1 4E 8A  CMPA
 * CD0F  22 15  BHI
 * CD11  B6 01 C6  LDAA
 * CD14  B1 4E 8B  CMPA
 * CD17  25 0D  BCS
 * CD19  12 50 02 04  BRSET
 * CD1D  12 3E 80 05  BRSET
 * CD21  14 46 04  BSET
 * CD24  20 03  BRA
 * CD26  15 46 04  BCLR
 * CD29  F7 02 79  STAB
 * CD2C  20 00  BRA
 */
