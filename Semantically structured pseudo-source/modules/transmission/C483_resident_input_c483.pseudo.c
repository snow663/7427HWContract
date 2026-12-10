/* BMHM $31 — $C483–$C4E4.
 * Publish four separate priority selectors. Preserve the manual, performance, transmission-hot and coolant-hot precedence at each site.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_input_c483_C483() {
LC483: A=clear8();
LC484: if ((read8(0x009F) & 0x04) == 0) goto LC48C;
LC488: A=nzv8(A | 0x01);
LC48A: goto LC496;
LC48C: if ((read8(0x009F) & 0x02) == 0) goto LC494;
LC490: A=nzv8(A | 0x02);
LC492: goto LC496;
LC494: A=nzv8(A | 0x04);
LC496: write8(0x0080,nzv8(A));
LC498: A=nzv8(0x01);
LC49A: if ((read8(0x009F) & 0x04) == 0x04) goto LC4A0;
LC49E: A=nzv8(0x02);
LC4A0: write8(0x0082,nzv8(A));
LC4A2: A=clear8();
LC4A3: if ((read8(0x0087) & 0x02) == 0) goto LC4AB;
LC4A7: A=nzv8(A | 0x01);
LC4A9: goto LC4BD;
LC4AB: if ((read8(0x009F) & 0x04) == 0) goto LC4B3;
LC4AF: A=nzv8(A | 0x02);
LC4B1: goto LC4BD;
LC4B3: if ((read8(0x009F) & 0x02) == 0) goto LC4BB;
LC4B7: A=nzv8(A | 0x04);
LC4B9: goto LC4BD;
LC4BB: A=nzv8(A | 0x08);
LC4BD: write8(0x007F,nzv8(A));
LC4BF: A=clear8();
LC4C0: if ((read8(0x0087) & 0x04) == 0) goto LC4C8;
LC4C4: A=nzv8(A | 0x01);
LC4C6: goto LC4E2;
LC4C8: if ((read8(0x0087) & 0x02) == 0) goto LC4D0;
LC4CC: A=nzv8(A | 0x02);
LC4CE: goto LC4E2;
LC4D0: if ((read8(0x009F) & 0x04) == 0) goto LC4D8;
LC4D4: A=nzv8(A | 0x04);
LC4D6: goto LC4E2;
LC4D8: if ((read8(0x009F) & 0x02) == 0) goto LC4E0;
LC4DC: A=nzv8(A | 0x08);
LC4DE: goto LC4E2;
LC4E0: A=nzv8(A | 0x10);
LC4E2: write8(0x0081,nzv8(A));
LC4E4: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C483  4F  CLRA
 * C484  13 9F 04 04  BRCLR
 * C488  8A 01  ORAA
 * C48A  20 0A  BRA
 * C48C  13 9F 02 04  BRCLR
 * C490  8A 02  ORAA
 * C492  20 02  BRA
 * C494  8A 04  ORAA
 * C496  97 80  STAA
 * C498  86 01  LDAA
 * C49A  12 9F 04 02  BRSET
 * C49E  86 02  LDAA
 * C4A0  97 82  STAA
 * C4A2  4F  CLRA
 * C4A3  13 87 02 04  BRCLR
 * C4A7  8A 01  ORAA
 * C4A9  20 12  BRA
 * C4AB  13 9F 04 04  BRCLR
 * C4AF  8A 02  ORAA
 * C4B1  20 0A  BRA
 * C4B3  13 9F 02 04  BRCLR
 * C4B7  8A 04  ORAA
 * C4B9  20 02  BRA
 * C4BB  8A 08  ORAA
 * C4BD  97 7F  STAA
 * C4BF  4F  CLRA
 * C4C0  13 87 04 04  BRCLR
 * C4C4  8A 01  ORAA
 * C4C6  20 1A  BRA
 * C4C8  13 87 02 04  BRCLR
 * C4CC  8A 02  ORAA
 * C4CE  20 12  BRA
 * C4D0  13 9F 04 04  BRCLR
 * C4D4  8A 04  ORAA
 * C4D6  20 0A  BRA
 * C4D8  13 9F 02 04  BRCLR
 * C4DC  8A 08  ORAA
 * C4DE  20 02  BRA
 * C4E0  8A 10  ORAA
 * C4E2  97 81  STAA
 * C4E4  39  RTS
 */
