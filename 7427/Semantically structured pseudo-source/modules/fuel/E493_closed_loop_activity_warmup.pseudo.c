/* BMHM $31 — $E493–$E4E7.
 * Apply service priority, activity aging and the low-byte elapsed-time qualification.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state closed_loop_activity_warmup_E493() {
LE493: if ((read8(0x003B) & 0x10) == 0) goto LE4A4;
LE497: X=nzv16(0x0391);
LE49A: if ((read8(X) & 0x01) == 0) goto LE4A4;
LE49E: if ((read8(u16(X+0x01)) & 0x01) == 0) transfer(0xE516);
LE4A2: transfer(0xE4FC);
LE4A4: A=nzv8(read8(0x0241));
LE4A7: sub8(A,read8(0x48D2));
LE4AA: if (!C) goto LE4B2;
LE4AC: A=inc8(A);
LE4AD: write8(0x0241,nzv8(A));
LE4B0: goto LE4B5;
LE4B2: write8(0x0004,nzv8(read8(0x0004) & 0xFE));
LE4B5: if ((read8(0x0004) & 0x01) == 0) transfer(0xE516);
LE4B9: if ((read8(0x0050) & 0x10) == 0x10) transfer(0xE4EA);
LE4BD: if ((read8(0x0004) & 0x02) == 0x02) transfer(0xE4EA);
LE4C1: D=nzv16(read16(0x00FD));
LE4C3: D=lsrd(D);
LE4C4: A=nzv8(read8(0x0282));
LE4C7: sub8(A,read8(0x48CC));
LE4CA: if (C || Z) goto LE4D3;
LE4CC: sub8(B,read8(0x48CF));
LE4CF: if (C) transfer(0xE50B);
LE4D1: goto LE4E4;
LE4D3: sub8(A,read8(0x48CB));
LE4D6: if (!C && !Z) goto LE4DF;
LE4D8: sub8(B,read8(0x48CE));
LE4DB: if (!C) goto LE4E4;
LE4DD: transfer(0xE50B);
LE4DF: sub8(B,read8(0x48CD));
LE4E2: if (C) transfer(0xE50B);
LE4E4: write8(0x0004,nzv8(read8(0x0004) | 0x02));
LE4E7: write8(0x0052,nzv8(read8(0x0052) & 0x7F));
    transfer(0xE4EA); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E493  13 3B 10 0D  BRCLR
 * E497  CE 03 91  LDX
 * E49A  1F 00 01 06  BRCLR
 * E49E  1F 01 01 74  BRCLR
 * E4A2  20 58  BRA
 * E4A4  B6 02 41  LDAA
 * E4A7  B1 48 D2  CMPA
 * E4AA  24 06  BCC
 * E4AC  4C  INCA
 * E4AD  B7 02 41  STAA
 * E4B0  20 03  BRA
 * E4B2  15 04 01  BCLR
 * E4B5  13 04 01 5D  BRCLR
 * E4B9  12 50 10 2D  BRSET
 * E4BD  12 04 02 29  BRSET
 * E4C1  DC FD  LDD
 * E4C3  04  LSRD
 * E4C4  B6 02 82  LDAA
 * E4C7  B1 48 CC  CMPA
 * E4CA  23 07  BLS
 * E4CC  F1 48 CF  CMPB
 * E4CF  25 3A  BCS
 * E4D1  20 11  BRA
 * E4D3  B1 48 CB  CMPA
 * E4D6  22 07  BHI
 * E4D8  F1 48 CE  CMPB
 * E4DB  24 07  BCC
 * E4DD  20 2C  BRA
 * E4DF  F1 48 CD  CMPB
 * E4E2  25 27  BCS
 * E4E4  14 04 02  BSET
 * E4E7  15 52 80  BCLR
 */
