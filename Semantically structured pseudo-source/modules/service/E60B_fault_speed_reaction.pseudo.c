/* BMHM $31 — $E60B–$E62C.
 * Try the masked VSS fault before the masked output-speed fault.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state fault_speed_reaction_E60B() {
LE60B: A=nzv8(read8(0x5B35));
LE60E: A=nzv8(~A); C=1;
LE60F: A=nzv8(A & read8(0x5B2C));
LE612: A=nzv8(A & read8(0x0017));
LE614: A=nzv8(A & 0x20);
LE616: if (!Z) goto LE625;
LE618: A=nzv8(read8(0x5B3A));
LE61B: A=nzv8(~A); C=1;
LE61C: A=nzv8(A & read8(0x5B31));
LE61F: A=nzv8(A & read8(0x001C));
LE621: A=nzv8(A & 0x04);
LE623: if (Z) goto LE629;
LE625: write8(0x0098,nzv8(read8(0x0098) | 0x02));
LE628: PC=pull16(); transfer(PC);
LE629: write8(0x0098,nzv8(read8(0x0098) & 0xFD));
LE62C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E60B  B6 5B 35  LDAA
 * E60E  43  COMA
 * E60F  B4 5B 2C  ANDA
 * E612  94 17  ANDA
 * E614  84 20  ANDA
 * E616  26 0D  BNE
 * E618  B6 5B 3A  LDAA
 * E61B  43  COMA
 * E61C  B4 5B 31  ANDA
 * E61F  94 1C  ANDA
 * E621  84 04  ANDA
 * E623  27 04  BEQ
 * E625  14 98 02  BSET
 * E628  39  RTS
 * E629  15 98 02  BCLR
 * E62C  39  RTS
 */
