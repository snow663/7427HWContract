/* BMHM $31 — $C9C0–$C9F6.
 * Select a fault-qualified coolant substitute, filter it, and update the coolant-hot flag used by the selector.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state coolant_filter_C9C0() {
LC9C0: X=nzv16(0x5B00);
LC9C3: A=nzv8(read8(0x00A8));
LC9C5: if ((read8(u16(X+0x2B)) & 0x40) == 0) goto LC9CD;
LC9C9: if ((read8(0x0016) & 0x40) == 0x40) goto LC9D5;
LC9CD: if ((read8(u16(X+0x2B)) & 0x20) == 0) goto LC9D7;
LC9D1: if ((read8(0x0016) & 0x20) == 0) goto LC9D7;
LC9D5: A=nzv8(read8(u16(X+0x17)));
LC9D7: B=nzv8(0x80);
LC9D9: X=nzv16(read16(0x00A9));
LC9DB: Y=nzv16(0x5D0C);
LC9DF: call_resident(0xF436,0xC9E2);
LC9E2: write16(0x00A9,nzv16(D));
LC9E4: sub8(A,read8(0x5D04));
LC9E7: if (C || Z) goto LC9EE;
LC9E9: write8(0x0087,nzv8(read8(0x0087) | 0x04));
LC9EC: goto LC9F6;
LC9EE: sub8(A,read8(0x5D05));
LC9F1: if (!C) goto LC9F6;
LC9F3: write8(0x0087,nzv8(read8(0x0087) & 0xFB));
LC9F6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C9C0  CE 5B 00  LDX
 * C9C3  96 A8  LDAA
 * C9C5  1F 2B 40 04  BRCLR
 * C9C9  12 16 40 08  BRSET
 * C9CD  1F 2B 20 06  BRCLR
 * C9D1  13 16 20 02  BRCLR
 * C9D5  A6 17  LDAA
 * C9D7  C6 80  LDAB
 * C9D9  DE A9  LDX
 * C9DB  18 CE 5D 0C  LDY
 * C9DF  BD F4 36  JSR
 * C9E2  DD A9  STD
 * C9E4  B1 5D 04  CMPA
 * C9E7  23 05  BLS
 * C9E9  14 87 04  BSET
 * C9EC  20 08  BRA
 * C9EE  B1 5D 05  CMPA
 * C9F1  24 03  BCC
 * C9F3  15 87 04  BCLR
 * C9F6  39  RTS
 */
