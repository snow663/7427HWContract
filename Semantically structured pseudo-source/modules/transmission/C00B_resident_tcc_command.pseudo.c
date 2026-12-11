/* BMHM $31 — $C00B–$C067.
 * Return immediately during absolute service, give apply priority, and preserve the hold counter and retained flags across clearing.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_tcc_command_C00B() {
LC00B: if ((read8(0x008A) & 0x10) == 0x10) goto LC01A;
LC00F: if ((read8(0x008B) & 0x04) == 0x04) goto LC020;
LC013: if ((read8(0x008B) & 0x02) == 0x02) goto LC01D;
LC017: transfer(0xC260);
LC01A: transfer(0xC2D5);
LC01D: transfer(0xC180);
LC020: if ((read8(0x0087) & 0x02) == 0x02) goto LC045;
LC024: if ((read8(0x008B) & 0x80) == 0) goto LC045;
LC028: D=nzv16(read16(0x011F));
LC02B: sub16(D,read16(0x0121));
LC02F: if (!C) goto LC042;
LC031: write8(0x008B,nzv8(read8(0x008B) | 0x40));
LC034: D=add16(D,0x0001);
LC037: if (!C) goto LC03C;
LC039: D=nzv16(0xFFFF);
LC03C: write16(0x011F,nzv16(D));
LC03F: transfer(0xC265);
LC042: write8(0x008B,nzv8(read8(0x008B) & 0x7F));
LC045: A=clear8();
LC046: B=clear8();
LC047: write16(0x011F,nzv16(D));
LC04A: write8(0x008B,nzv8(read8(0x008B) & 0xBF));
LC04D: if ((read8(0x0089) & 0x40) == 0x40) transfer(0xC069);
LC051: write8(0x008B,nzv8(read8(0x008B) | 0x10));
LC054: write8(0x0089,nzv8(read8(0x0089) | 0x40));
LC057: write8(0x0089,nzv8(read8(0x0089) & 0xEF));
LC05A: A=clear8();
LC05B: write8(0x0125,nzv8(A));
LC05E: write8(0x012D,nzv8(A));
LC061: write8(0x012E,nzv8(A));
LC064: A=nzv8(read8(0x6ADD));
LC067: write8(0x00E7,nzv8(A));
    transfer(0xC069); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * C00B  12 8A 10 0B  BRSET
 * C00F  12 8B 04 0D  BRSET
 * C013  12 8B 02 06  BRSET
 * C017  7E C2 60  JMP
 * C01A  7E C2 D5  JMP
 * C01D  7E C1 80  JMP
 * C020  12 87 02 21  BRSET
 * C024  13 8B 80 1D  BRCLR
 * C028  FC 01 1F  LDD
 * C02B  1A B3 01 21  CPD
 * C02F  24 11  BCC
 * C031  14 8B 40  BSET
 * C034  C3 00 01  ADDD
 * C037  24 03  BCC
 * C039  CC FF FF  LDD
 * C03C  FD 01 1F  STD
 * C03F  7E C2 65  JMP
 * C042  15 8B 80  BCLR
 * C045  4F  CLRA
 * C046  5F  CLRB
 * C047  FD 01 1F  STD
 * C04A  15 8B 40  BCLR
 * C04D  12 89 40 18  BRSET
 * C051  14 8B 10  BSET
 * C054  14 89 40  BSET
 * C057  15 89 10  BCLR
 * C05A  4F  CLRA
 * C05B  B7 01 25  STAA
 * C05E  B7 01 2D  STAA
 * C061  B7 01 2E  STAA
 * C064  B6 6A DD  LDAA
 * C067  97 E7  STAA
 */
