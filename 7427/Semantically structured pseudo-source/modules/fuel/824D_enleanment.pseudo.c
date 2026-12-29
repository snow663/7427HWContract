/* BMHM $31 — $824D–$82EA.
 * Round and limit the retained TPS/MAP history before subtracting the
 * live values. The nonzero reduction factor reaches both fuel words.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state enleanment_824D() {
L824D: write8(0x0046,nzv8(read8(0x0046) & 0xF7));
L8250: A=nzv8(0xFF);
L8252: write8(0x0244,nzv8(A));
L8255: D=nzv16(read16(0x01DE));
L8258: B=asl8(B);
L8259: A=add8(A,0x00,C);
L825B: if (!C) goto L825E;
L825D: A=dec8(A);
L825E: A=sub8(A,read8(0x01D9));
L8261: if (!C) goto L8266;
L8263: goto L82E7;
L8266: write8(0x082B,nzv8(A));
L8269: X=nzv16(0x400B);
L826C: if ((read8(X) & 0x80) == 0) goto L8274;
L8270: if ((read8(0x0053) & 0x02) == 0x02) goto L827F;
L8274: A=nzv8(read8(0x082B));
L8277: sub8(A,read8(0x4936));
L827A: if (C || Z) goto L82E7;
L827C: write8(0x0053,nzv8(read8(0x0053) | 0x02));
L827F: D=nzv16(read16(0x01C7));
L8282: B=asl8(B);
L8283: A=add8(A,0x00,C);
L8285: if (!C) goto L8288;
L8287: A=dec8(A);
L8288: A=sub8(A,read8(0x01C0));
L828B: if (C) goto L82E7;
L828D: sub8(A,read8(0x4937));
L8290: if (C || Z) goto L82E7;
L8292: sub8(A,0xA0);
L8294: if (C || Z) goto L8298;
L8296: A=nzv8(0xA0);
L8298: X=nzv16(0x4B20);
L829B: call_resident(0xF4C1,0x829E);
L829E: B=nzv8(A);
L829F: X=nzv16(0x4B2B);
L82A2: A=nzv8(read8(0x082B));
L82A5: call_resident(0xF4C1,0x82A8);
L82A8: A=add8(A,B);
L82A9: if (!C) goto L82AD;
L82AB: A=nzv8(0xFF);
L82AD: B=nzv8(read8(0x0242));
L82B0: D=u16(A*B); C=bit(D,7);
L82B1: D=asld(D);
L82B2: if (C) goto L82BA;
L82B4: D=asld(D);
L82B5: if (C) goto L82BA;
L82B7: D=asld(D);
L82B8: if (!C) goto L82BC;
L82BA: A=nzv8(0xFF);
L82BC: B=nzv8(read8(0x0284));
L82BF: sub8(B,read8(0x4939));
L82C2: if (!C) goto L82D1;
L82C4: B=nzv8(read8(0x4938));
L82C7: D=u16(A*B); C=bit(D,7);
L82C8: D=add16(D,0x0040);
L82CB: D=asld(D);
L82CC: if (!C) goto L82D1;
L82CE: D=nzv16(0xFFFF);
L82D1: A=neg8(A);
L82D2: if (Z) goto L82E7;
L82D4: write8(0x003D,nzv8(read8(0x003D) | 0x10));
L82D7: push8(A);
L82D8: X=nzv16(0x023A);
L82DB: call_resident(0xF550,0x82DE);
L82DE: write16(0x023A,nzv16(D));
L82E1: A=pull8();
L82E2: call_resident(0x80FC,0x82E5);
L82E5: transfer(0x82ED);
L82E7: write8(0x003D,nzv8(read8(0x003D) & 0xEF));
L82EA: write8(0x0053,nzv8(read8(0x0053) & 0xFD));
    transfer(0x82ED); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 824D  15 46 08  BCLR
 * 8250  86 FF  LDAA
 * 8252  B7 02 44  STAA
 * 8255  FC 01 DE  LDD
 * 8258  58  ASLB
 * 8259  89 00  ADCA
 * 825B  24 01  BCC
 * 825D  4A  DECA
 * 825E  B0 01 D9  SUBA
 * 8261  24 03  BCC
 * 8263  7E 82 E7  JMP
 * 8266  B7 08 2B  STAA
 * 8269  CE 40 0B  LDX
 * 826C  1F 00 80 04  BRCLR
 * 8270  12 53 02 0B  BRSET
 * 8274  B6 08 2B  LDAA
 * 8277  B1 49 36  CMPA
 * 827A  23 6B  BLS
 * 827C  14 53 02  BSET
 * 827F  FC 01 C7  LDD
 * 8282  58  ASLB
 * 8283  89 00  ADCA
 * 8285  24 01  BCC
 * 8287  4A  DECA
 * 8288  B0 01 C0  SUBA
 * 828B  25 5A  BCS
 * 828D  B1 49 37  CMPA
 * 8290  23 55  BLS
 * 8292  81 A0  CMPA
 * 8294  23 02  BLS
 * 8296  86 A0  LDAA
 * 8298  CE 4B 20  LDX
 * 829B  BD F4 C1  JSR
 * 829E  16  TAB
 * 829F  CE 4B 2B  LDX
 * 82A2  B6 08 2B  LDAA
 * 82A5  BD F4 C1  JSR
 * 82A8  1B  ABA
 * 82A9  24 02  BCC
 * 82AB  86 FF  LDAA
 * 82AD  F6 02 42  LDAB
 * 82B0  3D  MUL
 * 82B1  05  ASLD
 * 82B2  25 06  BCS
 * 82B4  05  ASLD
 * 82B5  25 03  BCS
 * 82B7  05  ASLD
 * 82B8  24 02  BCC
 * 82BA  86 FF  LDAA
 * 82BC  F6 02 84  LDAB
 * 82BF  F1 49 39  CMPB
 * 82C2  24 0D  BCC
 * 82C4  F6 49 38  LDAB
 * 82C7  3D  MUL
 * 82C8  C3 00 40  ADDD
 * 82CB  05  ASLD
 * 82CC  24 03  BCC
 * 82CE  CC FF FF  LDD
 * 82D1  40  NEGA
 * 82D2  27 13  BEQ
 * 82D4  14 3D 10  BSET
 * 82D7  36  PSHA
 * 82D8  CE 02 3A  LDX
 * 82DB  BD F5 50  JSR
 * 82DE  FD 02 3A  STD
 * 82E1  32  PULA
 * 82E2  BD 80 FC  JSR
 * 82E5  20 06  BRA
 * 82E7  15 3D 10  BCLR
 * 82EA  15 53 02  BCLR
 */
