/* BMHM $31 — ordinary common I/O, $7BA7–$7C12.
 * Flush outputs before MAP and VSS processing, then enter the brake filter.
 * A saved copy of the complete status high byte gates the timestamp read.
 * Arithmetic and stack conventions: contracts/machine_state.md.
 */
machine_state common_io_7BA7() {
L7BA7: call_resident(0xF3EE,0x7BAA);

    // Select raw or fallback MAP and retain the real lookup call frame.
L7BAA: A=nzv8(read8(0x082E));
L7BAD: B=nzv8(read8(0x006F));
L7BAF: nzv8(B & 0x48);
L7BB1: if (Z) goto L7BDC;
L7BB3: if (!(read8(0x004F) & 0x10)) goto L7BD9;
L7BB7: A=nzv8(read8(0x4E69));
L7BBA: B=nzv8(read8(0x01D9));
L7BBD: D=u16(A*B); C=bit(D,7);
L7BBE: D=asld(D);
L7BBF: if (C) goto L7BD9;
L7BC1: D=asld(D);
L7BC2: if (C) goto L7BD9;
L7BC4: push8(A);
L7BC5: A=nzv8(read8(0x0062));
L7BC7: A=lsr8(A);
L7BC8: X=nzv16(0x4E6A);
L7BCB: B=nzv8(0x10);
L7BCD: call_resident(0xF49A,0x7BD0);
L7BD0: B=pull8();
L7BD1: A=add8(A,B);
L7BD2: if (C) goto L7BD9;
L7BD4: sub8(A,read8(0x4E68));
L7BD7: if (C || Z) goto L7BDC;
L7BD9: A=nzv8(read8(0x4E68));

    // Read $4138 first and replace it with $4137 when the flag is clear.
L7BDC: B=nzv8(read8(0x4138));
L7BDF: if (read8(0x0047) & 0x01) goto L7BE6;
L7BE3: B=nzv8(read8(0x4137));
L7BE6: X=nzv16(read16(0x01C3));
L7BE9: call_resident(0xF459,0x7BEC);
L7BEC: write16(0x01C3,nzv16(D));
L7BEF: B=asl8(B);
L7BF0: A=add8(A,0,C);
L7BF2: write8(0x01C6,nzv8(A));

    // Publish the captured status word under the mask, then use A after CLI.
L7BF5: I=1;
L7BF6: D=nzv16(read16(0x3FFA));
L7BF9: write16(0x0073,nzv16(D));
L7BFB: cli_with_admission_rule();
L7BFC: nzv8(A & 0x04);
L7BFE: if (Z) goto L7C0F;
L7C00: D=nzv16(read16(0x3FC4));
L7C03: sub16(D,read16(0x080D));
L7C07: if (Z) goto L7C0F;
L7C09: write8(0x080C,inc8(read8(0x080C)));
L7C0C: write16(0x080D,nzv16(D));
L7C0F: call_resident(0x7D21,0x7C12);
L7C12: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7BA7  BD F3 EE  JSR
 * 7BAA  B6 08 2E  LDAA
 * 7BAD  D6 6F  LDAB
 * 7BAF  C5 48  BITB
 * 7BB1  27 29  BEQ
 * 7BB3  13 4F 10 22  BRCLR
 * 7BB7  B6 4E 69  LDAA
 * 7BBA  F6 01 D9  LDAB
 * 7BBD  3D  MUL
 * 7BBE  05  ASLD
 * 7BBF  25 18  BCS
 * 7BC1  05  ASLD
 * 7BC2  25 15  BCS
 * 7BC4  36  PSHA
 * 7BC5  96 62  LDAA
 * 7BC7  44  LSRA
 * 7BC8  CE 4E 6A  LDX
 * 7BCB  C6 10  LDAB
 * 7BCD  BD F4 9A  JSR
 * 7BD0  33  PULB
 * 7BD1  1B  ABA
 * 7BD2  25 05  BCS
 * 7BD4  B1 4E 68  CMPA
 * 7BD7  23 03  BLS
 * 7BD9  B6 4E 68  LDAA
 * 7BDC  F6 41 38  LDAB
 * 7BDF  12 47 01 03  BRSET
 * 7BE3  F6 41 37  LDAB
 * 7BE6  FE 01 C3  LDX
 * 7BE9  BD F4 59  JSR
 * 7BEC  FD 01 C3  STD
 * 7BEF  58  ASLB
 * 7BF0  89 00  ADCA
 * 7BF2  B7 01 C6  STAA
 * 7BF5  0F  SEI
 * 7BF6  FC 3F FA  LDD
 * 7BF9  DD 73  STD
 * 7BFB  0E  CLI
 * 7BFC  85 04  BITA
 * 7BFE  27 0F  BEQ
 * 7C00  FC 3F C4  LDD
 * 7C03  1A B3 08 0D  CPD
 * 7C07  27 06  BEQ
 * 7C09  7C 08 0C  INC
 * 7C0C  FD 08 0D  STD
 * 7C0F  BD 7D 21  JSR
 * 7C12  39  RTS
 */
