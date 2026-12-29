/* BMHM $31 — $F822–$F86C.
 * Preserve count wrap, the length/command phases and the payload-versus-checksum decision.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_transmit_F822() {
LF822: X=nzv16(read16(0x0362));
LF825: B=nzv8(read8(0x0360));
LF828: B=dec8(B);
LF829: if (!Z) goto LF852;
LF82B: A=nzv8(read8(u16(X+0x04)));
LF82D: if ((read8(0x0042) & 0x03) == 0) goto LF84A;
LF831: push8(A);
LF832: B=nzv8(read8(0x038E));
LF835: A=nzv8(read8(0x0364));
LF838: sub8(A,0xF5);
LF83A: if (!Z) goto LF83F;
LF83C: B=nzv8(read8(0x0399));
LF83F: A=pull8();
LF840: sub8(B,0x03);
LF842: if (!Z) goto LF84A;
LF844: A=nzv8(read8(0x0365));
LF847: A=dec8(A);
LF848: A=asr8(A);
LF849: A=inc8(A);
LF84A: write8(0x0365,nzv8(A));
LF84D: A=add8(A,0x55);
LF84F: transfer(0xF8E6);
LF852: B=dec8(B);
LF853: if (!Z) goto LF869;
LF855: if ((read8(0x0042) & 0x03) == 0) goto LF869;
LF859: A=nzv8(read8(0x038E));
LF85C: B=nzv8(read8(0x0364));
LF85F: sub8(B,0xF5);
LF861: if (!Z) goto LF866;
LF863: A=nzv8(read8(0x0399));
LF866: transfer(0xF8E6);
LF869: sub8(B,read8(0x0365));
LF86C: if (!C) transfer(0xF8E0);
    transfer(0xF86E); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F822  FE 03 62  LDX
 * F825  F6 03 60  LDAB
 * F828  5A  DECB
 * F829  26 27  BNE
 * F82B  A6 04  LDAA
 * F82D  13 42 03 19  BRCLR
 * F831  36  PSHA
 * F832  F6 03 8E  LDAB
 * F835  B6 03 64  LDAA
 * F838  81 F5  CMPA
 * F83A  26 03  BNE
 * F83C  F6 03 99  LDAB
 * F83F  32  PULA
 * F840  C1 03  CMPB
 * F842  26 06  BNE
 * F844  B6 03 65  LDAA
 * F847  4A  DECA
 * F848  47  ASRA
 * F849  4C  INCA
 * F84A  B7 03 65  STAA
 * F84D  8B 55  ADDA
 * F84F  7E F8 E6  JMP
 * F852  5A  DECB
 * F853  26 14  BNE
 * F855  13 42 03 10  BRCLR
 * F859  B6 03 8E  LDAA
 * F85C  F6 03 64  LDAB
 * F85F  C1 F5  CMPB
 * F861  26 03  BNE
 * F863  B6 03 99  LDAA
 * F866  7E F8 E6  JMP
 * F869  F1 03 65  CMPB
 * F86C  24 72  BCC
 */
