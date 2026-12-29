/* BMHM $31 — $EF2B–$EF87.
 * Apply turbine/output speed qualification and independent timed recovery.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_turbine_speed_EF2B() {
LEF2B: if ((read8(0x003B) & 0x04) == 0x04) goto LEF87;
LEF2F: X=nzv16(0x5B00);
LEF32: if ((read8(u16(X+0x06)) & 0x01) == 0) goto LEF83;
LEF36: A=nzv8(read8(0x0177));
LEF39: Y=nzv16(read16(0x00BD));
LEF3D: sub16(Y,read16(u16(X+0x91)));
LEF40: if (C) goto LEF50;
LEF42: if ((read8(0x001C) & 0x01) == 0) goto LEF83;
LEF46: A=inc8(A);
LEF47: sub8(A,read8(u16(X+0x95)));
LEF49: if (C) goto LEF84;
LEF4B: write8(0x001C,nzv8(read8(0x001C) & 0xFE));
LEF4E: goto LEF83;
LEF50: if ((read8(0x001C) & 0x01) == 0x01) goto LEF83;
LEF54: if ((read8(0x00A2) & 0x50) == 0) goto LEF5A;
LEF58: goto LEF83;
LEF5A: if ((read8(0x0017) & 0x20) == 0x20) goto LEF83;
LEF5E: if ((read8(0x001C) & 0x04) == 0x04) goto LEF83;
LEF62: Y=nzv16(read16(0x00D3));
LEF65: sub16(Y,read16(u16(X+0x93)));
LEF68: if (C || Z) goto LEF83;
LEF6A: if ((read8(0x001C) & 0x08) == 0x08) goto LEF83;
LEF6E: Y=nzv16(read16(0x01AC));
LEF72: sub16(Y,read16(u16(X+0x84)));
LEF75: if (C || Z) goto LEF83;
LEF77: if ((read8(0x0017) & 0x02) == 0x02) goto LEF83;
LEF7B: A=inc8(A);
LEF7C: sub8(A,read8(u16(X+0x95)));
LEF7E: if (C) goto LEF84;
LEF80: write8(0x001C,nzv8(read8(0x001C) | 0x01));
LEF83: A=clear8();
LEF84: write8(0x0177,nzv8(A));
LEF87: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * EF2B  12 3B 04 58  BRSET
 * EF2F  CE 5B 00  LDX
 * EF32  1F 06 01 4D  BRCLR
 * EF36  B6 01 77  LDAA
 * EF39  18 FE 00 BD  LDY
 * EF3D  1A AC 91  CPY
 * EF40  25 0E  BCS
 * EF42  13 1C 01 3D  BRCLR
 * EF46  4C  INCA
 * EF47  A1 95  CMPA
 * EF49  25 39  BCS
 * EF4B  15 1C 01  BCLR
 * EF4E  20 33  BRA
 * EF50  12 1C 01 2F  BRSET
 * EF54  13 A2 50 02  BRCLR
 * EF58  20 29  BRA
 * EF5A  12 17 20 25  BRSET
 * EF5E  12 1C 04 21  BRSET
 * EF62  18 DE D3  LDY
 * EF65  1A AC 93  CPY
 * EF68  23 19  BLS
 * EF6A  12 1C 08 15  BRSET
 * EF6E  18 FE 01 AC  LDY
 * EF72  1A AC 84  CPY
 * EF75  23 0C  BLS
 * EF77  12 17 02 08  BRSET
 * EF7B  4C  INCA
 * EF7C  A1 95  CMPA
 * EF7E  25 04  BCS
 * EF80  14 1C 01  BSET
 * EF83  4F  CLRA
 * EF84  B7 01 77  STAA
 * EF87  39  RTS
 */
