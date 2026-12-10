/* BMHM $31 — $E2C8–$E2F8.
 * Use the last published air-rate high byte for MAT blend. Publish the temperature-dependent denominator.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state charge_temperature_E2C8() {
LE2C8: A=nzv8(read8(0x0006));
LE2CA: X=nzv16(0x400B);
LE2CD: if ((read8(X) & 0x40) == 0) goto LE2ED;
LE2D1: A=nzv8(read8(0x0232));
LE2D4: X=nzv16(0x4AE3);
LE2D7: call_resident(0xF4C1,0xE2DA);
LE2DA: B=nzv8(read8(0x0006));
LE2DC: B=sub8(B,read8(0x022F));
LE2DF: if (!C) goto LE2E2;
LE2E1: B=clear8();
LE2E2: D=u16(A*B); C=bit(D,7);
LE2E3: D=asld(D);
LE2E4: if (C) goto LE2EB;
LE2E6: A=add8(A,read8(0x022F));
LE2E9: if (!C) goto LE2ED;
LE2EB: A=nzv8(0xFF);
LE2ED: X=nzv16(0x4AF4);
LE2F0: call_resident(0xF4C1,0xE2F3);
LE2F3: B=clear8();
LE2F4: D=lsrd(D);
LE2F5: D=add16(D,0x7480);
LE2F8: write16(0x0236,nzv16(D));
    transfer(0xE2FB); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E2C8  96 06  LDAA
 * E2CA  CE 40 0B  LDX
 * E2CD  1F 00 40 1C  BRCLR
 * E2D1  B6 02 32  LDAA
 * E2D4  CE 4A E3  LDX
 * E2D7  BD F4 C1  JSR
 * E2DA  D6 06  LDAB
 * E2DC  F0 02 2F  SUBB
 * E2DF  24 01  BCC
 * E2E1  5F  CLRB
 * E2E2  3D  MUL
 * E2E3  05  ASLD
 * E2E4  25 05  BCS
 * E2E6  BB 02 2F  ADDA
 * E2E9  24 02  BCC
 * E2EB  86 FF  LDAA
 * E2ED  CE 4A F4  LDX
 * E2F0  BD F4 C1  JSR
 * E2F3  5F  CLRB
 * E2F4  04  LSRD
 * E2F5  C3 74 80  ADDD
 * E2F8  FD 02 36  STD
 */
