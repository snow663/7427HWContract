/* BMHM $31 — $C8D6–$C8FC.
 * Select the ADC conversion table using the channel state and publish the raw transmission temperature coordinate.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_temperature_input_C8D6() {
LC8D6: A=nzv8(read8(0x00A5));
LC8D8: X=nzv16(0xFC45);
LC8DB: if ((read8(0x0043) & 0x80) == 0x80) goto LC8E6;
LC8DF: if ((read8(0x004E) & 0x02) == 0x02) goto LC8E6;
LC8E3: X=nzv16(0xFD45);
LC8E6: B=nzv8(A);
LC8E7: X=u16(X+B);
LC8E8: A=nzv8(read8(X));
LC8EA: sub8(A,0x78);
LC8EC: if (!C && !Z) goto LC8F7;
LC8EE: sub8(A,0x6A);
LC8F0: if (!C && !Z) goto LC8FA;
LC8F2: write8(0x004E,nzv8(read8(0x004E) | 0x02));
LC8F5: goto LC8FA;
LC8F7: write8(0x004E,nzv8(read8(0x004E) & 0xFD));
LC8FA: write8(0x00B4,nzv8(A));
LC8FC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C8D6  96 A5  LDAA
 * C8D8  CE FC 45  LDX
 * C8DB  12 43 80 07  BRSET
 * C8DF  12 4E 02 03  BRSET
 * C8E3  CE FD 45  LDX
 * C8E6  16  TAB
 * C8E7  3A  ABX
 * C8E8  A6 00  LDAA
 * C8EA  81 78  CMPA
 * C8EC  22 09  BHI
 * C8EE  81 6A  CMPA
 * C8F0  22 08  BHI
 * C8F2  14 4E 02  BSET
 * C8F5  20 03  BRA
 * C8F7  15 4E 02  BCLR
 * C8FA  97 B4  STAA
 * C8FC  39  RTS
 */
