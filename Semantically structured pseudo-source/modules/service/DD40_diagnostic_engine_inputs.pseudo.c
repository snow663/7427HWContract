/* BMHM $31 — $DD40–$DE53.
 * Preserve the ordered oxygen, signal and governor checks with retained qualification and timer behavior.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_engine_inputs_DD40() {
LDD40: write8(0x0016,nzv8(read8(0x0016) & 0x7F));
LDD43: B=nzv8(read8(0x006F));
LDD45: nzv8(B & 0x24);
LDD47: if (!Z) goto LDDB2;
LDD49: if ((read8(0x0071) & 0x40) == 0x40) goto LDD58;
LDD4D: D=nzv16(read16(0x00FD));
LDD4F: D=lsrd(D);
LDD50: sub8(B,read8(0x4E32));
LDD53: if (C) goto LDDB2;
LDD55: write8(0x0071,nzv8(read8(0x0071) | 0x40));
LDD58: A=nzv8(read8(0x015F));
LDD5B: if ((read8(0x0046) & 0x08) == 0) goto LDD69;
LDD5F: sub8(A,read8(0x4E33));
LDD62: if (!C) goto LDDB2;
LDD64: write8(0x015F,inc8(read8(0x015F)));
LDD67: goto LDDB2;
LDD69: test8(A);
LDD6A: if (Z) goto LDD6D;
LDD6C: A=dec8(A);
LDD6D: write8(0x015F,nzv8(A));
LDD70: sub8(A,read8(0x4E34));
LDD73: if (!C) goto LDDB2;
LDD75: B=nzv8(read8(0x01D5));
LDD78: sub8(B,read8(0x4E36));
LDD7B: if (!C && !Z) goto LDDB2;
LDD7D: sub8(B,read8(0x4E35));
LDD80: if (C || Z) goto LDDB2;
LDD82: B=nzv8(read8(0x021C));
LDD85: sub8(B,read8(0x4E38));
LDD88: if (!C && !Z) goto LDDB7;
LDD8A: A=nzv8(read8(0x0002));
LDD8C: A=nzv8(A & 0xF0);
LDD8E: if (!Z) goto LDDBA;
LDD90: if ((read8(0x00FE) & 0x01) == 0x01) goto LDDBA;
LDD94: B=nzv8(read8(0x0006));
LDD96: sub8(B,read8(0x4E39));
LDD99: if (C || Z) goto LDDBA;
LDD9B: A=nzv8(read8(0x01D9));
LDD9E: sub8(A,read8(0x4E37));
LDDA1: if (!C && !Z) goto LDDAD;
LDDA3: test8(read8(0x021C));
LDDA6: if (Z) goto LDDBA;
LDDA8: write8(0x021C,dec8(read8(0x021C)));
LDDAB: goto LDDBA;
LDDAD: write8(0x021C,inc8(read8(0x021C)));
LDDB0: goto LDDBA;
LDDB2: clear_memory8(0x021C);
LDDB5: goto LDDBA;
LDDB7: write8(0x0016,nzv8(read8(0x0016) | 0x80));
LDDBA: write8(0x0016,nzv8(read8(0x0016) & 0xEF));
LDDBD: A=nzv8(read8(0x006F));
LDDBF: nzv8(A & 0x48);
LDDC1: if (!Z) goto LDDEE;
LDDC3: A=nzv8(read8(0x0284));
LDDC6: sub8(A,read8(0x4E3A));
LDDC9: if (!C && !Z) goto LDDEE;
LDDCB: A=nzv8(read8(0x0817));
LDDCE: sub8(A,read8(0x4E3F));
LDDD1: if (!C && !Z) goto LDE04;
LDDD3: A=nzv8(read8(0x01C6));
LDDD6: sub8(A,read8(0x4E3D));
LDDD9: if (!C) goto LDDEE;
LDDDB: A=nzv8(read8(0x0006));
LDDDD: sub8(A,read8(0x4E3E));
LDDE0: if (C || Z) goto LDDEE;
LDDE2: A=nzv8(read8(0x0062));
LDDE4: sub8(A,read8(0x4E3B));
LDDE7: if (C || Z) goto LDDEE;
LDDE9: sub8(A,read8(0x4E3C));
LDDEC: if (C || Z) goto LDDF3;
LDDEE: clear_memory8(0x0817);
LDDF1: goto LDE07;
LDDF3: A=nzv8(read8(0x01D9));
LDDF6: sub8(A,read8(0x4E40));
LDDF9: if (!C) goto LDDEE;
LDDFB: A=nzv8(read8(0x006F));
LDDFD: if (!N) goto LDE07;
LDDFF: write8(0x0817,inc8(read8(0x0817)));
LDE02: goto LDE07;
LDE04: write8(0x0016,nzv8(read8(0x0016) | 0x10));
LDE07: A=nzv8(read8(0x400F));
LDE0A: nzv8(A & 0x80);
LDE0C: if (Z) goto LDE3A;
LDE0E: A=nzv8(read8(0x5B01));
LDE11: nzv8(A & 0x20);
LDE13: if (Z) goto LDE3A;
LDE15: D=nzv16(read16(0x0849));
LDE18: if (Z) goto LDE22;
LDE1A: write8(0x0017,nzv8(read8(0x0017) & 0xDF));
LDE1D: clear_memory8(0x081C);
LDE20: goto LDE3A;
LDE22: A=nzv8(read8(0x081C));
LDE25: sub8(A,read8(0x4E43));
LDE28: if (C || Z) goto LDE2F;
LDE2A: write8(0x0017,nzv8(read8(0x0017) | 0x20));
LDE2D: goto LDE3A;
LDE2F: A=nzv8(read8(0x0284));
LDE32: sub8(A,read8(0x4E44));
LDE35: if (C || Z) goto LDE3A;
LDE37: write8(0x081C,inc8(read8(0x081C)));
LDE3A: write8(0x0018,nzv8(read8(0x0018) & 0x7F));
LDE3D: X=nzv16(0x400F);
LDE40: if ((read8(X) & 0x01) == 0) transfer(0xDE56);
LDE44: if ((read8(0x006F) & 0x10) == 0x10) goto LDE50;
LDE48: A=nzv8(read8(0x0288));
LDE4B: sub8(A,read8(0x4E4B));
LDE4E: if (C) transfer(0xDE56);
LDE50: write8(0x0018,nzv8(read8(0x0018) | 0x80));
LDE53: write8(0x006F,nzv8(read8(0x006F) | 0x10));
    transfer(0xDE56); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * DD40  15 16 80  BCLR
 * DD43  D6 6F  LDAB
 * DD45  C5 24  BITB
 * DD47  26 69  BNE
 * DD49  12 71 40 0B  BRSET
 * DD4D  DC FD  LDD
 * DD4F  04  LSRD
 * DD50  F1 4E 32  CMPB
 * DD53  25 5D  BCS
 * DD55  14 71 40  BSET
 * DD58  B6 01 5F  LDAA
 * DD5B  13 46 08 0A  BRCLR
 * DD5F  B1 4E 33  CMPA
 * DD62  24 4E  BCC
 * DD64  7C 01 5F  INC
 * DD67  20 49  BRA
 * DD69  4D  TSTA
 * DD6A  27 01  BEQ
 * DD6C  4A  DECA
 * DD6D  B7 01 5F  STAA
 * DD70  B1 4E 34  CMPA
 * DD73  24 3D  BCC
 * DD75  F6 01 D5  LDAB
 * DD78  F1 4E 36  CMPB
 * DD7B  22 35  BHI
 * DD7D  F1 4E 35  CMPB
 * DD80  23 30  BLS
 * DD82  F6 02 1C  LDAB
 * DD85  F1 4E 38  CMPB
 * DD88  22 2D  BHI
 * DD8A  96 02  LDAA
 * DD8C  84 F0  ANDA
 * DD8E  26 2A  BNE
 * DD90  12 FE 01 26  BRSET
 * DD94  D6 06  LDAB
 * DD96  F1 4E 39  CMPB
 * DD99  23 1F  BLS
 * DD9B  B6 01 D9  LDAA
 * DD9E  B1 4E 37  CMPA
 * DDA1  22 0A  BHI
 * DDA3  7D 02 1C  TST
 * DDA6  27 12  BEQ
 * DDA8  7A 02 1C  DEC
 * DDAB  20 0D  BRA
 * DDAD  7C 02 1C  INC
 * DDB0  20 08  BRA
 * DDB2  7F 02 1C  CLR
 * DDB5  20 03  BRA
 * DDB7  14 16 80  BSET
 * DDBA  15 16 10  BCLR
 * DDBD  96 6F  LDAA
 * DDBF  85 48  BITA
 * DDC1  26 2B  BNE
 * DDC3  B6 02 84  LDAA
 * DDC6  B1 4E 3A  CMPA
 * DDC9  22 23  BHI
 * DDCB  B6 08 17  LDAA
 * DDCE  B1 4E 3F  CMPA
 * DDD1  22 31  BHI
 * DDD3  B6 01 C6  LDAA
 * DDD6  B1 4E 3D  CMPA
 * DDD9  24 13  BCC
 * DDDB  96 06  LDAA
 * DDDD  B1 4E 3E  CMPA
 * DDE0  23 0C  BLS
 * DDE2  96 62  LDAA
 * DDE4  B1 4E 3B  CMPA
 * DDE7  23 05  BLS
 * DDE9  B1 4E 3C  CMPA
 * DDEC  23 05  BLS
 * DDEE  7F 08 17  CLR
 * DDF1  20 14  BRA
 * DDF3  B6 01 D9  LDAA
 * DDF6  B1 4E 40  CMPA
 * DDF9  24 F3  BCC
 * DDFB  96 6F  LDAA
 * DDFD  2A 08  BPL
 * DDFF  7C 08 17  INC
 * DE02  20 03  BRA
 * DE04  14 16 10  BSET
 * DE07  B6 40 0F  LDAA
 * DE0A  85 80  BITA
 * DE0C  27 2C  BEQ
 * DE0E  B6 5B 01  LDAA
 * DE11  85 20  BITA
 * DE13  27 25  BEQ
 * DE15  FC 08 49  LDD
 * DE18  27 08  BEQ
 * DE1A  15 17 20  BCLR
 * DE1D  7F 08 1C  CLR
 * DE20  20 18  BRA
 * DE22  B6 08 1C  LDAA
 * DE25  B1 4E 43  CMPA
 * DE28  23 05  BLS
 * DE2A  14 17 20  BSET
 * DE2D  20 0B  BRA
 * DE2F  B6 02 84  LDAA
 * DE32  B1 4E 44  CMPA
 * DE35  23 03  BLS
 * DE37  7C 08 1C  INC
 * DE3A  15 18 80  BCLR
 * DE3D  CE 40 0F  LDX
 * DE40  1F 00 01 12  BRCLR
 * DE44  12 6F 10 08  BRSET
 * DE48  B6 02 88  LDAA
 * DE4B  B1 4E 4B  CMPA
 * DE4E  25 06  BCS
 * DE50  14 18 80  BSET
 * DE53  14 6F 10  BSET
 */
