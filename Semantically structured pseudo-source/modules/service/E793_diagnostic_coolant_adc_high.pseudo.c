/* BMHM $31 — $E793–$E7C6.
 * A sample strictly above the threshold qualifies the high fault. Keep the timed clear path.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_coolant_adc_high_E793() {
LE793: if ((read8(0x003B) & 0x04) == 0x04) goto LE7C6;
LE797: X=nzv16(0x5B00);
LE79A: if ((read8(X) & 0x20) == 0) goto LE7C2;
LE79E: A=nzv8(read8(0x0161));
LE7A1: B=nzv8(read8(0x082D));
LE7A4: sub8(B,read8(u16(X+0x15)));
LE7A6: if (!C && !Z) goto LE7B6;
LE7A8: if ((read8(0x0016) & 0x20) == 0) goto LE7C2;
LE7AC: A=inc8(A);
LE7AD: sub8(A,read8(u16(X+0x16)));
LE7AF: if (C) goto LE7C3;
LE7B1: write8(0x0016,nzv8(read8(0x0016) & 0xDF));
LE7B4: goto LE7C2;
LE7B6: if ((read8(0x0016) & 0x20) == 0x20) goto LE7C2;
LE7BA: A=inc8(A);
LE7BB: sub8(A,read8(u16(X+0x16)));
LE7BD: if (C) goto LE7C3;
LE7BF: write8(0x0016,nzv8(read8(0x0016) | 0x20));
LE7C2: A=clear8();
LE7C3: write8(0x0161,nzv8(A));
LE7C6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E793  12 3B 04 2F  BRSET
 * E797  CE 5B 00  LDX
 * E79A  1F 00 20 24  BRCLR
 * E79E  B6 01 61  LDAA
 * E7A1  F6 08 2D  LDAB
 * E7A4  E1 15  CMPB
 * E7A6  22 0E  BHI
 * E7A8  13 16 20 16  BRCLR
 * E7AC  4C  INCA
 * E7AD  A1 16  CMPA
 * E7AF  25 12  BCS
 * E7B1  15 16 20  BCLR
 * E7B4  20 0C  BRA
 * E7B6  12 16 20 08  BRSET
 * E7BA  4C  INCA
 * E7BB  A1 16  CMPA
 * E7BD  25 04  BCS
 * E7BF  14 16 20  BSET
 * E7C2  4F  CLRA
 * E7C3  B7 01 61  STAA
 * E7C6  39  RTS
 */
