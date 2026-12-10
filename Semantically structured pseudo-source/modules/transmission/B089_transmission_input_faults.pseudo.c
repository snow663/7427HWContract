/* BMHM $31 — $B089–$B0E3.
 * Read live reaction bits after producers run. Retain selector priority and reaction order.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_input_faults_B089() {
LB089: call_resident(0xE8C8,0xB08C);
LB08C: call_resident(0xECCC,0xB08F);
LB08F: call_resident(0xE6F5,0xB092);
LB092: if ((read8(0x0098) & 0x04) == 0) goto LB09A;
LB096: A=nzv8(0x88);
LB098: write8(0x00A2,nzv8(A));
LB09A: X=nzv16(0x5B00);
LB09D: A=nzv8(read8(0x009F));
LB09F: if ((read8(u16(X+0x32)) & 0x20) == 0) goto LB0AD;
LB0A3: if ((read8(0x001D) & 0x20) == 0) goto LB0AD;
LB0A7: A=nzv8(A & 0xF0);
LB0A9: A=nzv8(A | 0x09);
LB0AB: goto LB0BC;
LB0AD: nzv8(A & 0x04);
LB0AF: if (Z) goto LB0BE;
LB0B1: if ((read8(0x0098) & 0x04) == 0x04) goto LB0BA;
LB0B5: B=nzv8(read8(0x5D0F));
LB0B8: if (Z) goto LB0BC;
LB0BA: A=nzv8(A ^ 0x05);
LB0BC: write8(0x009F,nzv8(A));
LB0BE: call_resident(0xE7C7,0xB0C1);
LB0C1: call_resident(0xE808,0xB0C4);
LB0C4: call_resident(0xE5CF,0xB0C7);
LB0C7: call_resident(0xEBC0,0xB0CA);
LB0CA: X=nzv16(0x400F);
LB0CD: if ((read8(X) & 0x80) == 0x80) goto LB0D4;
LB0D1: call_resident(0xE847,0xB0D4);
LB0D4: call_resident(0xEF2B,0xB0D7);
LB0D7: call_resident(0xEB81,0xB0DA);
LB0DA: call_resident(0xE60B,0xB0DD);
LB0DD: call_resident(0xE6E4,0xB0E0);
LB0E0: call_resident(0xE5F1,0xB0E3);
LB0E3: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B089  BD E8 C8  JSR
 * B08C  BD EC CC  JSR
 * B08F  BD E6 F5  JSR
 * B092  13 98 04 04  BRCLR
 * B096  86 88  LDAA
 * B098  97 A2  STAA
 * B09A  CE 5B 00  LDX
 * B09D  96 9F  LDAA
 * B09F  1F 32 20 0A  BRCLR
 * B0A3  13 1D 20 06  BRCLR
 * B0A7  84 F0  ANDA
 * B0A9  8A 09  ORAA
 * B0AB  20 0F  BRA
 * B0AD  85 04  BITA
 * B0AF  27 0D  BEQ
 * B0B1  12 98 04 05  BRSET
 * B0B5  F6 5D 0F  LDAB
 * B0B8  27 02  BEQ
 * B0BA  88 05  EORA
 * B0BC  97 9F  STAA
 * B0BE  BD E7 C7  JSR
 * B0C1  BD E8 08  JSR
 * B0C4  BD E5 CF  JSR
 * B0C7  BD EB C0  JSR
 * B0CA  CE 40 0F  LDX
 * B0CD  1E 00 80 03  BRSET
 * B0D1  BD E8 47  JSR
 * B0D4  BD EF 2B  JSR
 * B0D7  BD EB 81  JSR
 * B0DA  BD E6 0B  JSR
 * B0DD  BD E6 E4  JSR
 * B0E0  BD E5 F1  JSR
 * B0E3  39  RTS
 */
