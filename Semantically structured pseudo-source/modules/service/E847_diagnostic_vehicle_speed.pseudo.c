/* BMHM $31 — $E847–$E8C7.
 * Run first-observation recovery before the MAP/TPS and speed windows.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_vehicle_speed_E847() {
LE847: if ((read8(0x003B) & 0x04) == 0x04) goto LE8C7;
LE84B: X=nzv16(0x5B00);
LE84E: if ((read8(u16(X+0x01)) & 0x20) == 0) goto LE8C3;
LE852: A=nzv8(read8(0x0164));
LE855: if ((read8(0x0094) & 0x04) == 0x04) goto LE86F;
LE859: write8(0x0094,nzv8(read8(0x0094) | 0x04));
LE85C: if ((read8(0x0017) & 0x20) == 0) goto LE8C3;
LE860: B=nzv8(read8(0x0021));
LE862: sub8(B,read8(u16(X+0x42)));
LE864: if (!C) goto LE8C3;
LE866: B=inc8(B);
LE867: B=inc8(B);
LE868: write8(0x0021,nzv8(B));
LE86A: write8(0x0017,nzv8(read8(0x0017) & 0xDF));
LE86D: goto LE8C3;
LE86F: if ((read8(0x0017) & 0x20) == 0x20) goto LE8C3;
LE873: if ((read8(0x0018) & 0x20) == 0x20) goto LE8C3;
LE877: if ((read8(0x0018) & 0x10) == 0x10) goto LE8C3;
LE87B: if ((read8(0x0016) & 0x01) == 0x01) goto LE8C3;
LE87F: if ((read8(0x0017) & 0x80) == 0x80) goto LE8C3;
LE883: B=nzv8(read8(0x01C0));
LE886: sub8(B,read8(0x5B45));
LE889: if (C) goto LE8C3;
LE88B: sub8(B,read8(0x5B46));
LE88E: if (!C && !Z) goto LE8C3;
LE890: B=nzv8(read8(0x00B2));
LE892: sub8(B,read8(0x5B47));
LE895: if (C) goto LE8C3;
LE897: sub8(B,read8(0x5B48));
LE89A: if (!C && !Z) goto LE8C3;
LE89C: Y=nzv16(read16(0x00D1));
LE89F: sub16(Y,read16(u16(X+0x3D)));
LE8A2: if (!C) goto LE8C3;
LE8A4: if ((read8(0x001C) & 0x01) == 0x01) goto LE8C3;
LE8A8: if ((read8(0x0017) & 0x02) == 0x02) goto LE8C3;
LE8AC: Y=nzv16(read16(0x00C2));
LE8B0: sub16(Y,read16(u16(X+0x3F)));
LE8B3: if (C || Z) goto LE8C3;
LE8B5: if ((read8(0x00A2) & 0x50) == 0) goto LE8BB;
LE8B9: goto LE8C3;
LE8BB: A=inc8(A);
LE8BC: sub8(A,read8(u16(X+0x41)));
LE8BE: if (C) goto LE8C4;
LE8C0: write8(0x0017,nzv8(read8(0x0017) | 0x20));
LE8C3: A=clear8();
LE8C4: write8(0x0164,nzv8(A));
LE8C7: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E847  12 3B 04 7C  BRSET
 * E84B  CE 5B 00  LDX
 * E84E  1F 01 20 71  BRCLR
 * E852  B6 01 64  LDAA
 * E855  12 94 04 16  BRSET
 * E859  14 94 04  BSET
 * E85C  13 17 20 63  BRCLR
 * E860  D6 21  LDAB
 * E862  E1 42  CMPB
 * E864  24 5D  BCC
 * E866  5C  INCB
 * E867  5C  INCB
 * E868  D7 21  STAB
 * E86A  15 17 20  BCLR
 * E86D  20 54  BRA
 * E86F  12 17 20 50  BRSET
 * E873  12 18 20 4C  BRSET
 * E877  12 18 10 48  BRSET
 * E87B  12 16 01 44  BRSET
 * E87F  12 17 80 40  BRSET
 * E883  F6 01 C0  LDAB
 * E886  F1 5B 45  CMPB
 * E889  25 38  BCS
 * E88B  F1 5B 46  CMPB
 * E88E  22 33  BHI
 * E890  D6 B2  LDAB
 * E892  F1 5B 47  CMPB
 * E895  25 2C  BCS
 * E897  F1 5B 48  CMPB
 * E89A  22 27  BHI
 * E89C  18 DE D1  LDY
 * E89F  1A AC 3D  CPY
 * E8A2  24 1F  BCC
 * E8A4  12 1C 01 1B  BRSET
 * E8A8  12 17 02 17  BRSET
 * E8AC  18 FE 00 C2  LDY
 * E8B0  1A AC 3F  CPY
 * E8B3  23 0E  BLS
 * E8B5  13 A2 50 02  BRCLR
 * E8B9  20 08  BRA
 * E8BB  4C  INCA
 * E8BC  A1 41  CMPA
 * E8BE  25 04  BCS
 * E8C0  14 17 20  BSET
 * E8C3  4F  CLRA
 * E8C4  B7 01 64  STAA
 * E8C7  39  RTS
 */
