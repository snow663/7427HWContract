/* BMHM $31 — $B1F0–$B23B.
 * Filter three speed coordinates, retain the native signed slip saturator, and publish filtered slip and its magnitude.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_input_b1f0_B1F0() {
LB1F0: D=nzv16(read16(0x00B7));
LB1F2: X=nzv16(read16(0x01AC));
LB1F5: Y=nzv16(0x5D10);
LB1F9: call_resident(0xF436,0xB1FC);
LB1FC: write16(0x01AC,nzv16(D));
LB1FF: D=nzv16(read16(0x00BD));
LB201: X=nzv16(read16(0x00C2));
LB203: Y=nzv16(0x5D14);
LB207: call_resident(0xF436,0xB20A);
LB20A: write16(0x00C2,nzv16(D));
LB20C: D=nzv16(read16(0x00C4));
LB20E: X=nzv16(read16(0x00C6));
LB210: Y=nzv16(0x5D17);
LB214: call_resident(0xF436,0xB217);
LB217: write16(0x00C6,nzv16(D));
LB219: D=nzv16(read16(0x00B7));
LB21B: D=sub16(D,read16(0x00C4));
LB21D: A=ror8(A);
LB21E: A=rol8(A);
LB21F: if (!V) goto LB228;
LB221: D=nzv16(0x7FFF);
LB224: B=add8(B,0x00,C);
LB226: A=add8(A,0x00,C);
LB228: X=nzv16(read16(0x00EB));
LB22A: Y=nzv16(0x5D0D);
LB22E: call_resident(0xF420,0xB231);
LB231: write16(0x00EB,nzv16(D));
LB233: if (!N) goto LB239;
LB235: A=neg8(A);
LB236: B=neg8(B);
LB237: A=sub8_with_borrow(A,0x00,C);
LB239: write16(0x00ED,nzv16(D));
LB23B: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B1F0  DC B7  LDD
 * B1F2  FE 01 AC  LDX
 * B1F5  18 CE 5D 10  LDY
 * B1F9  BD F4 36  JSR
 * B1FC  FD 01 AC  STD
 * B1FF  DC BD  LDD
 * B201  DE C2  LDX
 * B203  18 CE 5D 14  LDY
 * B207  BD F4 36  JSR
 * B20A  DD C2  STD
 * B20C  DC C4  LDD
 * B20E  DE C6  LDX
 * B210  18 CE 5D 17  LDY
 * B214  BD F4 36  JSR
 * B217  DD C6  STD
 * B219  DC B7  LDD
 * B21B  93 C4  SUBD
 * B21D  46  RORA
 * B21E  49  ROLA
 * B21F  28 07  BVC
 * B221  CC 7F FF  LDD
 * B224  C9 00  ADCB
 * B226  89 00  ADCA
 * B228  DE EB  LDX
 * B22A  18 CE 5D 0D  LDY
 * B22E  BD F4 20  JSR
 * B231  DD EB  STD
 * B233  2A 04  BPL
 * B235  40  NEGA
 * B236  50  NEGB
 * B237  82 00  SBCA
 * B239  DD ED  STD
 * B23B  39  RTS
 */
