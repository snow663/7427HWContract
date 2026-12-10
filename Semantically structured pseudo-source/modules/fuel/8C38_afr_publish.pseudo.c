/* BMHM $31 — $8C38–$8C70.
 * Service AFR has priority over the optional $1800 call, which stacks $8C6D.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state afr_publish_8C38() {
L8C38: A=nzv8(read8(0x01D9));
L8C3B: write8(0x01DB,nzv8(A));
L8C3E: if ((read8(0x0052) & 0x40) == 0) goto L8C53;
L8C42: A=nzv8(read8(0x0232));
L8C45: X=nzv16(0x4999);
L8C48: call_resident(0xF4C1,0x8C4B);
L8C4B: sub8(A,read8(0x024A));
L8C4E: if (!C && !Z) goto L8C53;
L8C50: write8(0x024A,nzv8(A));
L8C53: if ((read8(0x003B) & 0x10) == 0) goto L8C66;
L8C57: A=nzv8(read8(0x0395));
L8C5A: nzv8(A & 0x04);
L8C5C: if (Z) goto L8C66;
L8C5E: A=nzv8(read8(0x0397));
L8C61: write8(0x024A,nzv8(A));
L8C64: goto L8C6D;
L8C66: if ((read8(0x0086) & 0x40) == 0) goto L8C6D;
L8C6A: call_external(0x1800,0x8C6D);
L8C6D: A=nzv8(read8(0x024A));
L8C70: write8(0x024B,nzv8(A));
    transfer(0x8C73); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8C38  B6 01 D9  LDAA
 * 8C3B  B7 01 DB  STAA
 * 8C3E  13 52 40 11  BRCLR
 * 8C42  B6 02 32  LDAA
 * 8C45  CE 49 99  LDX
 * 8C48  BD F4 C1  JSR
 * 8C4B  B1 02 4A  CMPA
 * 8C4E  22 03  BHI
 * 8C50  B7 02 4A  STAA
 * 8C53  13 3B 10 0F  BRCLR
 * 8C57  B6 03 95  LDAA
 * 8C5A  85 04  BITA
 * 8C5C  27 08  BEQ
 * 8C5E  B6 03 97  LDAA
 * 8C61  B7 02 4A  STAA
 * 8C64  20 07  BRA
 * 8C66  13 86 40 03  BRCLR
 * 8C6A  BD 18 00  JSR
 * 8C6D  B6 02 4A  LDAA
 * 8C70  B7 02 4B  STAA
 */
