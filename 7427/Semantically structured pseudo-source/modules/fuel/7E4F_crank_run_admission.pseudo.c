/* BMHM $31 — $7E4F–$7EAF.
 * Crank preparation and authorization share the normal fuel frame. A skipped
 * crank output reaches 852C; unapproved running fuel publishes zero at 84F5.
 * An authorized running invocation enters the acceleration pipeline at 7EB2.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state crank_run_admission_7E4F() {
L7E4F: if (read8(0x004F) & 0x10) goto L7EA6;
L7E53: call_resident(0xAE5C,0x7E56);
L7E56: B=clear8();
L7E57: A=nzv8(read8(0x01C0));
L7E5A: write16(0x01C7,nzv16(D));
L7E5D: A=nzv8(read8(0x01D9));
L7E60: write16(0x01DE,nzv16(D));
L7E63: write16(0x01DC,nzv16(D));
L7E66: call_resident(0x85B2,0x7E69);
L7E69: D=asld(D);
L7E6A: if (!C) goto L7E6F;
L7E6C: D=nzv16(0xFFFF);
L7E6F: write16(0x02CF,nzv16(D));
L7E72: call_resident(0xC56F,0x7E75);
L7E75: A=nzv8(read8(0x0055));
L7E77: X=nzv16(0x4988);
L7E7A: call_resident(0xF4C1,0x7E7D);
L7E7D: X=nzv16(0x02CF);
L7E80: call_resident(0xF550,0x7E83);
L7E83: write16(0x02CF,nzv16(D));
L7E86: X=nzv16(0x400C);
L7E89: if (read8(X) & 0x04) goto L7E9A;
L7E8D: A=nzv8(read8(0x0006));
L7E8F: X=nzv16(0x4DCD);
L7E92: call_resident(0xF4C1,0x7E95);
L7E95: sub8(A,read8(0x02CD));
L7E98: if (C || Z) goto L7E9D;
L7E9A: transfer(0x852C);
L7E9D: D=nzv16(read16(0x02CF));
L7EA0: call_resident(0x7827,0x7EA3);
L7EA3: transfer(0x84F5);
L7EA6: call_resident(0xAE5C,0x7EA9);
L7EA9: if (read8(0x003D) & 0x02) transfer(0x7EB2);
L7EAD: A=clear8();
L7EAE: B=clear8();
L7EAF: transfer(0x84F5);
}

/* Exact reviewed PC/byte anchors:
 * 7E4F  12 4F 10 53  BRSET
 * 7E53  BD AE 5C  JSR
 * 7E56  5F  CLRB
 * 7E57  B6 01 C0  LDAA
 * 7E5A  FD 01 C7  STD
 * 7E5D  B6 01 D9  LDAA
 * 7E60  FD 01 DE  STD
 * 7E63  FD 01 DC  STD
 * 7E66  BD 85 B2  JSR
 * 7E69  05  ASLD
 * 7E6A  24 03  BCC
 * 7E6C  CC FF FF  LDD
 * 7E6F  FD 02 CF  STD
 * 7E72  BD C5 6F  JSR
 * 7E75  96 55  LDAA
 * 7E77  CE 49 88  LDX
 * 7E7A  BD F4 C1  JSR
 * 7E7D  CE 02 CF  LDX
 * 7E80  BD F5 50  JSR
 * 7E83  FD 02 CF  STD
 * 7E86  CE 40 0C  LDX
 * 7E89  1E 00 04 0D  BRSET
 * 7E8D  96 06  LDAA
 * 7E8F  CE 4D CD  LDX
 * 7E92  BD F4 C1  JSR
 * 7E95  B1 02 CD  CMPA
 * 7E98  23 03  BLS
 * 7E9A  7E 85 2C  JMP
 * 7E9D  FC 02 CF  LDD
 * 7EA0  BD 78 27  JSR
 * 7EA3  7E 84 F5  JMP
 * 7EA6  BD AE 5C  JSR
 * 7EA9  12 3D 02 05  BRSET
 * 7EAD  4F  CLRA
 * 7EAE  5F  CLRB
 * 7EAF  7E 84 F5  JMP
 */
