/* BMHM $31 — $E1EC–$E285.
 * Flash code 12 first and traverse retained bank bits in factory order using retained flash phase and counters.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_flash_codes_E1EC() {
LE1EC: if ((read8(0x003C) & 0x40) == 0) goto LE258;
LE1F0: write8(0x0218,dec8(read8(0x0218)));
LE1F3: if (!Z) goto LE20F;
LE1F5: B=nzv8(0x04);
LE1F7: if ((read8(0x0071) & 0x01) == 0x01) goto LE273;
LE1FB: X=nzv16(0x0214);
LE1FE: if ((read8(0x003C) & 0x20) == 0) goto LE203;
LE202: X=inc16_z(X);
LE203: write8(X,dec8(read8(X)));
LE205: if (N) goto LE211;
LE207: write8(0x0071,nzv8(read8(0x0071) | 0x01));
LE20A: B=nzv8(0x04);
LE20C: write8(0x0218,nzv8(B));
LE20F: goto LE279;
LE211: if ((read8(0x003C) & 0x20) == 0x20) goto LE21C;
LE215: write8(0x003C,nzv8(read8(0x003C) | 0x20));
LE218: B=nzv8(0x08);
LE21A: goto LE273;
LE21C: write8(0x003C,nzv8(read8(0x003C) & 0xDF));
LE21F: if ((read8(0x003C) & 0x03) == 0) goto LE228;
LE223: write8(0x003C,dec8(read8(0x003C)));
LE226: goto LE25B;
LE228: B=nzv8(read8(0x0216));
LE22B: sub8(B,0x47);
LE22D: if (C || Z) goto LE237;
LE22F: clear_memory8(0x0216);
LE232: write8(0x003C,nzv8(read8(0x003C) & 0xBF));
LE235: goto LE276;
LE237: nzv8(B & 0x07);
LE239: if (!Z) goto LE250;
LE23B: B=lsr8(B);
LE23C: B=lsr8(B);
LE23D: B=lsr8(B);
LE23E: Y=nzv16(0x5B00);
LE242: X=nzv16(0x000B);
LE245: X=u16(X+B);
LE246: Y=u16(Y+B);
LE248: B=nzv8(read8(X));
LE24A: B=nzv8(B & read8(Y));
LE24D: write8(0x0217,nzv8(B));
LE250: write8(0x0216,inc8(read8(0x0216)));
LE253: write8(0x0217,asl8(read8(0x0217)));
LE256: if (!C) goto LE228;
LE258: write8(0x003C,nzv8(read8(0x003C) | 0x02));
LE25B: B=nzv8(read8(0x0216));
LE25E: X=nzv16(0xFE56);
LE261: X=u16(X+B);
LE262: A=nzv8(read8(X));
LE264: B=nzv8(A);
LE265: B=nzv8(B & 0x0F);
LE267: A=lsr8(A);
LE268: A=lsr8(A);
LE269: A=lsr8(A);
LE26A: A=lsr8(A);
LE26B: write16(0x0214,nzv16(D));
LE26E: B=nzv8(0x1C);
LE270: write8(0x003C,nzv8(read8(0x003C) | 0x40));
LE273: write8(0x0218,nzv8(B));
LE276: write8(0x0071,nzv8(read8(0x0071) & 0xFE));
LE279: if ((read8(0x0071) & 0x01) == 0x01) goto LE282;
LE27D: write8(0x0072,nzv8(read8(0x0072) & 0x7F));
LE280: goto LE285;
LE282: write8(0x0072,nzv8(read8(0x0072) | 0x80));
LE285: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E1EC  13 3C 40 68  BRCLR
 * E1F0  7A 02 18  DEC
 * E1F3  26 1A  BNE
 * E1F5  C6 04  LDAB
 * E1F7  12 71 01 78  BRSET
 * E1FB  CE 02 14  LDX
 * E1FE  13 3C 20 01  BRCLR
 * E202  08  INX
 * E203  6A 00  DEC
 * E205  2B 0A  BMI
 * E207  14 71 01  BSET
 * E20A  C6 04  LDAB
 * E20C  F7 02 18  STAB
 * E20F  20 68  BRA
 * E211  12 3C 20 07  BRSET
 * E215  14 3C 20  BSET
 * E218  C6 08  LDAB
 * E21A  20 57  BRA
 * E21C  15 3C 20  BCLR
 * E21F  13 3C 03 05  BRCLR
 * E223  7A 00 3C  DEC
 * E226  20 33  BRA
 * E228  F6 02 16  LDAB
 * E22B  C1 47  CMPB
 * E22D  23 08  BLS
 * E22F  7F 02 16  CLR
 * E232  15 3C 40  BCLR
 * E235  20 3F  BRA
 * E237  C5 07  BITB
 * E239  26 15  BNE
 * E23B  54  LSRB
 * E23C  54  LSRB
 * E23D  54  LSRB
 * E23E  18 CE 5B 00  LDY
 * E242  CE 00 0B  LDX
 * E245  3A  ABX
 * E246  18 3A  ABY
 * E248  E6 00  LDAB
 * E24A  18 E4 00  ANDB
 * E24D  F7 02 17  STAB
 * E250  7C 02 16  INC
 * E253  78 02 17  ASL
 * E256  24 D0  BCC
 * E258  14 3C 02  BSET
 * E25B  F6 02 16  LDAB
 * E25E  CE FE 56  LDX
 * E261  3A  ABX
 * E262  A6 00  LDAA
 * E264  16  TAB
 * E265  C4 0F  ANDB
 * E267  44  LSRA
 * E268  44  LSRA
 * E269  44  LSRA
 * E26A  44  LSRA
 * E26B  FD 02 14  STD
 * E26E  C6 1C  LDAB
 * E270  14 3C 40  BSET
 * E273  F7 02 18  STAB
 * E276  15 71 01  BCLR
 * E279  12 71 01 05  BRSET
 * E27D  15 72 80  BCLR
 * E280  20 03  BRA
 * E282  14 72 80  BSET
 * E285  39  RTS
 */
