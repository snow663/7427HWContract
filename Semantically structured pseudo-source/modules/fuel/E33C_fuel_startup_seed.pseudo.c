/* BMHM $31 — $E33C–$E38C.
 * Suppressed enrichment reseeds still publish the two decay gains. The stopped path jumps directly to admission.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_startup_seed_E33C() {
LE33C: if ((read8(0x004F) & 0x10) == 0x10) transfer(0xE38F);
LE340: if ((read8(0x0004) & 0x08) == 0x08) goto LE376;
LE344: A=nzv8(read8(0x0006));
LE346: X=nzv16(0x4C33);
LE349: call_resident(0xF4C1,0xE34C);
LE34C: write8(0x02C8,nzv8(A));
LE34F: X=nzv16(0x452C);
LE352: A=nzv8(read8(0x0006));
LE354: call_resident(0xF4B6,0xE357);
LE357: write8(0x02CB,nzv8(A));
LE35A: X=nzv16(0x4536);
LE35D: A=nzv8(read8(0x0006));
LE35F: call_resident(0xF4B6,0xE362);
LE362: write8(0x02CC,nzv8(A));
LE365: X=nzv16(0x4C9D);
LE368: A=nzv8(read8(0x0006));
LE36A: call_resident(0xF4C1,0xE36D);
LE36D: write8(0x02C9,nzv8(A));
LE370: B=nzv8(read8(0x4929));
LE373: write8(0x02CA,nzv8(B));
LE376: X=nzv16(0x4CAE);
LE379: A=nzv8(read8(0x0006));
LE37B: call_resident(0xF4C1,0xE37E);
LE37E: write8(0x0267,nzv8(A));
LE381: X=nzv16(0x4540);
LE384: A=nzv8(read8(0x0006));
LE386: call_resident(0xF4B6,0xE389);
LE389: write8(0x01FF,nzv8(A));
LE38C: transfer(0xE477);
}

/* Exact reviewed PC/byte anchors:
 * E33C  12 4F 10 4F  BRSET
 * E340  12 04 08 32  BRSET
 * E344  96 06  LDAA
 * E346  CE 4C 33  LDX
 * E349  BD F4 C1  JSR
 * E34C  B7 02 C8  STAA
 * E34F  CE 45 2C  LDX
 * E352  96 06  LDAA
 * E354  BD F4 B6  JSR
 * E357  B7 02 CB  STAA
 * E35A  CE 45 36  LDX
 * E35D  96 06  LDAA
 * E35F  BD F4 B6  JSR
 * E362  B7 02 CC  STAA
 * E365  CE 4C 9D  LDX
 * E368  96 06  LDAA
 * E36A  BD F4 C1  JSR
 * E36D  B7 02 C9  STAA
 * E370  F6 49 29  LDAB
 * E373  F7 02 CA  STAB
 * E376  CE 4C AE  LDX
 * E379  96 06  LDAA
 * E37B  BD F4 C1  JSR
 * E37E  B7 02 67  STAA
 * E381  CE 45 40  LDX
 * E384  96 06  LDAA
 * E386  BD F4 B6  JSR
 * E389  B7 01 FF  STAA
 * E38C  7E E4 77  JMP
 */
