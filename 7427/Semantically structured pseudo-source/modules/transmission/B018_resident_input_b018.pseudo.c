/* BMHM $31 — $B018–$B083.
 * Retain the manual override and filtered ADC pattern decode. Candidate age must reach its limit on entry before pattern publication.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state resident_input_b018_B018() {
LB018: A=nzv8(read8(0x009F));
LB01A: write8(0x00A0,nzv8(A));
LB01C: X=nzv16(0x5D02);
LB01F: if ((read8(X) & 0x20) == 0) goto LB033;
LB023: if ((read8(0x0098) & 0x04) == 0x04) goto LB033;
LB027: if ((read8(0x00A2) & 0x02) == 0) goto LB033;
LB02B: clear_memory8(0x009F);
LB02E: write8(0x009F,nzv8(read8(0x009F) | 0x04));
LB031: goto LB083;
LB033: X=nzv16(read16(0x01A2));
LB036: A=nzv8(read8(0x01A1));
LB039: B=nzv8(read8(0x5D2A));
LB03C: call_resident(0xF459,0xB03F);
LB03F: write16(0x01A2,nzv16(D));
LB042: X=nzv16(0x5D2B);
LB045: B=clear8();
LB046: sub8(A,read8(u16(X+0x01)));
LB048: if (C) goto LB054;
LB04A: sub8(A,read8(u16(X+0x02)));
LB04C: if (C) goto LB05C;
LB04E: sub8(A,read8(u16(X+0x03)));
LB050: if (C) goto LB05B;
LB052: goto LB05A;
LB054: sub8(A,read8(X));
LB056: if (C) goto LB05E;
LB058: goto LB05D;
LB05A: B=inc8(B);
LB05B: B=inc8(B);
LB05C: B=inc8(B);
LB05D: B=inc8(B);
LB05E: X=nzv16(0xB084);
LB061: X=u16(X+B);
LB062: A=nzv8(read8(X));
LB064: sub8(A,read8(0x01A4));
LB067: if (Z) goto LB06E;
LB069: clear_memory8(0x01A5);
LB06C: goto LB080;
LB06E: B=nzv8(read8(0x01A5));
LB071: sub8(B,read8(0x5D29));
LB074: if (!C) goto LB07E;
LB076: B=inc8(B);
LB077: if (Z) goto LB07E;
LB079: write8(0x01A5,nzv8(B));
LB07C: goto LB080;
LB07E: write8(0x009F,nzv8(A));
LB080: write8(0x01A4,nzv8(A));
LB083: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B018  96 9F  LDAA
 * B01A  97 A0  STAA
 * B01C  CE 5D 02  LDX
 * B01F  1F 00 20 10  BRCLR
 * B023  12 98 04 0C  BRSET
 * B027  13 A2 02 08  BRCLR
 * B02B  7F 00 9F  CLR
 * B02E  14 9F 04  BSET
 * B031  20 50  BRA
 * B033  FE 01 A2  LDX
 * B036  B6 01 A1  LDAA
 * B039  F6 5D 2A  LDAB
 * B03C  BD F4 59  JSR
 * B03F  FD 01 A2  STD
 * B042  CE 5D 2B  LDX
 * B045  5F  CLRB
 * B046  A1 01  CMPA
 * B048  25 0A  BCS
 * B04A  A1 02  CMPA
 * B04C  25 0E  BCS
 * B04E  A1 03  CMPA
 * B050  25 09  BCS
 * B052  20 06  BRA
 * B054  A1 00  CMPA
 * B056  25 06  BCS
 * B058  20 03  BRA
 * B05A  5C  INCB
 * B05B  5C  INCB
 * B05C  5C  INCB
 * B05D  5C  INCB
 * B05E  CE B0 84  LDX
 * B061  3A  ABX
 * B062  A6 00  LDAA
 * B064  B1 01 A4  CMPA
 * B067  27 05  BEQ
 * B069  7F 01 A5  CLR
 * B06C  20 12  BRA
 * B06E  F6 01 A5  LDAB
 * B071  F1 5D 29  CMPB
 * B074  24 08  BCC
 * B076  5C  INCB
 * B077  27 05  BEQ
 * B079  F7 01 A5  STAB
 * B07C  20 02  BRA
 * B07E  97 9F  STAA
 * B080  B7 01 A4  STAA
 * B083  39  RTS
 */
