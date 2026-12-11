/* BMHM $31 — $F9BE–$FA24.
 * Publish the accepted ID and qualified command effects, then test the descriptor no-reply flag.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_accept_F9BE() {
LF9BE: B=nzv8(read8(u16(X+0x02)));
LF9C0: write8(0x0364,nzv8(B));
LF9C3: Y=nzv16(0x038E);
LF9C7: A=nzv8(read8(0x0365));
LF9CA: if ((read8(0x0050) & 0x08) == 0x08) goto LFA10;
LF9CE: sub8(B,0xF5);
LF9D0: if (!Z) goto LF9D6;
LF9D2: Y=nzv16(0x0399);
LF9D6: write8(0x003B,nzv8(read8(0x003B) & 0xFC));
LF9D9: B=nzv8(read8(0x036C));
LF9DC: write8(Y,nzv8(B));
LF9DF: if (!Z) goto LF9F1;
LF9E1: B=nzv8(0xFE);
LF9E3: sub16(Y,0x0399);
LF9E7: if (!Z) goto LF9EB;
LF9E9: B=nzv8(0xFD);
LF9EB: B=nzv8(B & read8(0x0042));
LF9ED: write8(0x0042,nzv8(B));
LF9EF: goto LFA21;
LF9F1: sub8(B,0x0A);
LF9F3: if (!Z) goto LFA06;
LF9F5: B=nzv8(read8(0x0364));
LF9F8: sub8(B,0xF5);
LF9FA: if (Z) goto LFA01;
LF9FC: write8(0x003B,nzv8(read8(0x003B) | 0x02));
LF9FF: goto LFA21;
LFA01: write8(0x003B,nzv8(read8(0x003B) | 0x01));
LFA04: goto LFA21;
LFA06: sub8(B,0x04);
LFA08: if (!Z) goto LFA21;
LFA0A: sub8(A,0x0B);
LFA0C: if (C || Z) goto LFA10;
LFA0E: A=nzv8(0x0B);
LFA10: test8(A);
LFA11: if (Z) goto LFA21;
LFA13: X=nzv16(0x036C);
LFA16: B=nzv8(read8(X));
LFA18: write8(Y,nzv8(B));
LFA1B: X=inc16_z(X);
LFA1C: Y=inc16_z(Y);
LFA1E: A=dec8(A);
LFA1F: if (!Z) goto LFA16;
LFA21: X=nzv16(read16(0x0362));
LFA24: if ((read8(u16(X+0x04)) & 0x80) == 0x80) transfer(0xFA4D);
    transfer(0xFA28); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F9BE  E6 02  LDAB
 * F9C0  F7 03 64  STAB
 * F9C3  18 CE 03 8E  LDY
 * F9C7  B6 03 65  LDAA
 * F9CA  12 50 08 42  BRSET
 * F9CE  C1 F5  CMPB
 * F9D0  26 04  BNE
 * F9D2  18 CE 03 99  LDY
 * F9D6  15 3B 03  BCLR
 * F9D9  F6 03 6C  LDAB
 * F9DC  18 E7 00  STAB
 * F9DF  26 10  BNE
 * F9E1  C6 FE  LDAB
 * F9E3  18 8C 03 99  CPY
 * F9E7  26 02  BNE
 * F9E9  C6 FD  LDAB
 * F9EB  D4 42  ANDB
 * F9ED  D7 42  STAB
 * F9EF  20 30  BRA
 * F9F1  C1 0A  CMPB
 * F9F3  26 11  BNE
 * F9F5  F6 03 64  LDAB
 * F9F8  C1 F5  CMPB
 * F9FA  27 05  BEQ
 * F9FC  14 3B 02  BSET
 * F9FF  20 20  BRA
 * FA01  14 3B 01  BSET
 * FA04  20 1B  BRA
 * FA06  C1 04  CMPB
 * FA08  26 17  BNE
 * FA0A  81 0B  CMPA
 * FA0C  23 02  BLS
 * FA0E  86 0B  LDAA
 * FA10  4D  TSTA
 * FA11  27 0E  BEQ
 * FA13  CE 03 6C  LDX
 * FA16  E6 00  LDAB
 * FA18  18 E7 00  STAB
 * FA1B  08  INX
 * FA1C  18 08  INY
 * FA1E  4A  DECA
 * FA1F  26 F5  BNE
 * FA21  FE 03 62  LDX
 * FA24  1E 04 80 25  BRSET
 */
