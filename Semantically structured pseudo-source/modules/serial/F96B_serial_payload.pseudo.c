/* BMHM $31 — $F96B–$F9B3.
 * Select the command or page descriptor before the shared buffer write and count increment.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_payload_F96B() {
LF96B: test8(B);
LF96C: if (!Z) goto LF984;
LF96E: if ((read8(0x0042) & 0x03) == 0) goto LF9AB;
LF972: sub8(A,0x0A);
LF974: if (!C && !Z) transfer(0xF9B6);
LF976: push8(B);
LF977: B=nzv8(A);
LF978: B=asl8(B);
LF979: X=u16(X+B);
LF97A: B=pull8();
LF97B: X=nzv16(read16(u16(X+0x09)));
LF97D: if (Z) transfer(0xF9B6);
LF97F: write16(0x0362,nzv16(X));
LF982: goto LF9AB;
LF984: if ((read8(0x0042) & 0x03) == 0) goto LF9AB;
LF988: swap(D,Y);
LF98A: A=nzv8(read8(0x036C));
LF98D: sub8(A,0x01);
LF98F: swap(D,Y);
LF991: if (!Z) goto LF9AB;
LF993: sub8(B,0x01);
LF995: if (!Z) goto LF9AB;
LF997: sub8(A,0x03);
LF999: if (C) goto LF99C;
LF99B: A=clear8();
LF99C: push8(B);
LF99D: swap(D,X);
LF99E: D=sub16(D,0x0006);
LF9A1: swap(D,X);
LF9A2: B=nzv8(A);
LF9A3: B=asl8(B);
LF9A4: X=u16(X+B);
LF9A5: X=nzv16(read16(X));
LF9A7: B=pull8();
LF9A8: write16(0x0362,nzv16(X));
LF9AB: X=nzv16(read16(u16(X+0x07)));
LF9AD: X=u16(X+B);
LF9AE: write8(X,nzv8(A));
LF9B0: write8(0x0360,inc8(read8(0x0360)));
LF9B3: transfer(0xFA5A);
}

/* Exact reviewed PC/byte anchors:
 * F96B  5D  TSTB
 * F96C  26 16  BNE
 * F96E  13 42 03 39  BRCLR
 * F972  81 0A  CMPA
 * F974  22 40  BHI
 * F976  37  PSHB
 * F977  16  TAB
 * F978  58  ASLB
 * F979  3A  ABX
 * F97A  33  PULB
 * F97B  EE 09  LDX
 * F97D  27 37  BEQ
 * F97F  FF 03 62  STX
 * F982  20 27  BRA
 * F984  13 42 03 23  BRCLR
 * F988  18 8F  XGDY
 * F98A  B6 03 6C  LDAA
 * F98D  81 01  CMPA
 * F98F  18 8F  XGDY
 * F991  26 18  BNE
 * F993  C1 01  CMPB
 * F995  26 14  BNE
 * F997  81 03  CMPA
 * F999  25 01  BCS
 * F99B  4F  CLRA
 * F99C  37  PSHB
 * F99D  8F  XGDX
 * F99E  83 00 06  SUBD
 * F9A1  8F  XGDX
 * F9A2  16  TAB
 * F9A3  58  ASLB
 * F9A4  3A  ABX
 * F9A5  EE 00  LDX
 * F9A7  33  PULB
 * F9A8  FF 03 62  STX
 * F9AB  EE 07  LDX
 * F9AD  3A  ABX
 * F9AE  A7 00  STAA
 * F9B0  7C 03 60  INC
 * F9B3  7E FA 5A  JMP
 */
