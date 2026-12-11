/* BMHM $31 — $D472–$D4A2.
 * Select the comparison row from prior request state. Preserve strict low speed and TPS checks and inclusive high speed.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state manifold_tuning_D472() {
LD472: X=nzv16(0x400E);
LD475: if ((read8(X) & 0x08) == 0x08) goto LD47B;
LD479: goto LD49F;
LD47B: X=nzv16(0x412B);
LD47E: if ((read8(0x0052) & 0x08) == 0x08) goto LD489;
LD482: A=nzv8(read8(0x00A8));
LD484: sub8(A,read8(u16(X+0x06)));
LD486: if (C) goto LD49F;
LD488: X=inc16_z(X);
LD489: A=nzv8(read8(0x0062));
LD48B: sub8(A,read8(X));
LD48D: if (C || Z) goto LD49F;
LD48F: sub8(A,read8(u16(X+0x02)));
LD491: if (!C && !Z) goto LD49F;
LD493: A=nzv8(read8(0x01D9));
LD496: sub8(A,read8(u16(X+0x04)));
LD498: if (C || Z) goto LD49F;
LD49A: write8(0x0052,nzv8(read8(0x0052) | 0x08));
LD49D: goto LD4A2;
LD49F: write8(0x0052,nzv8(read8(0x0052) & 0xF7));
LD4A2: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D472  CE 40 0E  LDX
 * D475  1E 00 08 02  BRSET
 * D479  20 24  BRA
 * D47B  CE 41 2B  LDX
 * D47E  12 52 08 07  BRSET
 * D482  96 A8  LDAA
 * D484  A1 06  CMPA
 * D486  25 17  BCS
 * D488  08  INX
 * D489  96 62  LDAA
 * D48B  A1 00  CMPA
 * D48D  23 10  BLS
 * D48F  A1 02  CMPA
 * D491  22 0C  BHI
 * D493  B6 01 D9  LDAA
 * D496  A1 04  CMPA
 * D498  23 05  BLS
 * D49A  14 52 08  BSET
 * D49D  20 03  BRA
 * D49F  15 52 08  BCLR
 * D4A2  39  RTS
 */
