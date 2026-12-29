/* BMHM $31 — $F677–$F712.
 * Qualify the session, command and cooldown before decoding mask/value flags. Preserve cleanup of a previously active block.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state service_transmission_F677() {
LF677: if ((read8(0x0042) & 0x02) == 0) goto LF6CD;
LF67B: X=nzv16(0x0399);
LF67E: A=nzv8(read8(0x0399));
LF681: sub8(A,0x04);
LF683: if (!Z) goto LF6F5;
LF685: D=nzv16(read16(0x036A));
LF688: if (!Z) goto LF6F5;
LF68A: write8(0x003B,nzv8(read8(0x003B) | 0x08));
LF68D: if ((read8(u16(X+0x01)) & 0x18) == 0) goto LF6C1;
LF691: A=clear8();
LF692: if ((read8(u16(X+0x01)) & 0x08) == 0) goto LF69C;
LF696: if ((read8(u16(X+0x02)) & 0x08) == 0) goto LF69C;
LF69A: A=nzv8(A | 0x01);
LF69C: if ((read8(u16(X+0x01)) & 0x10) == 0) goto LF6A6;
LF6A0: if ((read8(u16(X+0x02)) & 0x10) == 0) goto LF6A6;
LF6A4: A=nzv8(A | 0x02);
LF6A6: Y=nzv16(0xB319);
LF6AA: B=clear8();
LF6AB: sub8(A,read8(Y));
LF6AE: if (Z) goto LF6BD;
LF6B0: B=inc8(B);
LF6B1: sub8(A,read8(u16(Y+0x01)));
LF6B4: if (Z) goto LF6BD;
LF6B6: B=inc8(B);
LF6B7: sub8(A,read8(u16(Y+0x02)));
LF6BA: if (Z) goto LF6BD;
LF6BC: B=inc8(B);
LF6BD: B=inc8(B);
LF6BE: write8(0x0103,nzv8(B));
LF6C1: if ((read8(u16(X+0x05)) & 0x80) == 0) goto LF6CF;
LF6C5: A=nzv8(read8(0x039F));
LF6C8: write8(0x010A,nzv8(A));
LF6CB: goto LF6CF;
LF6CD: goto LF6F5;
LF6CF: if ((read8(0x003B) & 0x08) == 0) goto LF6EC;
LF6D3: A=nzv8(read8(0x011A));
LF6D6: A=nzv8(A & 0xBF);
LF6D8: if ((read8(u16(X+0x07)) & 0x40) == 0) goto LF6DE;
LF6DC: A=nzv8(A | 0x40);
LF6DE: write8(0x011A,nzv8(A));
LF6E1: A=nzv8(read8(0x011A));
LF6E4: A=nzv8(A & 0x7F);
LF6E6: if ((read8(u16(X+0x07)) & 0x80) == 0) goto LF6EC;
LF6EA: A=nzv8(A | 0x80);
LF6EC: write8(0x011A,nzv8(A));
LF6EF: A=nzv8(read8(0x03A1));
LF6F2: write8(0x0111,nzv8(A));
LF6F5: if ((read8(0x003B) & 0x08) == 0) transfer(0xF715);
LF6F9: if ((read8(0x0042) & 0x02) == 0) goto LF702;
LF6FD: D=nzv16(read16(0x036A));
LF700: if (Z) transfer(0xF715);
LF702: A=clear8();
LF703: write8(0x0399,nzv8(A));
LF706: write8(0x010A,nzv8(A));
LF709: write8(0x0103,nzv8(A));
LF70C: write8(0x0111,nzv8(A));
LF70F: write8(0x0118,nzv8(A));
LF712: write8(0x003B,nzv8(read8(0x003B) & 0xF7));
    transfer(0xF715); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F677  13 42 02 52  BRCLR
 * F67B  CE 03 99  LDX
 * F67E  B6 03 99  LDAA
 * F681  81 04  CMPA
 * F683  26 70  BNE
 * F685  FC 03 6A  LDD
 * F688  26 6B  BNE
 * F68A  14 3B 08  BSET
 * F68D  1F 01 18 30  BRCLR
 * F691  4F  CLRA
 * F692  1F 01 08 06  BRCLR
 * F696  1F 02 08 02  BRCLR
 * F69A  8A 01  ORAA
 * F69C  1F 01 10 06  BRCLR
 * F6A0  1F 02 10 02  BRCLR
 * F6A4  8A 02  ORAA
 * F6A6  18 CE B3 19  LDY
 * F6AA  5F  CLRB
 * F6AB  18 A1 00  CMPA
 * F6AE  27 0D  BEQ
 * F6B0  5C  INCB
 * F6B1  18 A1 01  CMPA
 * F6B4  27 07  BEQ
 * F6B6  5C  INCB
 * F6B7  18 A1 02  CMPA
 * F6BA  27 01  BEQ
 * F6BC  5C  INCB
 * F6BD  5C  INCB
 * F6BE  F7 01 03  STAB
 * F6C1  1F 05 80 0A  BRCLR
 * F6C5  B6 03 9F  LDAA
 * F6C8  B7 01 0A  STAA
 * F6CB  20 02  BRA
 * F6CD  20 26  BRA
 * F6CF  13 3B 08 19  BRCLR
 * F6D3  B6 01 1A  LDAA
 * F6D6  84 BF  ANDA
 * F6D8  1F 07 40 02  BRCLR
 * F6DC  8A 40  ORAA
 * F6DE  B7 01 1A  STAA
 * F6E1  B6 01 1A  LDAA
 * F6E4  84 7F  ANDA
 * F6E6  1F 07 80 02  BRCLR
 * F6EA  8A 80  ORAA
 * F6EC  B7 01 1A  STAA
 * F6EF  B6 03 A1  LDAA
 * F6F2  B7 01 11  STAA
 * F6F5  13 3B 08 1C  BRCLR
 * F6F9  13 42 02 05  BRCLR
 * F6FD  FC 03 6A  LDD
 * F700  27 13  BEQ
 * F702  4F  CLRA
 * F703  B7 03 99  STAA
 * F706  B7 01 0A  STAA
 * F709  B7 01 03  STAA
 * F70C  B7 01 11  STAA
 * F70F  B7 01 18  STAA
 * F712  15 3B 08  BCLR
 */
