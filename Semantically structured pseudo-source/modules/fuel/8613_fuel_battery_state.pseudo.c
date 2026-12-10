/* BMHM $31 — $8613–$863C.
 * Low battery asserts the inhibit latch and clears MAP sampling. Recovery
 * captures the board counter before clearing an existing inhibit latch.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state fuel_battery_state_8613() {
L8613: A=nzv8(read8(0x00A7));
L8615: sub8(A,0x5A);
L8617: if (!C) goto L8625;
L8619: sub8(A,0x28);
L861B: if (!C) goto L863C;
L861D: write8(0x0044,nzv8(read8(0x0044) | 0x10));
L8620: write8(0x0050,nzv8(read8(0x0050) & 0xFE));
L8623: goto L863C;
L8625: if (!(read8(0x0044) & 0x10)) goto L862F;
L8629: X=nzv16(read16(0x3FCA));
L862C: write16(0x0205,nzv16(X));
L862F: write8(0x0044,nzv8(read8(0x0044) & 0xEF));
L8632: A=nzv8(read8(0x400C));
L8635: nzv8(A & 0x01);
L8637: if (Z) goto L863C;
L8639: write8(0x0050,nzv8(read8(0x0050) | 0x01));
L863C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 8613  96 A7  LDAA
 * 8615  81 5A  CMPA
 * 8617  24 0C  BCC
 * 8619  81 28  CMPA
 * 861B  24 1F  BCC
 * 861D  14 44 10  BSET
 * 8620  15 50 01  BCLR
 * 8623  20 17  BRA
 * 8625  13 44 10 06  BRCLR
 * 8629  FE 3F CA  LDX
 * 862C  FF 02 05  STX
 * 862F  15 44 10  BCLR
 * 8632  B6 40 0C  LDAA
 * 8635  85 01  BITA
 * 8637  27 03  BEQ
 * 8639  14 50 01  BSET
 * 863C  39  RTS
 */
