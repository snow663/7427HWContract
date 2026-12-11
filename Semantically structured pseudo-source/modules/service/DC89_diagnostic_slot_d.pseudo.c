/* BMHM $31 — $DC89–$DD3E.
 * Qualify diagnostics by full phase, switch and run state. Preserve display latches and aged history clear before entering monitors.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_slot_d_DC89() {
LDC89: write8(0x006F,nzv8(read8(0x006F) | 0x80));
LDC8C: if ((read8(0x0002) & 0xF0) == 0) goto LDC93;
LDC90: write8(0x006F,nzv8(read8(0x006F) & 0x7F));
LDC93: if ((read8(0x0050) & 0x10) == 0x10) goto LDCA0;
LDC97: write8(0x0071,nzv8(read8(0x0071) & 0x7F));
LDC9A: write8(0x0043,nzv8(read8(0x0043) & 0xE3));
LDC9D: goto LDCF5;
LDCA0: write8(0x0071,nzv8(read8(0x0071) | 0x80));
LDCA3: clear_memory8(0x022B);
LDCA6: if ((read8(0x004F) & 0x80) == 0x80) goto LDCB0;
LDCAA: write8(0x0043,nzv8(read8(0x0043) & 0xE3));
LDCAD: goto LDD06;
LDCB0: if ((read8(0x003E) & 0x80) == 0x80) goto LDCC2;
LDCB4: A=nzv8(read8(0x0043));
LDCB6: A=nzv8(A & 0xF7);
LDCB8: A=nzv8(A ^ 0x40);
LDCBA: write8(0x0043,nzv8(A));
LDCBC: nzv8(A & 0x40);
LDCBE: if (!Z) goto LDCEA;
LDCC0: goto LDCDE;
LDCC2: if ((read8(0x0043) & 0x08) == 0x08) goto LDCD3;
LDCC6: if ((read8(0x006F) & 0x80) == 0) goto LDCB4;
LDCCA: write8(0x0043,nzv8(read8(0x0043) | 0x08));
LDCCD: if ((read8(0x003E) & 0x40) == 0x40) goto LDCE2;
LDCD1: goto LDCE7;
LDCD3: if ((read8(0x006F) & 0x80) == 0) goto LDCEA;
LDCD7: if ((read8(0x0043) & 0x10) == 0) goto LDCCD;
LDCDB: write8(0x0043,nzv8(read8(0x0043) & 0xEF));
LDCDE: if ((read8(0x0072) & 0x80) == 0x80) goto LDCE7;
LDCE2: write8(0x0072,nzv8(read8(0x0072) | 0x80));
LDCE5: goto LDCEA;
LDCE7: write8(0x0072,nzv8(read8(0x0072) & 0x7F));
LDCEA: A=clear8();
LDCEB: write8(0x003C,nzv8(A));
LDCED: write8(0x0216,nzv8(A));
LDCF0: write8(0x0043,nzv8(read8(0x0043) | 0x04));
LDCF3: goto LDD14;
LDCF5: A=clear8();
LDCF6: write8(0x003C,nzv8(A));
LDCF8: write8(0x0216,nzv8(A));
LDCFB: if ((read8(0x001A) & 0x20) == 0) goto LDD02;
LDCFF: transfer(0xE1E8);
LDD02: if ((read8(0x004F) & 0x80) == 0x80) goto LDD14;
LDD06: A=clear8();
LDD07: B=clear8();
LDD08: write8(0x0228,nzv8(A));
LDD0B: write8(0x0219,nzv8(A));
LDD0E: write16(0x021A,nzv16(D));
LDD11: transfer(0xE11A);
LDD14: if ((read8(0x0043) & 0x02) == 0x02) transfer(0xDD40);
LDD18: B=nzv8(read8(0x00FE));
LDD1A: sub8(B,0x0A);
LDD1C: if (C) transfer(0xDD40);
LDD1E: write8(0x0043,nzv8(read8(0x0043) | 0x02));
LDD21: write8(0x0014,inc8(read8(0x0014)));
LDD24: write8(0x0015,dec8(read8(0x0015)));
LDD27: A=nzv8(read8(0x0014));
LDD29: sub8(A,read8(0x5B12));
LDD2C: if (C || Z) transfer(0xDD40);
LDD2E: A=clear8();
LDD2F: X=nzv16(0x0009);
LDD32: write8(u16(X+0x0A),nzv8(A));
LDD34: X=dec16_z(X);
LDD35: if (!Z) goto LDD32;
LDD37: write8(0x0014,nzv8(A));
LDD39: write8(0x003C,nzv8(A));
LDD3B: call_resident(0xF326,0xDD3E);
LDD3E: write8(0x0015,nzv8(A));
    transfer(0xDD40); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * DC89  14 6F 80  BSET
 * DC8C  13 02 F0 03  BRCLR
 * DC90  15 6F 80  BCLR
 * DC93  12 50 10 09  BRSET
 * DC97  15 71 80  BCLR
 * DC9A  15 43 1C  BCLR
 * DC9D  7E DC F5  JMP
 * DCA0  14 71 80  BSET
 * DCA3  7F 02 2B  CLR
 * DCA6  12 4F 80 06  BRSET
 * DCAA  15 43 1C  BCLR
 * DCAD  7E DD 06  JMP
 * DCB0  12 3E 80 0E  BRSET
 * DCB4  96 43  LDAA
 * DCB6  84 F7  ANDA
 * DCB8  88 40  EORA
 * DCBA  97 43  STAA
 * DCBC  85 40  BITA
 * DCBE  26 2A  BNE
 * DCC0  20 1C  BRA
 * DCC2  12 43 08 0D  BRSET
 * DCC6  13 6F 80 EA  BRCLR
 * DCCA  14 43 08  BSET
 * DCCD  12 3E 40 11  BRSET
 * DCD1  20 14  BRA
 * DCD3  13 6F 80 13  BRCLR
 * DCD7  13 43 10 F2  BRCLR
 * DCDB  15 43 10  BCLR
 * DCDE  12 72 80 05  BRSET
 * DCE2  14 72 80  BSET
 * DCE5  20 03  BRA
 * DCE7  15 72 80  BCLR
 * DCEA  4F  CLRA
 * DCEB  97 3C  STAA
 * DCED  B7 02 16  STAA
 * DCF0  14 43 04  BSET
 * DCF3  20 1F  BRA
 * DCF5  4F  CLRA
 * DCF6  97 3C  STAA
 * DCF8  B7 02 16  STAA
 * DCFB  13 1A 20 03  BRCLR
 * DCFF  7E E1 E8  JMP
 * DD02  12 4F 80 0E  BRSET
 * DD06  4F  CLRA
 * DD07  5F  CLRB
 * DD08  B7 02 28  STAA
 * DD0B  B7 02 19  STAA
 * DD0E  FD 02 1A  STD
 * DD11  7E E1 1A  JMP
 * DD14  12 43 02 28  BRSET
 * DD18  D6 FE  LDAB
 * DD1A  C1 0A  CMPB
 * DD1C  25 22  BCS
 * DD1E  14 43 02  BSET
 * DD21  7C 00 14  INC
 * DD24  7A 00 15  DEC
 * DD27  96 14  LDAA
 * DD29  B1 5B 12  CMPA
 * DD2C  23 12  BLS
 * DD2E  4F  CLRA
 * DD2F  CE 00 09  LDX
 * DD32  A7 0A  STAA
 * DD34  09  DEX
 * DD35  26 FB  BNE
 * DD37  97 14  STAA
 * DD39  97 3C  STAA
 * DD3B  BD F3 26  JSR
 * DD3E  97 15  STAA
 */
