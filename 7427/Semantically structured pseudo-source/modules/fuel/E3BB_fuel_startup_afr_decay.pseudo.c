/* BMHM $31 — $E3BB–$E439.
 * Apply hold and reload priority before multiplying. The new AFR uses the unrounded product high byte.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_startup_afr_decay_E3BB() {
LE3BB: A=nzv8(read8(0x02CA));
LE3BE: if (!Z) goto LE434;
LE3C0: A=nzv8(read8(0x02C8));
LE3C3: if (!Z) goto LE3C8;
LE3C5: transfer(0xE43C);
LE3C8: A=nzv8(read8(0x027D));
LE3CB: if (Z) goto LE3E6;
LE3CD: sub8(A,read8(0x4959));
LE3D0: if (!Z) goto LE3DD;
LE3D2: B=nzv8(read8(0x0006));
LE3D4: sub8(B,read8(0x4957));
LE3D7: if (!C && !Z) goto LE3DD;
LE3D9: if ((read8(0x0041) & 0x20) == 0x20) transfer(0xE43C);
LE3DD: A=dec8(A);
LE3DE: write8(0x027D,nzv8(A));
LE3E1: if (!Z) transfer(0xE43C);
LE3E3: write8(0x003E,nzv8(read8(0x003E) | 0x08));
LE3E6: A=nzv8(read8(0x0270));
LE3E9: if (!Z) goto LE439;
LE3EB: X=nzv16(0x4C44);
LE3EE: A=nzv8(read8(0x0006));
LE3F0: call_resident(0xF4C1,0xE3F3);
LE3F3: write8(0x0270,nzv8(A));
LE3F6: X=nzv16(0x4C55);
LE3F9: A=nzv8(read8(0x0232));
LE3FC: sub8(A,0x40);
LE3FE: if (C || Z) goto LE402;
LE400: A=nzv8(0x40);
LE402: call_resident(0xF4C1,0xE405);
LE405: B=nzv8(A);
LE406: A=nzv8(read8(0x0270));
LE409: D=u16(A*B); C=bit(D,7);
LE40A: D=asld(D);
LE40B: if (!C) goto LE40F;
LE40D: A=nzv8(0xFF);
LE40F: write8(0x0270,nzv8(A));
LE412: A=nzv8(read8(0x02C8));
LE415: B=nzv8(read8(0x4928));
LE418: D=u16(A*B); C=bit(D,7);
LE419: if ((read8(0x003E) & 0x08) == 0x08) goto LE42F;
LE41D: sub8(A,read8(0x4958));
LE420: if (!C && !Z) goto LE42F;
LE422: B=nzv8(read8(0x0006));
LE424: sub8(B,read8(0x4957));
LE427: if (!C && !Z) goto LE42F;
LE429: B=nzv8(read8(0x4959));
LE42C: write8(0x027D,nzv8(B));
LE42F: write8(0x02C8,nzv8(A));
LE432: transfer(0xE43C);
LE434: write8(0x02CA,dec8(read8(0x02CA)));
LE437: transfer(0xE43C);
LE439: write8(0x0270,dec8(read8(0x0270)));
    transfer(0xE43C); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E3BB  B6 02 CA  LDAA
 * E3BE  26 74  BNE
 * E3C0  B6 02 C8  LDAA
 * E3C3  26 03  BNE
 * E3C5  7E E4 3C  JMP
 * E3C8  B6 02 7D  LDAA
 * E3CB  27 19  BEQ
 * E3CD  B1 49 59  CMPA
 * E3D0  26 0B  BNE
 * E3D2  D6 06  LDAB
 * E3D4  F1 49 57  CMPB
 * E3D7  22 04  BHI
 * E3D9  12 41 20 5F  BRSET
 * E3DD  4A  DECA
 * E3DE  B7 02 7D  STAA
 * E3E1  26 59  BNE
 * E3E3  14 3E 08  BSET
 * E3E6  B6 02 70  LDAA
 * E3E9  26 4E  BNE
 * E3EB  CE 4C 44  LDX
 * E3EE  96 06  LDAA
 * E3F0  BD F4 C1  JSR
 * E3F3  B7 02 70  STAA
 * E3F6  CE 4C 55  LDX
 * E3F9  B6 02 32  LDAA
 * E3FC  81 40  CMPA
 * E3FE  23 02  BLS
 * E400  86 40  LDAA
 * E402  BD F4 C1  JSR
 * E405  16  TAB
 * E406  B6 02 70  LDAA
 * E409  3D  MUL
 * E40A  05  ASLD
 * E40B  24 02  BCC
 * E40D  86 FF  LDAA
 * E40F  B7 02 70  STAA
 * E412  B6 02 C8  LDAA
 * E415  F6 49 28  LDAB
 * E418  3D  MUL
 * E419  12 3E 08 12  BRSET
 * E41D  B1 49 58  CMPA
 * E420  22 0D  BHI
 * E422  D6 06  LDAB
 * E424  F1 49 57  CMPB
 * E427  22 06  BHI
 * E429  F6 49 59  LDAB
 * E42C  F7 02 7D  STAB
 * E42F  B7 02 C8  STAA
 * E432  20 08  BRA
 * E434  7A 02 CA  DEC
 * E437  20 03  BRA
 * E439  7A 02 70  DEC
 */
