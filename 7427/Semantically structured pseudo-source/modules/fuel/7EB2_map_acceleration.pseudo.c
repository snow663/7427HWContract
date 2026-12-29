/* BMHM $31 — $7EB2–$7F1E.
 * MAP difference, threshold and truncated gains. The rounded delta wraps
 * before the byte is tested.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state map_acceleration_7EB2() {
L7EB2: B=clear8();
L7EB3: A=nzv8(read8(0x01C0));
L7EB6: D=sub16(D,read16(0x01C7));
L7EB9: if (C || Z) goto L7F17;
L7EBB: D=add16(D,0x0080);
L7EBE: write8(0x01CA,nzv8(A));
L7EC1: B=nzv8(read8(0x48C0));
L7EC4: if ((read8(0x0050) & 0x80) == 0x80) goto L7ECB;
L7EC8: B=nzv8(read8(0x48BF));
L7ECB: A=nzv8(read8(0x01D9));
L7ECE: sub8(A,read8(0x48C1));
L7ED1: if (!C && !Z) goto L7ED8;
L7ED3: B=asl8(B);
L7ED4: if (!C) goto L7ED8;
L7ED6: B=nzv8(0xFF);
L7ED8: A=nzv8(read8(0x01CA));
L7EDB: sub8(A,B);
L7EDC: if (C || Z) goto L7F1A;
L7EDE: X=nzv16(0x4B49);
L7EE1: call_resident(0xF4B6,0x7EE4);
L7EE4: B=nzv8(read8(0x01D9));
L7EE7: sub8(B,read8(0x48C2));
L7EEA: if (C || Z) goto L7EF1;
L7EEC: A=asl8(A);
L7EED: if (!C) goto L7EF1;
L7EEF: A=nzv8(0xFF);
L7EF1: push8(A);
L7EF2: A=nzv8(read8(0x0062));
L7EF4: B=nzv8(0x10);
L7EF6: X=nzv16(0x4BA4);
L7EF9: call_resident(0xF49A,0x7EFC);
L7EFC: B=pull8();
L7EFD: D=u16(A*B); C=bit(D,7);
L7EFE: D=asld(D);
L7EFF: if (!C) goto L7F03;
L7F01: A=nzv8(0xFF);
L7F03: B=nzv8(read8(0x023D));
L7F06: D=u16(A*B); C=bit(D,7);
L7F07: D=lsrd(D);
L7F08: D=lsrd(D);
L7F09: D=lsrd(D);
L7F0A: D=lsrd(D);
L7F0B: D=lsrd(D);
L7F0C: test8(A);
L7F0D: if (Z) goto L7F11;
L7F0F: B=nzv8(0xFF);
L7F11: A=nzv8(B);
L7F12: write8(0x0005,nzv8(read8(0x0005) | 0x80));
L7F15: goto L7F1E;
L7F17: clear_memory8(0x01CA);
L7F1A: A=clear8();
L7F1B: write8(0x0005,nzv8(read8(0x0005) & 0x7F));
L7F1E: write8(0x023E,nzv8(A));
    transfer(0x7F21); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7EB2  5F  CLRB
 * 7EB3  B6 01 C0  LDAA
 * 7EB6  B3 01 C7  SUBD
 * 7EB9  23 5C  BLS
 * 7EBB  C3 00 80  ADDD
 * 7EBE  B7 01 CA  STAA
 * 7EC1  F6 48 C0  LDAB
 * 7EC4  12 50 80 03  BRSET
 * 7EC8  F6 48 BF  LDAB
 * 7ECB  B6 01 D9  LDAA
 * 7ECE  B1 48 C1  CMPA
 * 7ED1  22 05  BHI
 * 7ED3  58  ASLB
 * 7ED4  24 02  BCC
 * 7ED6  C6 FF  LDAB
 * 7ED8  B6 01 CA  LDAA
 * 7EDB  11  CBA
 * 7EDC  23 3C  BLS
 * 7EDE  CE 4B 49  LDX
 * 7EE1  BD F4 B6  JSR
 * 7EE4  F6 01 D9  LDAB
 * 7EE7  F1 48 C2  CMPB
 * 7EEA  23 05  BLS
 * 7EEC  48  ASLA
 * 7EED  24 02  BCC
 * 7EEF  86 FF  LDAA
 * 7EF1  36  PSHA
 * 7EF2  96 62  LDAA
 * 7EF4  C6 10  LDAB
 * 7EF6  CE 4B A4  LDX
 * 7EF9  BD F4 9A  JSR
 * 7EFC  33  PULB
 * 7EFD  3D  MUL
 * 7EFE  05  ASLD
 * 7EFF  24 02  BCC
 * 7F01  86 FF  LDAA
 * 7F03  F6 02 3D  LDAB
 * 7F06  3D  MUL
 * 7F07  04  LSRD
 * 7F08  04  LSRD
 * 7F09  04  LSRD
 * 7F0A  04  LSRD
 * 7F0B  04  LSRD
 * 7F0C  4D  TSTA
 * 7F0D  27 02  BEQ
 * 7F0F  C6 FF  LDAB
 * 7F11  17  TBA
 * 7F12  14 05 80  BSET
 * 7F15  20 07  BRA
 * 7F17  7F 01 CA  CLR
 * 7F1A  4F  CLRA
 * 7F1B  15 05 80  BCLR
 * 7F1E  B7 02 3E  STAA
 */
