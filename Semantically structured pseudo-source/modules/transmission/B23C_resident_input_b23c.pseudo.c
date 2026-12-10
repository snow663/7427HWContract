/* BMHM $31 — $B23C–$B2B1.
 * Select the fault-estimated, retained, or current output speed and preserve signed biasing, rounding, and the final lag.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_input_b23c_B23C() {
LB23C: if ((read8(0x0098) & 0x02) == 0) goto LB25E;
LB240: call_resident(0xB2B2,0xB243);
LB243: D=nzv16(read16(0x00BD));
LB245: D=lsrd(D);
LB246: D=lsrd(D);
LB247: fdiv();
LB248: swap(D,X);
LB249: if ((read8(0x009C) & 0x20) == 0) goto LB277;
LB24D: X=nzv16(read16(0x5D1C));
LB250: call_resident(0xF5A2,0xB253);
LB253: D=asld(D);
LB254: if (C) goto LB259;
LB256: D=asld(D);
LB257: if (!C) goto LB277;
LB259: D=nzv16(0xFFFF);
LB25C: goto LB277;
LB25E: A=nzv8(read8(0x0164));
LB261: A=nzv8(A | read8(0x0175));
LB264: if (!Z) goto LB275;
LB266: D=nzv16(read16(0x00CC));
LB268: X=nzv16(read16(0x00D3));
LB26A: if ((read8(0x0086) & 0x08) == 0x08) goto LB271;
LB26E: X=nzv16(0x0000);
LB271: write16(0x00D5,nzv16(X));
LB273: goto LB277;
LB275: D=nzv16(read16(0x00D5));
LB277: write16(0x00D1,nzv16(D));
LB279: X=nzv16(read16(0x00D3));
LB27B: Y=nzv16(0x5D1B);
LB27F: call_resident(0xF436,0xB282);
LB282: write16(0x00D3,nzv16(D));
LB284: D=nzv16(read16(0x00D3));
LB286: X=nzv16(read16(0x5D1E));
LB289: fdiv();
LB28A: swap(D,X);
LB28B: A=sub8(A,0x80);
LB28D: A=add8(A,read8(0x0102));
LB290: if (!V) goto LB299;
LB292: D=nzv16(0x7FFF);
LB295: B=add8(B,0x00,C);
LB297: A=add8(A,0x00,C);
LB299: A=add8(A,0x80);
LB29B: D=add16(D,0x0080);
LB29E: if (!C) goto LB2A3;
LB2A0: D=nzv16(0xFFFF);
LB2A3: write16(0x0814,nzv16(D));
LB2A6: X=nzv16(read16(0x00D7));
LB2A8: Y=nzv16(0x5D20);
LB2AC: call_resident(0xF436,0xB2AF);
LB2AF: write16(0x00D7,nzv16(D));
LB2B1: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B23C  13 98 02 1E  BRCLR
 * B240  BD B2 B2  JSR
 * B243  DC BD  LDD
 * B245  04  LSRD
 * B246  04  LSRD
 * B247  03  FDIV
 * B248  8F  XGDX
 * B249  13 9C 20 2A  BRCLR
 * B24D  FE 5D 1C  LDX
 * B250  BD F5 A2  JSR
 * B253  05  ASLD
 * B254  25 03  BCS
 * B256  05  ASLD
 * B257  24 1E  BCC
 * B259  CC FF FF  LDD
 * B25C  20 19  BRA
 * B25E  B6 01 64  LDAA
 * B261  BA 01 75  ORAA
 * B264  26 0F  BNE
 * B266  DC CC  LDD
 * B268  DE D3  LDX
 * B26A  12 86 08 03  BRSET
 * B26E  CE 00 00  LDX
 * B271  DF D5  STX
 * B273  20 02  BRA
 * B275  DC D5  LDD
 * B277  DD D1  STD
 * B279  DE D3  LDX
 * B27B  18 CE 5D 1B  LDY
 * B27F  BD F4 36  JSR
 * B282  DD D3  STD
 * B284  DC D3  LDD
 * B286  FE 5D 1E  LDX
 * B289  03  FDIV
 * B28A  8F  XGDX
 * B28B  80 80  SUBA
 * B28D  BB 01 02  ADDA
 * B290  28 07  BVC
 * B292  CC 7F FF  LDD
 * B295  C9 00  ADCB
 * B297  89 00  ADCA
 * B299  8B 80  ADDA
 * B29B  C3 00 80  ADDD
 * B29E  24 03  BCC
 * B2A0  CC FF FF  LDD
 * B2A3  FD 08 14  STD
 * B2A6  DE D7  LDX
 * B2A8  18 CE 5D 20  LDY
 * B2AC  BD F4 36  JSR
 * B2AF  DD D7  STD
 * B2B1  39  RTS
 */
