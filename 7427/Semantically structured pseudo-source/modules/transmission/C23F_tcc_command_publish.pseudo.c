/* BMHM $31 — $C23F–$C270.
 * Preserve the ordered lower/upper limit comparisons, command publication and E9 reconstruction or clear path.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_command_publish_C23F() {
LC23F: D=nzv16(read16(0x012B));
LC242: sub16(D,read16(0x00F3));
LC245: if (!C) goto LC251;
LC247: D=nzv16(read16(0x0129));
LC24A: sub16(D,read16(0x00F3));
LC24D: if (C || Z) goto LC251;
LC24F: D=nzv16(read16(0x00F3));
LC251: write16(0x0126,nzv16(D));
LC254: D=sub16(D,read16(0x00F1));
LC256: A=ror8(A);
LC257: A=add8(A,0x00,C);
LC259: if (!V) goto LC25C;
LC25B: A=dec8(A);
LC25C: write8(0x00E9,nzv8(A));
LC25E: goto LC270;
LC260: A=clear8();
LC261: B=clear8();
LC262: write16(0x011F,nzv16(D));
LC265: write8(0x0089,nzv8(read8(0x0089) & 0x8F));
LC268: write8(0x008A,nzv8(read8(0x008A) & 0xBF));
LC26B: A=clear8();
LC26C: B=clear8();
LC26D: write16(0x0126,nzv16(D));
LC270: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C23F  FC 01 2B  LDD
 * C242  1A 93 F3  CPD
 * C245  24 0A  BCC
 * C247  FC 01 29  LDD
 * C24A  1A 93 F3  CPD
 * C24D  23 02  BLS
 * C24F  DC F3  LDD
 * C251  FD 01 26  STD
 * C254  93 F1  SUBD
 * C256  46  RORA
 * C257  89 00  ADCA
 * C259  28 01  BVC
 * C25B  4A  DECA
 * C25C  97 E9  STAA
 * C25E  20 10  BRA
 * C260  4F  CLRA
 * C261  5F  CLRB
 * C262  FD 01 1F  STD
 * C265  15 89 70  BCLR
 * C268  15 8A 40  BCLR
 * C26B  4F  CLRA
 * C26C  5F  CLRB
 * C26D  FD 01 26  STD
 * C270  39  RTS
 */
