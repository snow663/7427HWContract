/* BMHM $31 — $7F21–$7F83.
 * Fractional history borrows one whole count when its low byte has bit 7 set.
 * Entry hysteresis precedes the phase-gated history publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tps_acceleration_7F21() {
L7F21: A=nzv8(read8(0x01D9));
L7F24: A=sub8(A,read8(0x01DC));
L7F27: if (C || Z) goto L7F6C;
L7F29: test8(read8(0x01DD));
L7F2C: if (!N) goto L7F31;
L7F2E: A=dec8(A);
L7F2F: if (Z) goto L7F6C;
L7F31: if ((read8(0x0005) & 0x40) == 0x40) goto L7F3A;
L7F35: sub8(A,read8(0x48C3));
L7F38: if (C || Z) goto L7F6C;
L7F3A: A=asl8(A);
L7F3B: if (!C) goto L7F3F;
L7F3D: A=nzv8(0xFF);
L7F3F: X=nzv16(0x4B4F);
L7F42: call_resident(0xF4C1,0x7F45);
L7F45: B=nzv8(read8(0x0284));
L7F48: sub8(B,read8(0x48C5));
L7F4B: if (!C) goto L7F5A;
L7F4D: B=nzv8(read8(0x48C4));
L7F50: D=u16(A*B); C=bit(D,7);
L7F51: D=add16(D,0x0040);
L7F54: D=asld(D);
L7F55: if (!C) goto L7F5A;
L7F57: D=nzv16(0xFFFF);
L7F5A: B=nzv8(read8(0x01E4));
L7F5D: D=u16(A*B); C=bit(D,7);
L7F5E: D=add16(D,0x0040);
L7F61: D=asld(D);
L7F62: if (!C) goto L7F67;
L7F64: D=nzv16(0xFFFF);
L7F67: write8(0x0005,nzv8(read8(0x0005) | 0x40));
L7F6A: goto L7F70;
L7F6C: A=clear8();
L7F6D: write8(0x0005,nzv8(read8(0x0005) & 0xBF));
L7F70: write8(0x023F,nzv8(A));
L7F73: if ((read8(0x0002) & 0x02) == 0) transfer(0x7F86);
L7F77: B=nzv8(read8(0x01E5));
L7F7A: A=nzv8(read8(0x01D9));
L7F7D: X=nzv16(read16(0x01DC));
L7F80: call_resident(0xF459,0x7F83);
L7F83: write16(0x01DC,nzv16(D));
    transfer(0x7F86); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7F21  B6 01 D9  LDAA
 * 7F24  B0 01 DC  SUBA
 * 7F27  23 43  BLS
 * 7F29  7D 01 DD  TST
 * 7F2C  2A 03  BPL
 * 7F2E  4A  DECA
 * 7F2F  27 3B  BEQ
 * 7F31  12 05 40 05  BRSET
 * 7F35  B1 48 C3  CMPA
 * 7F38  23 32  BLS
 * 7F3A  48  ASLA
 * 7F3B  24 02  BCC
 * 7F3D  86 FF  LDAA
 * 7F3F  CE 4B 4F  LDX
 * 7F42  BD F4 C1  JSR
 * 7F45  F6 02 84  LDAB
 * 7F48  F1 48 C5  CMPB
 * 7F4B  24 0D  BCC
 * 7F4D  F6 48 C4  LDAB
 * 7F50  3D  MUL
 * 7F51  C3 00 40  ADDD
 * 7F54  05  ASLD
 * 7F55  24 03  BCC
 * 7F57  CC FF FF  LDD
 * 7F5A  F6 01 E4  LDAB
 * 7F5D  3D  MUL
 * 7F5E  C3 00 40  ADDD
 * 7F61  05  ASLD
 * 7F62  24 03  BCC
 * 7F64  CC FF FF  LDD
 * 7F67  14 05 40  BSET
 * 7F6A  20 04  BRA
 * 7F6C  4F  CLRA
 * 7F6D  15 05 40  BCLR
 * 7F70  B7 02 3F  STAA
 * 7F73  13 02 02 0F  BRCLR
 * 7F77  F6 01 E5  LDAB
 * 7F7A  B6 01 D9  LDAA
 * 7F7D  FE 01 DC  LDX
 * 7F80  BD F4 59  JSR
 * 7F83  FD 01 DC  STD
 */
