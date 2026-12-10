/* BMHM $31 — $E43C–$E474.
 * A nonzero hold decrements when the upper phase nibble is zero. Spark decay is independent of AFR hold.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fuel_startup_spark_decay_E43C() {
LE43C: A=nzv8(read8(0x02CC));
LE43F: if (Z) goto LE44C;
LE441: A=nzv8(read8(0x0002));
LE443: A=nzv8(A & 0xF0);
LE445: if (!Z) transfer(0xE477);
LE447: write8(0x02CC,dec8(read8(0x02CC)));
LE44A: transfer(0xE477);
LE44C: A=nzv8(read8(0x02CB));
LE44F: if (Z) transfer(0xE477);
LE451: A=nzv8(read8(0x0200));
LE454: if (Z) goto LE45B;
LE456: write8(0x0200,dec8(read8(0x0200)));
LE459: transfer(0xE477);
LE45B: A=nzv8(read8(0x0232));
LE45E: sub8(A,0x40);
LE460: if (C || Z) goto LE464;
LE462: A=nzv8(0x40);
LE464: X=nzv16(0x44D0);
LE467: call_resident(0xF4C1,0xE46A);
LE46A: write8(0x0200,nzv8(A));
LE46D: A=nzv8(read8(0x02CB));
LE470: B=nzv8(read8(0x01FF));
LE473: D=u16(A*B); C=bit(D,7);
LE474: write8(0x02CB,nzv8(A));
    transfer(0xE477); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E43C  B6 02 CC  LDAA
 * E43F  27 0B  BEQ
 * E441  96 02  LDAA
 * E443  84 F0  ANDA
 * E445  26 30  BNE
 * E447  7A 02 CC  DEC
 * E44A  20 2B  BRA
 * E44C  B6 02 CB  LDAA
 * E44F  27 26  BEQ
 * E451  B6 02 00  LDAA
 * E454  27 05  BEQ
 * E456  7A 02 00  DEC
 * E459  20 1C  BRA
 * E45B  B6 02 32  LDAA
 * E45E  81 40  CMPA
 * E460  23 02  BLS
 * E462  86 40  LDAA
 * E464  CE 44 D0  LDX
 * E467  BD F4 C1  JSR
 * E46A  B7 02 00  STAA
 * E46D  B6 02 CB  LDAA
 * E470  F6 01 FF  LDAB
 * E473  3D  MUL
 * E474  B7 02 CB  STAA
 */
