/* BMHM $31 — A687..A6FD;52 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_period_terms.c;pseudo-source/src/spark/spark_reference_term.c
 * Finding: Adaptive adoption tests N alone on wrapped candidate minus old. Reread01EA on adoption and cap. Piecewise period uses exact sequential shifts/subtractions. 01EC store precedes fresh3FC0 read; limit subtracts39 modulo word and rereads current01EC on clamp path.
 * Open scope: Live alias and interrupt permutations, joined execution of semantic notation, physical output acceptance and independent full semantic review remain open
 * Notation: machine_state.md/startup_operations.md; transfer is nonreturning.
 * ASLD sets NZVC; LSRD N=0, Z from result, C=old bit0, V=N xor C.
 * SBCA subtracts operand+incoming C, sets NZVC. FDIV follows machine-state contract.
 * Not compilable firmware.
 */
machine_state spark_period_terms_A687() {
    A=nzv8(0xFF); B=nzv8(read8(0x01C0)); B=sub8(B,read8(0x01C2)); // A687..A68C
    if (C) goto candidate; // A68F
    (void)sub8(B,0x20); if (!C) goto adopt; // A691/A693
candidate:
    D=nzv16(read16(0x01E6)); D=sub16(D,read16(0x01E8)); D=asld(D); // A695..A69B
    D=sub16(D,read16(0x01EA)); if (N) goto cap; // A69C/A69F
    D=add16(D,read16(0x01EA)); // A6A1
adopt:
    write16(0x01EA,nzv16(D)); // A6A4
cap:
    D=nzv16(read16(0x01E8)); D=lsrd(D); D=lsrd(D); D=lsrd(D); // A6A7..A6AC
    D=sub16(D,read16(0x01EA)); if (!C) goto save_period; // A6AD/A6B0
    D=add16(D,read16(0x01EA)); write16(0x01EA,nzv16(D)); // A6B2/A6B5
save_period:
    D=nzv16(read16(0x01E8)); write16(0x01E6,nzv16(D)); // A6B8/A6BB
    D=lsrd(D); D=sub16(D,0x00E5); // A6BE/A6BF
    if (C) { D=add16(D,0x0134); goto publish; } // A6C2..A6C7
    D=lsrd(D); D=sub16(D,0x0127); // A6C9/A6CA
    if (!C) { D=add16(D,0x017E); goto publish; } // A6CD..A6D2
    D=add16(D,0x05F7); D=lsrd(D); D=lsrd(D); // A6D4..A6D8
publish:
    write16(0x083F,nzv16(D)); // A6D9
    A=nzv8(0x78); A=sub8(A,read8(0x00A7)); if (C) A=clear8(); // A6DC..A6E2
    B=nzv8(4); D=u16(A*B); C=bit(D,7); // A6E3/A6E5
    D=add16(D,read16(0x083F)); D=add16(D,read16(0x01EA)); write16(0x01EC,nzv16(D)); // A6E6..A6EC
    D=nzv16(read16(0x3FC0)); D=sub16(D,0x0027); D=sub16(D,read16(0x01EC)); // A6EF..A6F5
    if (C) { D=add16(D,read16(0x01EC)); write16(0x01EC,nzv16(D)); } // A6F8..A6FD
    transfer(0xA700);
}

/* Exact reviewed PC/byte anchors:
 * A687  86 FF  LDAA
 * A689  F6 01 C0  LDAB
 * A68C  F0 01 C2  SUBB
 * A68F  25 04  BCS
 * A691  C1 20  CMPB
 * A693  24 0F  BCC
 * A695  FC 01 E6  LDD
 * A698  B3 01 E8  SUBD
 * A69B  05  ASLD
 * A69C  B3 01 EA  SUBD
 * A69F  2B 06  BMI
 * A6A1  F3 01 EA  ADDD
 * A6A4  FD 01 EA  STD
 * A6A7  FC 01 E8  LDD
 * A6AA  04  LSRD
 * A6AB  04  LSRD
 * A6AC  04  LSRD
 * A6AD  B3 01 EA  SUBD
 * A6B0  24 06  BCC
 * A6B2  F3 01 EA  ADDD
 * A6B5  FD 01 EA  STD
 * A6B8  FC 01 E8  LDD
 * A6BB  FD 01 E6  STD
 * A6BE  04  LSRD
 * A6BF  83 00 E5  SUBD
 * A6C2  24 05  BCC
 * A6C4  C3 01 34  ADDD
 * A6C7  20 10  BRA
 * A6C9  04  LSRD
 * A6CA  83 01 27  SUBD
 * A6CD  25 05  BCS
 * A6CF  C3 01 7E  ADDD
 * A6D2  20 05  BRA
 * A6D4  C3 05 F7  ADDD
 * A6D7  04  LSRD
 * A6D8  04  LSRD
 * A6D9  FD 08 3F  STD
 * A6DC  86 78  LDAA
 * A6DE  90 A7  SUBA
 * A6E0  24 01  BCC
 * A6E2  4F  CLRA
 * A6E3  C6 04  LDAB
 * A6E5  3D  MUL
 * A6E6  F3 08 3F  ADDD
 * A6E9  F3 01 EA  ADDD
 * A6EC  FD 01 EC  STD
 * A6EF  FC 3F C0  LDD
 * A6F2  83 00 27  SUBD
 * A6F5  B3 01 EC  SUBD
 * A6F8  24 06  BCC
 * A6FA  F3 01 EC  ADDD
 * A6FD  FD 01 EC  STD
 */
