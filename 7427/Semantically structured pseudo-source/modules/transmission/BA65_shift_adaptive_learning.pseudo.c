/* BMHM $31 — $BA65–$BAC1.
 * Choose time target, record wrapped elapsed and publish the signed-saturated error.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_adaptive_learning_BA65() {
LBA65: write8(0x0093,nzv8(read8(0x0093) & 0x82));
LBA68: A=nzv8(read8(0x00AC));
LBA6A: sub8(A,read8(0x68D1));
LBA6D: if (!C) goto LBA74;
LBA6F: write8(0x0093,nzv8(read8(0x0093) | 0x02));
LBA72: goto LBA7C;
LBA74: sub8(A,read8(0x68D2));
LBA77: if (C || Z) goto LBA7C;
LBA79: write8(0x0093,nzv8(read8(0x0093) & 0xFD));
LBA7C: if ((read8(0x0093) & 0x02) == 0x02) goto LBA8C;
LBA80: X=nzv16(0xBC41);
LBA83: if ((read8(0x009F) & 0x02) == 0) goto LBA96;
LBA87: X=nzv16(0xBC4D);
LBA8A: goto LBA96;
LBA8C: X=nzv16(0xBC47);
LBA8F: if ((read8(0x009F) & 0x02) == 0) goto LBA96;
LBA93: X=nzv16(0xBC53);
LBA96: A=nzv8(read8(0x0114));
LBA99: if (!Z) goto LBAA7;
LBA9B: B=nzv8(read8(0x00D9));
LBA9D: B=dec8(B);
LBA9E: B=asl8(B);
LBA9F: X=u16(X+B);
LBAA0: X=nzv16(read16(X));
LBAA2: A=nzv8(read8(0x00B2));
LBAA4: call_resident(0xF4C1,0xBAA7);
LBAA7: X=nzv16(0x0136);
LBAAA: B=nzv8(read8(0x00D9));
LBAAC: B=dec8(B);
LBAAD: X=u16(X+B);
LBAAE: B=nzv8(read8(0x00DB));
LBAB0: B=sub8(B,read8(0x00DA));
LBAB2: write8(0x00DC,nzv8(B));
LBAB4: write8(X,nzv8(B));
LBAB6: A=sub8(A,B);
LBAB7: A=ror8(A);
LBAB8: A=rol8(A);
LBAB9: if (!V) goto LBABF;
LBABB: A=nzv8(0x7F);
LBABD: A=add8(A,0x00,C);
LBABF: write8(0x00DD,nzv8(A));
LBAC1: write8(u16(X+0x03),nzv8(A));
    transfer(0xBAC3); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * BA65  15 93 7D  BCLR
 * BA68  96 AC  LDAA
 * BA6A  B1 68 D1  CMPA
 * BA6D  24 05  BCC
 * BA6F  14 93 02  BSET
 * BA72  20 08  BRA
 * BA74  B1 68 D2  CMPA
 * BA77  23 03  BLS
 * BA79  15 93 02  BCLR
 * BA7C  12 93 02 0C  BRSET
 * BA80  CE BC 41  LDX
 * BA83  13 9F 02 0F  BRCLR
 * BA87  CE BC 4D  LDX
 * BA8A  20 0A  BRA
 * BA8C  CE BC 47  LDX
 * BA8F  13 9F 02 03  BRCLR
 * BA93  CE BC 53  LDX
 * BA96  B6 01 14  LDAA
 * BA99  26 0C  BNE
 * BA9B  D6 D9  LDAB
 * BA9D  5A  DECB
 * BA9E  58  ASLB
 * BA9F  3A  ABX
 * BAA0  EE 00  LDX
 * BAA2  96 B2  LDAA
 * BAA4  BD F4 C1  JSR
 * BAA7  CE 01 36  LDX
 * BAAA  D6 D9  LDAB
 * BAAC  5A  DECB
 * BAAD  3A  ABX
 * BAAE  D6 DB  LDAB
 * BAB0  D0 DA  SUBB
 * BAB2  D7 DC  STAB
 * BAB4  E7 00  STAB
 * BAB6  10  SBA
 * BAB7  46  RORA
 * BAB8  49  ROLA
 * BAB9  28 04  BVC
 * BABB  86 7F  LDAA
 * BABD  89 00  ADCA
 * BABF  97 DD  STAA
 * BAC1  A7 03  STAA
 */
