/* BMHM $31 — $B600–$B67E.
 * Preserve the frame-relative temperature coordinate calculation and signed surface correction with literal saturation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_temperature_surface_B600() {
LB600: push8(A);
LB601: push16(X);
LB602: A=nzv8(read8(0x00B5));
LB604: B=nzv8(0xA0);
LB606: D=u16(A*B); C=bit(D,7);
LB607: push8(A);
LB608: push16(X);
LB609: push16(X);
LB60A: push16(X);
LB60B: A=nzv8(0x00);
LB60D: B=nzv8(read8(0x00B2));
LB60F: sub8(B,read8(0x5F28));
LB612: if (C || Z) goto LB66E;
LB614: A=nzv8(0x30);
LB616: sub8(B,read8(0x5F2B));
LB619: if (!C) goto LB66E;
LB61B: A=nzv8(0x10);
LB61D: X=nzv16(0x5F29);
LB620: sub8(B,read8(X));
LB622: if (C) goto LB629;
LB624: X=inc16_z(X);
LB625: A=add8(A,0x10);
LB627: goto LB620;
LB629: Y=u16(SP+1);
LB62B: write8(u16(Y+0x05),nzv8(B));
LB62E: write8(u16(Y+0x04),nzv8(A));
LB631: A=nzv8(read8(X));
LB633: X=dec16_z(X);
LB634: B=nzv8(read8(X));
LB636: A=sub8(A,B);
LB637: write8(u16(Y+0x03),nzv8(A));
LB63A: B=nzv8(read8(u16(Y+0x04)));
LB63D: D=u16(A*B); C=bit(D,7);
LB63E: write16(u16(Y+0x01),nzv16(D));
LB641: B=nzv8(read8(u16(Y+0x05)));
LB644: A=nzv8(0x10);
LB646: D=u16(A*B); C=bit(D,7);
LB647: write16(u16(Y+0x04),nzv16(D));
LB64A: A=nzv8(read8(u16(X+0x01)));
LB64C: B=nzv8(0x10);
LB64E: D=u16(A*B); C=bit(D,7);
LB64F: A=nzv8(~A); C=1;
LB650: B=nzv8(~B); C=1;
LB651: D=add16(D,0x0001);
LB654: D=add16(D,read16(u16(Y+0x01)));
LB657: D=add16(D,read16(u16(Y+0x04)));
LB65A: write8(u16(Y+0x04),nzv8(A));
LB65D: A=clear8();
LB65E: write8(u16(Y+0x02),nzv8(A));
LB661: X=nzv16(read16(u16(Y+0x02)));
LB664: A=nzv8(read8(u16(Y+0x04)));
LB667: idiv();
LB668: write16(Y,nzv16(X));
LB66B: A=nzv8(read8(u16(Y+0x01)));
LB66E: X=pull16();
LB66F: X=pull16();
LB670: X=pull16();
LB671: B=pull8();
LB672: X=pull16();
LB673: call_resident(0xF4DE,0xB676);
LB676: A=sub8(A,0x80);
LB678: B=pull8();
LB679: A=add8(A,B);
LB67A: if (!V) transfer(0xB680);
LB67C: A=nzv8(0x7F);
LB67E: A=add8(A,0x00,C);
    transfer(0xB680); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * B600  36  PSHA
 * B601  3C  PSHX
 * B602  96 B5  LDAA
 * B604  C6 A0  LDAB
 * B606  3D  MUL
 * B607  36  PSHA
 * B608  3C  PSHX
 * B609  3C  PSHX
 * B60A  3C  PSHX
 * B60B  86 00  LDAA
 * B60D  D6 B2  LDAB
 * B60F  F1 5F 28  CMPB
 * B612  23 5A  BLS
 * B614  86 30  LDAA
 * B616  F1 5F 2B  CMPB
 * B619  24 53  BCC
 * B61B  86 10  LDAA
 * B61D  CE 5F 29  LDX
 * B620  E1 00  CMPB
 * B622  25 05  BCS
 * B624  08  INX
 * B625  8B 10  ADDA
 * B627  20 F7  BRA
 * B629  18 30  TSY
 * B62B  18 E7 05  STAB
 * B62E  18 A7 04  STAA
 * B631  A6 00  LDAA
 * B633  09  DEX
 * B634  E6 00  LDAB
 * B636  10  SBA
 * B637  18 A7 03  STAA
 * B63A  18 E6 04  LDAB
 * B63D  3D  MUL
 * B63E  18 ED 01  STD
 * B641  18 E6 05  LDAB
 * B644  86 10  LDAA
 * B646  3D  MUL
 * B647  18 ED 04  STD
 * B64A  A6 01  LDAA
 * B64C  C6 10  LDAB
 * B64E  3D  MUL
 * B64F  43  COMA
 * B650  53  COMB
 * B651  C3 00 01  ADDD
 * B654  18 E3 01  ADDD
 * B657  18 E3 04  ADDD
 * B65A  18 A7 04  STAA
 * B65D  4F  CLRA
 * B65E  18 A7 02  STAA
 * B661  CD EE 02  LDX
 * B664  18 A6 04  LDAA
 * B667  02  IDIV
 * B668  CD EF 00  STX
 * B66B  18 A6 01  LDAA
 * B66E  38  PULX
 * B66F  38  PULX
 * B670  38  PULX
 * B671  33  PULB
 * B672  38  PULX
 * B673  BD F4 DE  JSR
 * B676  80 80  SUBA
 * B678  33  PULB
 * B679  1B  ABA
 * B67A  28 04  BVC
 * B67C  86 7F  LDAA
 * B67E  89 00  ADCA
 */
