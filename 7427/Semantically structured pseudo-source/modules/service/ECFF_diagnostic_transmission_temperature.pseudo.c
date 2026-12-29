/* BMHM $31 — $ECFF–$ED3E.
 * Preserve distinct rising and falling thresholds, entry-only sensor inhibit and the full word timer.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_transmission_temperature_ECFF() {
LECFF: if ((read8(0x003B) & 0x04) == 0x04) goto LED3E;
LED03: X=nzv16(0x5B00);
LED06: if ((read8(u16(X+0x07)) & 0x08) == 0) goto LED36;
LED0A: Y=nzv16(read16(0x017A));
LED0E: A=nzv8(read8(0x00B5));
LED10: if ((read8(0x001D) & 0x08) == 0) goto LED24;
LED14: sub8(A,read8(u16(X+0x9E)));
LED16: if (!C) goto LED36;
LED18: Y=inc16_z(Y);
LED1A: sub16(Y,read16(u16(X+0xA0)));
LED1D: if (C) goto LED3A;
LED1F: write8(0x001D,nzv8(read8(0x001D) & 0xF7));
LED22: goto LED36;
LED24: sub8(A,read8(u16(X+0x9F)));
LED26: if (C) goto LED36;
LED28: if ((read8(0x001B) & 0x40) == 0x40) goto LED36;
LED2C: Y=inc16_z(Y);
LED2E: sub16(Y,read16(u16(X+0xA0)));
LED31: if (C) goto LED3A;
LED33: write8(0x001D,nzv8(read8(0x001D) | 0x08));
LED36: Y=nzv16(0x0000);
LED3A: write16(0x017A,nzv16(Y));
LED3E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * ECFF  12 3B 04 3B  BRSET
 * ED03  CE 5B 00  LDX
 * ED06  1F 07 08 2C  BRCLR
 * ED0A  18 FE 01 7A  LDY
 * ED0E  96 B5  LDAA
 * ED10  13 1D 08 10  BRCLR
 * ED14  A1 9E  CMPA
 * ED16  24 1E  BCC
 * ED18  18 08  INY
 * ED1A  1A AC A0  CPY
 * ED1D  25 1B  BCS
 * ED1F  15 1D 08  BCLR
 * ED22  20 12  BRA
 * ED24  A1 9F  CMPA
 * ED26  25 0E  BCS
 * ED28  12 1B 40 0A  BRSET
 * ED2C  18 08  INY
 * ED2E  1A AC A0  CPY
 * ED31  25 07  BCS
 * ED33  14 1D 08  BSET
 * ED36  18 CE 00 00  LDY
 * ED3A  18 FF 01 7A  STY
 * ED3E  39  RTS
 */
