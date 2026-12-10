/* BMHM $31 — inverse brake input qualification. The count is tested before
 * increment, and the input is reread after clearing the debounced bit.
 */
machine_state brake_filter_7D21() {
L7D21: if (!(read8(0x004D) & 2)) goto L7D2B;
L7D25: if (read8(0x009C) & 1) goto L7D34;
L7D29: goto L7D2F;
L7D2B: if (!(read8(0x009C) & 1)) goto L7D34;
L7D2F: clear_memory8(0x00FB);
L7D32: goto L7D4A;
L7D34: B=nzv8(read8(0x00FB));
L7D36: sub8(B,read8(0x5D06));
L7D39: if (!C) goto L7D40;
L7D3B: B=inc8(B);
L7D3C: write8(0x00FB,nzv8(B));
L7D3E: goto L7D4A;
L7D40: write8(0x009C,nzv8(read8(0x009C) & 0xFE));
L7D43: if (read8(0x004D) & 2) goto L7D4A;
L7D47: write8(0x009C,nzv8(read8(0x009C) | 1));
L7D4A: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7D21  13 4D 02 06  BRCLR
 * 7D25  12 9C 01 0B  BRSET
 * 7D29  20 04  BRA
 * 7D2B  13 9C 01 05  BRCLR
 * 7D2F  7F 00 FB  CLR
 * 7D32  20 16  BRA
 * 7D34  D6 FB  LDAB
 * 7D36  F1 5D 06  CMPB
 * 7D39  24 05  BCC
 * 7D3B  5C  INCB
 * 7D3C  D7 FB  STAB
 * 7D3E  20 0A  BRA
 * 7D40  15 9C 01  BCLR
 * 7D43  12 4D 02 03  BRSET
 * 7D47  14 9C 01  BSET
 * 7D4A  39  RTS
 */
