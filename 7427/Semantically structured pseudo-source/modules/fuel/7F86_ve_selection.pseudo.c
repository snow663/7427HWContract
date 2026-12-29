/* BMHM $31 — $7F86–$7FD5.
 * Choose a VE table using live TPS, VSS and RPM with separate idle-route
 * reset qualification after interpolation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state ve_selection_7F86() {
L7F86: B=nzv8(read8(0x01C0));
L7F89: sub8(B,0x40);
L7F8B: if (C || Z) goto L7F92;
L7F8D: B=lsr8(B);
L7F8E: B=add8(B,0x00,C);
L7F90: B=add8(B,0x20);
L7F92: A=nzv8(read8(0x01D9));
L7F95: sub8(A,read8(0x48DA));
L7F98: if (!C) goto L7FA8;
L7F9A: A=nzv8(read8(0x0284));
L7F9D: sub8(A,read8(0x48D8));
L7FA0: if (!C) goto L7FA8;
L7FA2: A=nzv8(read8(0x0062));
L7FA4: sub8(A,0x48);
L7FA6: if (C) goto L7FB5;
L7FA8: A=nzv8(read8(0x0062));
L7FAA: X=nzv16(0x49D5);
L7FAD: write8(0x004F,nzv8(read8(0x004F) | 0x08));
L7FB0: call_resident(0xF4DE,0x7FB3);
L7FB3: goto L7FD5;
L7FB5: A=nzv8(read8(0x0063));
L7FB7: sub8(A,0x90);
L7FB9: if (C || Z) goto L7FBD;
L7FBB: A=nzv8(0x90);
L7FBD: X=nzv16(0x4A88);
L7FC0: call_resident(0xF4DE,0x7FC3);
L7FC3: if ((read8(0x004F) & 0x08) == 0) goto L7FD5;
L7FC7: B=nzv8(read8(0x020F));
L7FCA: sub8(B,read8(0x490F));
L7FCD: if (!C && !Z) goto L7FD2;
L7FCF: write8(0x004F,nzv8(read8(0x004F) | 0x20));
L7FD2: write8(0x004F,nzv8(read8(0x004F) & 0xF7));
L7FD5: write8(0x0231,nzv8(A));
    transfer(0x7FD8); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 7F86  F6 01 C0  LDAB
 * 7F89  C1 40  CMPB
 * 7F8B  23 05  BLS
 * 7F8D  54  LSRB
 * 7F8E  C9 00  ADCB
 * 7F90  CB 20  ADDB
 * 7F92  B6 01 D9  LDAA
 * 7F95  B1 48 DA  CMPA
 * 7F98  24 0E  BCC
 * 7F9A  B6 02 84  LDAA
 * 7F9D  B1 48 D8  CMPA
 * 7FA0  24 06  BCC
 * 7FA2  96 62  LDAA
 * 7FA4  81 48  CMPA
 * 7FA6  25 0D  BCS
 * 7FA8  96 62  LDAA
 * 7FAA  CE 49 D5  LDX
 * 7FAD  14 4F 08  BSET
 * 7FB0  BD F4 DE  JSR
 * 7FB3  20 20  BRA
 * 7FB5  96 63  LDAA
 * 7FB7  81 90  CMPA
 * 7FB9  23 02  BLS
 * 7FBB  86 90  LDAA
 * 7FBD  CE 4A 88  LDX
 * 7FC0  BD F4 DE  JSR
 * 7FC3  13 4F 08 0E  BRCLR
 * 7FC7  F6 02 0F  LDAB
 * 7FCA  F1 49 0F  CMPB
 * 7FCD  22 03  BHI
 * 7FCF  14 4F 20  BSET
 * 7FD2  15 4F 08  BCLR
 * 7FD5  B7 02 31  STAA
 */
