/* BMHM $31 — $CD2E–$CD8D.
 * Preserve the two-observation battery clear, stopped-output overrides, and AIR and purge word writes.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state air_purge_publication_CD2E() {
LCD2E: A=nzv8(read8(0x00A7));
LCD30: sub8(A,0xAB);
LCD32: if (C) goto LCD3D;
LCD34: if ((read8(0x0051) & 0x10) == 0x10) goto LCD58;
LCD38: write8(0x0051,nzv8(read8(0x0051) | 0x10));
LCD3B: goto LCD40;
LCD3D: write8(0x0051,nzv8(read8(0x0051) & 0xEF));
LCD40: if ((read8(0x004F) & 0x80) == 0x80) goto LCD67;
LCD44: if ((read8(0x0071) & 0x80) == 0) goto LCD58;
LCD48: A=nzv8(0xFF);
LCD4A: write8(0x01D6,nzv8(A));
LCD4D: write8(0x0046,nzv8(read8(0x0046) | 0x04));
LCD50: write8(0x0041,nzv8(read8(0x0041) | 0x10));
LCD53: write8(0x0052,nzv8(read8(0x0052) | 0x08));
LCD56: goto LCD67;
LCD58: clear_memory8(0x01D6);
LCD5B: write8(0x0046,nzv8(read8(0x0046) & 0xFB));
LCD5E: write8(0x0053,nzv8(read8(0x0053) & 0xFB));
LCD61: write8(0x0041,nzv8(read8(0x0041) & 0xEF));
LCD64: write8(0x0052,nzv8(read8(0x0052) & 0xF7));
LCD67: D=nzv16(0xDFFF);
LCD6A: if ((read8(0x0046) & 0x04) == 0x04) goto LCD71;
LCD6E: D=nzv16(0xD000);
LCD71: write16(0x3FDA,nzv16(D));
LCD74: if ((read8(0x003B) & 0x10) == 0) goto LCD84;
LCD78: X=nzv16(0x0393);
LCD7B: if ((read8(X) & 0x04) == 0) goto LCD84;
LCD7F: B=nzv8(read8(0x0394));
LCD82: goto LCD87;
LCD84: B=nzv8(read8(0x01D6));
LCD87: A=clear8();
LCD88: D=asld(D);
LCD89: D=asld(D);
LCD8A: D=asld(D);
LCD8B: A=nzv8(A | 0xB0);
LCD8D: write16(0x3FD6,nzv16(D));
    transfer(0xCD90); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * CD2E  96 A7  LDAA
 * CD30  81 AB  CMPA
 * CD32  25 09  BCS
 * CD34  12 51 10 20  BRSET
 * CD38  14 51 10  BSET
 * CD3B  20 03  BRA
 * CD3D  15 51 10  BCLR
 * CD40  12 4F 80 23  BRSET
 * CD44  13 71 80 10  BRCLR
 * CD48  86 FF  LDAA
 * CD4A  B7 01 D6  STAA
 * CD4D  14 46 04  BSET
 * CD50  14 41 10  BSET
 * CD53  14 52 08  BSET
 * CD56  20 0F  BRA
 * CD58  7F 01 D6  CLR
 * CD5B  15 46 04  BCLR
 * CD5E  15 53 04  BCLR
 * CD61  15 41 10  BCLR
 * CD64  15 52 08  BCLR
 * CD67  CC DF FF  LDD
 * CD6A  12 46 04 03  BRSET
 * CD6E  CC D0 00  LDD
 * CD71  FD 3F DA  STD
 * CD74  13 3B 10 0C  BRCLR
 * CD78  CE 03 93  LDX
 * CD7B  1F 00 04 05  BRCLR
 * CD7F  F6 03 94  LDAB
 * CD82  20 03  BRA
 * CD84  F6 01 D6  LDAB
 * CD87  4F  CLRA
 * CD88  05  ASLD
 * CD89  05  ASLD
 * CD8A  05  ASLD
 * CD8B  8A B0  ORAA
 * CD8D  FD 3F D6  STD
 */
