/* BMHM $31 — $ADE7–$AE5B.
 * Use live lock rereads for lower speed and curve choices. Retain distinct delay reloads, zero-on-entry admission and final TPS publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_nonelectronic_qualify_ADE7() {
LADE7: A=nzv8(read8(0x0006));
LADE9: sub8(A,read8(0x515A));
LADEC: if (C) goto LAE4C;
LADEE: A=nzv8(read8(0x01D9));
LADF1: A=sub8(A,read8(0x0854));
LADF4: if (!C) goto LADFC;
LADF6: A=neg8(A);
LADF7: B=nzv8(read8(0x515C));
LADFA: goto LADFF;
LADFC: B=nzv8(read8(0x515D));
LADFF: sub8(A,B);
LAE00: if (!C && !Z) goto LAE4C;
LAE02: X=nzv16(0x5164);
LAE05: B=clear8();
LAE06: if ((read8(0x004D) & 0x01) == 0) goto LAE0C;
LAE0A: X=inc16_z(X);
LAE0B: X=inc16_z(X);
LAE0C: if ((read8(0x0089) & 0x20) == 0) goto LAE11;
LAE10: X=inc16_z(X);
LAE11: A=nzv8(read8(0x0284));
LAE14: sub8(A,read8(X));
LAE16: if (C || Z) goto LAE4C;
LAE18: Y=nzv16(0x5162);
LAE1C: X=nzv16(0x5171);
LAE1F: if ((read8(0x0089) & 0x20) == 0x20) goto LAE28;
LAE23: X=nzv16(0x517E);
LAE26: Y=inc16_z(Y);
LAE28: X=u16(X+B);
LAE29: B=nzv8(0xCD);
LAE2B: D=u16(A*B); C=bit(D,7);
LAE2C: A=asl8(A);
LAE2D: A=asl8(A);
LAE2E: B=nzv8(0x40);
LAE30: call_resident(0xF4BD,0xAE33);
LAE33: sub8(A,read8(0x01D9));
LAE36: if (C) goto LAE4C;
LAE38: A=nzv8(read8(0x0063));
LAE3A: sub8(A,read8(Y));
LAE3D: if (C) goto LAE4C;
LAE3F: A=nzv8(read8(0x0853));
LAE42: if (Z) goto LAE47;
LAE44: A=dec8(A);
LAE45: goto LAE4F;
LAE47: write8(0x0089,nzv8(read8(0x0089) | 0x20));
LAE4A: goto LAE55;
LAE4C: A=nzv8(read8(0x515E));
LAE4F: write8(0x0853,nzv8(A));
LAE52: write8(0x0089,nzv8(read8(0x0089) & 0xDF));
LAE55: A=nzv8(read8(0x01D9));
LAE58: write8(0x0854,nzv8(A));
LAE5B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ADE7  96 06  LDAA
 * ADE9  B1 51 5A  CMPA
 * ADEC  25 5E  BCS
 * ADEE  B6 01 D9  LDAA
 * ADF1  B0 08 54  SUBA
 * ADF4  24 06  BCC
 * ADF6  40  NEGA
 * ADF7  F6 51 5C  LDAB
 * ADFA  20 03  BRA
 * ADFC  F6 51 5D  LDAB
 * ADFF  11  CBA
 * AE00  22 4A  BHI
 * AE02  CE 51 64  LDX
 * AE05  5F  CLRB
 * AE06  13 4D 01 02  BRCLR
 * AE0A  08  INX
 * AE0B  08  INX
 * AE0C  13 89 20 01  BRCLR
 * AE10  08  INX
 * AE11  B6 02 84  LDAA
 * AE14  A1 00  CMPA
 * AE16  23 34  BLS
 * AE18  18 CE 51 62  LDY
 * AE1C  CE 51 71  LDX
 * AE1F  12 89 20 05  BRSET
 * AE23  CE 51 7E  LDX
 * AE26  18 08  INY
 * AE28  3A  ABX
 * AE29  C6 CD  LDAB
 * AE2B  3D  MUL
 * AE2C  48  ASLA
 * AE2D  48  ASLA
 * AE2E  C6 40  LDAB
 * AE30  BD F4 BD  JSR
 * AE33  B1 01 D9  CMPA
 * AE36  25 14  BCS
 * AE38  96 63  LDAA
 * AE3A  18 A1 00  CMPA
 * AE3D  25 0D  BCS
 * AE3F  B6 08 53  LDAA
 * AE42  27 03  BEQ
 * AE44  4A  DECA
 * AE45  20 08  BRA
 * AE47  14 89 20  BSET
 * AE4A  20 09  BRA
 * AE4C  B6 51 5E  LDAA
 * AE4F  B7 08 53  STAA
 * AE52  15 89 20  BCLR
 * AE55  B6 01 D9  LDAA
 * AE58  B7 08 54  STAA
 * AE5B  39  RTS
 */
