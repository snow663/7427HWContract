/* BMHM $31 — $E38F–$E3BA.
 * Replace the low nibble of $003F between literal SEI and CLI, preserving high-bit owners.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_startup_context_E38F() {
LE38F: I=1;
LE390: B=nzv8(read8(0x003F));
LE392: B=nzv8(B & 0xF0);
LE394: A=nzv8(read8(0x0066));
LE396: A=sub8(A,read8(0x0063));
LE398: if (!C) goto LE39D;
LE39A: B=nzv8(B | 0x01);
LE39C: A=neg8(A);
LE39D: sub8(A,read8(0x4954));
LE3A0: if (C) goto LE3A4;
LE3A2: B=nzv8(B | 0x02);
LE3A4: A=nzv8(read8(0x0063));
LE3A6: write8(0x0066,nzv8(A));
LE3A8: A=nzv8(read8(0x0858));
LE3AB: sub8(A,read8(0x4FBE));
LE3AE: if (C || Z) goto LE3B2;
LE3B0: B=nzv8(B | 0x08);
LE3B2: if ((read8(0x0036) & 0x80) == 0) goto LE3B8;
LE3B6: B=nzv8(B | 0x04);
LE3B8: write8(0x003F,nzv8(B));
LE3BA: cli_with_admission_rule();
    transfer(0xE3BB); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E38F  0F  SEI
 * E390  D6 3F  LDAB
 * E392  C4 F0  ANDB
 * E394  96 66  LDAA
 * E396  90 63  SUBA
 * E398  24 03  BCC
 * E39A  CA 01  ORAB
 * E39C  40  NEGA
 * E39D  B1 49 54  CMPA
 * E3A0  25 02  BCS
 * E3A2  CA 02  ORAB
 * E3A4  96 63  LDAA
 * E3A6  97 66  STAA
 * E3A8  B6 08 58  LDAA
 * E3AB  B1 4F BE  CMPA
 * E3AE  23 02  BLS
 * E3B0  CA 08  ORAB
 * E3B2  13 36 80 02  BRCLR
 * E3B6  CA 04  ORAB
 * E3B8  D7 3F  STAB
 * E3BA  0E  CLI
 */
