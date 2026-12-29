/* BMHM $31 — $CC35–$CC79.
 * Seed stopped coolant and oxygen, test the stack sentinel and mask interrupts around the board RMW before register refresh.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state slow_register_service_CC35() {
LCC35: if ((read8(0x004F) & 0x80) == 0x80) goto LCC48;
LCC39: A=nzv8(read8(0x0006));
LCC3B: write8(0x0282,nzv8(A));
LCC3E: B=clear8();
LCC3F: A=nzv8(read8(0x48BE));
LCC42: write16(0x01D0,nzv16(D));
LCC45: write8(0x01D5,nzv8(A));
LCC48: goto LCC4B;
LCC4B: A=nzv8(read8(0x03B0));
LCC4E: if (Z) goto LCC53;
LCC50: write8(0x003A,nzv8(read8(0x003A) | 0x10));
LCC53: X=nzv16(0x3000);
LCC56: write8(u16(X+0x22),nzv8(read8(u16(X+0x22)) | 0xA0));
LCC59: I=1;
LCC5A: D=nzv16(read16(0x3FFC));
LCC5D: B=nzv8(B & 0xFE);
LCC5F: Y=nzv16(0x400B);
LCC63: if ((read8(Y) & 0x01) == 0x01) goto LCC6E;
LCC68: B=nzv8(B | 0x32);
LCC6A: A=nzv8(A | 0xF9);
LCC6C: goto LCC72;
LCC6E: B=nzv8(B | 0x12);
LCC70: A=nzv8(A | 0x79);
LCC72: call_resident(0xF3ED,0xCC75);
LCC75: write16(0x3FFC,nzv16(D));
LCC78: cli_with_admission_rule();
LCC79: write8(0x004C,nzv8(read8(0x004C) & 0x7F));
    transfer(0xCC7C); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * CC35  12 4F 80 0F  BRSET
 * CC39  96 06  LDAA
 * CC3B  B7 02 82  STAA
 * CC3E  5F  CLRB
 * CC3F  B6 48 BE  LDAA
 * CC42  FD 01 D0  STD
 * CC45  B7 01 D5  STAA
 * CC48  7E CC 4B  JMP
 * CC4B  B6 03 B0  LDAA
 * CC4E  27 03  BEQ
 * CC50  14 3A 10  BSET
 * CC53  CE 30 00  LDX
 * CC56  1C 22 A0  BSET
 * CC59  0F  SEI
 * CC5A  FC 3F FC  LDD
 * CC5D  C4 FE  ANDB
 * CC5F  18 CE 40 0B  LDY
 * CC63  18 1E 00 01 06  BRSET
 * CC68  CA 32  ORAB
 * CC6A  8A F9  ORAA
 * CC6C  20 04  BRA
 * CC6E  CA 12  ORAB
 * CC70  8A 79  ORAA
 * CC72  BD F3 ED  JSR
 * CC75  FD 3F FC  STD
 * CC78  0E  CLI
 * CC79  15 4C 80  BCLR
 */
