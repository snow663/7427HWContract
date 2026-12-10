/* BMHM $31 — $E30B–$E339.
 * Use separate fresh coolant reads and preserve gain saturation and publication order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_transient_gains_E30B() {
LE30B: A=nzv8(read8(0x0006));
LE30D: X=nzv16(0x4B16);
LE310: call_resident(0xF4B6,0xE313);
LE313: write8(0x0242,nzv8(A));
LE316: A=nzv8(read8(0x0006));
LE318: X=nzv16(0x4B71);
LE31B: call_resident(0xF4C1,0xE31E);
LE31E: B=nzv8(A);
LE31F: A=nzv8(read8(0x022F));
LE322: X=nzv16(0x4B82);
LE325: call_resident(0xF4C1,0xE328);
LE328: D=u16(A*B); C=bit(D,7);
LE329: D=asld(D);
LE32A: if (!C) goto LE32E;
LE32C: A=nzv8(0xFF);
LE32E: write8(0x023C,nzv8(A));
LE331: A=nzv8(read8(0x0006));
LE333: X=nzv16(0x4B93);
LE336: call_resident(0xF4C1,0xE339);
LE339: write8(0x023D,nzv8(A));
    transfer(0xE33C); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E30B  96 06  LDAA
 * E30D  CE 4B 16  LDX
 * E310  BD F4 B6  JSR
 * E313  B7 02 42  STAA
 * E316  96 06  LDAA
 * E318  CE 4B 71  LDX
 * E31B  BD F4 C1  JSR
 * E31E  16  TAB
 * E31F  B6 02 2F  LDAA
 * E322  CE 4B 82  LDX
 * E325  BD F4 C1  JSR
 * E328  3D  MUL
 * E329  05  ASLD
 * E32A  24 02  BCC
 * E32C  86 FF  LDAA
 * E32E  B7 02 3C  STAA
 * E331  96 06  LDAA
 * E333  CE 4B 93  LDX
 * E336  BD F4 C1  JSR
 * E339  B7 02 3D  STAA
 */
