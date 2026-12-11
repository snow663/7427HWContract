/* BMHM $31 — $E11A–$E1EB.
 * Preserve pending-bank entry, intersection, age and retained-history commit, checksum and lamp selection.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_report_E11A() {
LE11A: if ((read8(0x0043) & 0x04) == 0) goto LE121;
LE11E: goto LE1EB;
LE121: if ((read8(0x0071) & 0x80) == 0) goto LE12B;
LE125: call_resident(0xE1EC,0xE128);
LE128: goto LE1DF;
LE12B: if ((read8(0x0044) & 0x10) == 0) goto LE132;
LE12F: goto LE1EB;
LE132: Y=nzv16(0x5B08);
LE136: A=clear8();
LE137: X=nzv16(0x0009);
LE13A: A=nzv8(A | read8(u16(X+0x55)));
LE13C: X=dec16_z(X);
LE13D: if (!Z) goto LE13A;
LE13F: test8(A);
LE140: if (!Z) goto LE160;
LE142: X=nzv16(0x0009);
LE145: A=nzv8(read8(Y));
LE148: A=nzv8(A & read8(u16(X+0x15)));
LE14A: write8(u16(X+0x55),nzv8(A));
LE14C: Y=dec16_z(Y);
LE14E: X=dec16_z(X);
LE14F: if (!Z) goto LE145;
LE151: A=nzv8(read8(0x022B));
LE154: if (Z) goto LE15B;
LE156: write8(0x022B,dec8(read8(0x022B)));
LE159: goto LE1C7;
LE15B: write8(0x0071,nzv8(read8(0x0071) & 0xFE));
LE15E: goto LE1C7;
LE160: X=nzv16(0x0009);
LE163: A=clear8();
LE164: B=nzv8(read8(u16(X+0x15)));
LE166: B=nzv8(B & read8(u16(X+0x55)));
LE168: B=nzv8(B & read8(Y));
LE16B: write8(u16(X+0x55),nzv8(B));
LE16D: A=nzv8(A | read8(u16(X+0x55)));
LE16F: Y=dec16_z(Y);
LE171: X=dec16_z(X);
LE172: if (!Z) goto LE164;
LE174: write8(0x022B,inc8(read8(0x022B)));
LE177: X=nzv16(0x4E2E);
LE17A: if ((read8(0x0071) & 0x01) == 0) goto LE180;
LE17E: X=inc16_z(X);
LE17F: X=inc16_z(X);
LE180: test8(A);
LE181: if (Z) goto LE184;
LE183: X=inc16_z(X);
LE184: B=nzv8(read8(X));
LE186: sub8(B,read8(0x022B));
LE189: if (!C) goto LE1C7;
LE18B: write8(0x022B,nzv8(B));
LE18E: test8(A);
LE18F: if (Z) goto LE1C7;
LE191: A=nzv8(read8(0x4E30));
LE194: write8(0x022B,nzv8(A));
LE197: B=clear8();
LE198: X=nzv16(0x0009);
LE19B: A=nzv8(read8(u16(X+0x0A)));
LE19D: A=nzv8(A | read8(u16(X+0x55)));
LE19F: write8(u16(X+0x0A),nzv8(A));
LE1A1: write8(u16(X+0x55),nzv8(B));
LE1A3: Y=dec16_z(Y);
LE1A5: X=dec16_z(X);
LE1A6: if (!Z) goto LE19B;
LE1A8: write8(0x0014,nzv8(B));
LE1AA: call_resident(0xF326,0xE1AD);
LE1AD: write8(0x0015,nzv8(A));
LE1AF: X=nzv16(0x0009);
LE1B2: Y=nzv16(0x5AFC);
LE1B6: B=nzv8(read8(u16(X+0x15)));
LE1B8: nzv8(B & read8(u16(Y+0x15)));
LE1BB: if (!Z) goto LE1C4;
LE1BD: Y=dec16_z(Y);
LE1BF: X=dec16_z(X);
LE1C0: if (!Z) goto LE1B6;
LE1C2: goto LE1C7;
LE1C4: write8(0x0071,nzv8(read8(0x0071) | 0x01));
LE1C7: if ((read8(0x004F) & 0x80) == 0x80) goto LE1D8;
LE1CB: if ((read8(0x004F) & 0x02) == 0x02) goto LE1E8;
LE1CF: if ((read8(0x0004) & 0x08) == 0x08) goto LE1D8;
LE1D3: write8(0x004F,nzv8(read8(0x004F) | 0x02));
LE1D6: goto LE1DB;
LE1D8: write8(0x004F,nzv8(read8(0x004F) & 0xFD));
LE1DB: if ((read8(0x0050) & 0x08) == 0x08) goto LE1E8;
LE1DF: if ((read8(0x0071) & 0x01) == 0x01) goto LE1E8;
LE1E3: write8(0x0072,nzv8(read8(0x0072) & 0x7F));
LE1E6: goto LE1EB;
LE1E8: write8(0x0072,nzv8(read8(0x0072) | 0x80));
LE1EB: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E11A  13 43 04 03  BRCLR
 * E11E  7E E1 EB  JMP
 * E121  13 71 80 06  BRCLR
 * E125  BD E1 EC  JSR
 * E128  7E E1 DF  JMP
 * E12B  13 44 10 03  BRCLR
 * E12F  7E E1 EB  JMP
 * E132  18 CE 5B 08  LDY
 * E136  4F  CLRA
 * E137  CE 00 09  LDX
 * E13A  AA 55  ORAA
 * E13C  09  DEX
 * E13D  26 FB  BNE
 * E13F  4D  TSTA
 * E140  26 1E  BNE
 * E142  CE 00 09  LDX
 * E145  18 A6 00  LDAA
 * E148  A4 15  ANDA
 * E14A  A7 55  STAA
 * E14C  18 09  DEY
 * E14E  09  DEX
 * E14F  26 F4  BNE
 * E151  B6 02 2B  LDAA
 * E154  27 05  BEQ
 * E156  7A 02 2B  DEC
 * E159  20 6C  BRA
 * E15B  15 71 01  BCLR
 * E15E  20 67  BRA
 * E160  CE 00 09  LDX
 * E163  4F  CLRA
 * E164  E6 15  LDAB
 * E166  E4 55  ANDB
 * E168  18 E4 00  ANDB
 * E16B  E7 55  STAB
 * E16D  AA 55  ORAA
 * E16F  18 09  DEY
 * E171  09  DEX
 * E172  26 F0  BNE
 * E174  7C 02 2B  INC
 * E177  CE 4E 2E  LDX
 * E17A  13 71 01 02  BRCLR
 * E17E  08  INX
 * E17F  08  INX
 * E180  4D  TSTA
 * E181  27 01  BEQ
 * E183  08  INX
 * E184  E6 00  LDAB
 * E186  F1 02 2B  CMPB
 * E189  24 3C  BCC
 * E18B  F7 02 2B  STAB
 * E18E  4D  TSTA
 * E18F  27 36  BEQ
 * E191  B6 4E 30  LDAA
 * E194  B7 02 2B  STAA
 * E197  5F  CLRB
 * E198  CE 00 09  LDX
 * E19B  A6 0A  LDAA
 * E19D  AA 55  ORAA
 * E19F  A7 0A  STAA
 * E1A1  E7 55  STAB
 * E1A3  18 09  DEY
 * E1A5  09  DEX
 * E1A6  26 F3  BNE
 * E1A8  D7 14  STAB
 * E1AA  BD F3 26  JSR
 * E1AD  97 15  STAA
 * E1AF  CE 00 09  LDX
 * E1B2  18 CE 5A FC  LDY
 * E1B6  E6 15  LDAB
 * E1B8  18 E5 15  BITB
 * E1BB  26 07  BNE
 * E1BD  18 09  DEY
 * E1BF  09  DEX
 * E1C0  26 F4  BNE
 * E1C2  20 03  BRA
 * E1C4  14 71 01  BSET
 * E1C7  12 4F 80 0D  BRSET
 * E1CB  12 4F 02 19  BRSET
 * E1CF  12 04 08 05  BRSET
 * E1D3  14 4F 02  BSET
 * E1D6  20 03  BRA
 * E1D8  15 4F 02  BCLR
 * E1DB  12 50 08 09  BRSET
 * E1DF  12 71 01 05  BRSET
 * E1E3  15 72 80  BCLR
 * E1E6  20 03  BRA
 * E1E8  14 72 80  BSET
 * E1EB  39  RTS
 */
