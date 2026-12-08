/* BMHM $31 — A792..A7D4;33 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_egr.c
 * Finding: Inactive path writes bias word. Active mode samples fraction before mode selection; vacuum mode uses byte NEG and piecewise capped column. F459 returns filtered word in D and STD preserves live D for A7D7.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_egr_A792() {
    A=nzv8(read8(0x413E)); B=clear8(); // A792/A795
    if (!(read8(0x006E)&0x80)) goto publish; // A796
    X=nzv16(0x485F); B=nzv8(read8(0x01B2)); A=nzv8(0xC0); D=u16(A*B); C=bit(D,7); B=nzv8(A); // A79A..A7A3
    A=nzv8(read8(X)); if (!Z) { // A7A4/A7A6
        B=nzv8(read8(0x01C9)); B=neg8(B); (void)sub8(B,0x40); // A7A8..A7AC
        if (C||Z) B=aslb(B); // A7AE..A7B1
        else { B=sub8(B,0x40); B=lsrb(B); B=add8(B,0x80,0); (void)sub8(B,0xC0); if (!C&&!Z) B=nzv8(0xC0); } // A7B3..A7BC
    }
    A=nzv8(read8(0x0062)); (void)sub8(A,0xA0); if (!C&&!Z) A=nzv8(0xA0); // A7BE..A7C4
    A=lsra(A); X=inc16_z(X); call_resident(0xF4DE,0xA7CB); // A7C6..A7C8
    B=nzv8(read8(0x485E)); X=nzv16(read16(0x01F4)); call_resident(0xF459,0xA7D4); // A7CB..A7D1
publish:
    write16(0x01F4,nzv16(D)); transfer(0xA7D7); // A7D4
}

/* Exact reviewed PC/byte anchors:
 * A792  B6 41 3E  LDAA
 * A795  5F  CLRB
 * A796  13 6E 80 3A  BRCLR
 * A79A  CE 48 5F  LDX
 * A79D  F6 01 B2  LDAB
 * A7A0  86 C0  LDAA
 * A7A2  3D  MUL
 * A7A3  16  TAB
 * A7A4  A6 00  LDAA
 * A7A6  27 16  BEQ
 * A7A8  F6 01 C9  LDAB
 * A7AB  50  NEGB
 * A7AC  C1 40  CMPB
 * A7AE  22 03  BHI
 * A7B0  58  ASLB
 * A7B1  20 0B  BRA
 * A7B3  C0 40  SUBB
 * A7B5  54  LSRB
 * A7B6  CB 80  ADDB
 * A7B8  C1 C0  CMPB
 * A7BA  23 02  BLS
 * A7BC  C6 C0  LDAB
 * A7BE  96 62  LDAA
 * A7C0  81 A0  CMPA
 * A7C2  23 02  BLS
 * A7C4  86 A0  LDAA
 * A7C6  44  LSRA
 * A7C7  08  INX
 * A7C8  BD F4 DE  JSR
 * A7CB  F6 48 5E  LDAB
 * A7CE  FE 01 F4  LDX
 * A7D1  BD F4 59  JSR
 * A7D4  FD 01 F4  STD
 */
