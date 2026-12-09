/* BMHM $31 — dispatcher entry, fast groups, indexed slot call and IRQ tail.
 * Scoped review of $7989–$7A84. Calls preserve their native frame and
 * continuation; a callee's internal behavior belongs to its own review.
 * $7A85–$7AA4 are table data; the alternate RTS at $7AA5 is outside this scope.
 * Machine-state conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state scheduler_dispatch_7989() {
    // Claim the pass; service may clear then set the same mirror bit.
L7989: write8(0x004F,nzv8(read8(0x004F) | 0x04));
L798C: if (!(read8(0x003B) & 0x10)) goto L79A4;
L7990: B=nzv8(read8(0x038F));
L7993: nzv8(B & 0x04);
L7995: if (Z) goto L79A4;
L7997: write8(0x0072,nzv8(read8(0x0072) & 0x7F));
L799A: B=nzv8(read8(0x0390));
L799D: nzv8(B & 0x04);
L799F: if (Z) goto L79A4;
L79A1: write8(0x0072,nzv8(read8(0x0072) | 0x80));

    // Advance on each admitted pass. Only the incremented value A0 is the epoch boundary.
L79A4: A=nzv8(read8(0x0002));
L79A6: A=inc8(A);
L79A7: sub8(A,0xA0);
L79A9: if (!Z) goto L79C5;
L79AB: B=nzv8(read8(0x0043));
L79AD: B=nzv8(B ^ 0x20);
L79AF: write8(0x0043,nzv8(B));
L79B1: if (!(read8(0x004F) & 0x80)) goto L79C4;
L79B5: X=nzv16(read16(0x00FD));
L79B7: X=inc16_z(X);
L79B8: if (Z) goto L79BC;
L79BA: write16(0x00FD,nzv16(X));
L79BC: sub16(X,read16(0x495D));
L79BF: if (C) goto L79C4;
L79C1: write8(0x0004,nzv8(read8(0x0004) & 0xEF));
L79C4: A=clear8();
L79C5: write8(0x0002,nzv8(A));

    // Publish the monitor gate under the I mask.
L79C7: I=1;
L79C8: A=nzv8(read8(0x003B));
L79CA: A=nzv8(A & 0xFB);
L79CC: if (read8(0x0051) & 0x08) goto L79D4;
L79D0: nzv8(A & 0x18);
L79D2: if (Z) goto L79D6;
L79D4: A=nzv8(A | 0x04);
L79D6: write8(0x003B,nzv8(A));
L79D8: cli_with_admission_rule();

    // Special mode skips normal fast groups and still joins slot selection.
L79D9: if (!(read8(0x001A) & 0x20)) goto L79F2;
L79DD: if (!(read8(0x0002) & 0x01)) goto L7A44;
L79E1: write8(0x0043,nzv8(read8(0x0043) | 0x80));
L79E4: call_resident(0xAC51,0x79E7);
L79E7: D=nzv16(0xAA55);
L79EA: write8(0x303A,nzv8(A));
L79ED: write8(0x303A,nzv8(B));
L79F0: goto L7A44;

    // Phase gates are separate reads around the native calls.
L79F2: call_resident(0x7BA7,0x79F5);
L79F5: if (read8(0x0002) & 0x01) goto L7A19;
L79F9: call_resident(0x9167,0x79FC);
L79FC: call_resident(0xA466,0x79FF);
L79FF: call_resident(0xD14E,0x7A02);
L7A02: call_resident(0xD1F6,0x7A05);
L7A05: call_resident(0xF5E8,0x7A08);
L7A08: if (!(read8(0x0002) & 0x02)) goto L7A11;
L7A0C: call_resident(0xB56B,0x7A0F);
L7A0F: goto L7A44;
L7A11: call_resident(0xD03E,0x7A14);
L7A14: call_resident(0xAE85,0x7A17);
L7A17: goto L7A44;
L7A19: call_resident(0x7D4B,0x7A1C);
L7A1C: call_resident(0xCDF7,0x7A1F);
L7A1F: if (!(read8(0x003B) & 0x10)) goto L7A32;
L7A23: A=nzv8(read8(0x0391));
L7A26: nzv8(A & 0x80);
L7A28: if (Z) goto L7A32;
L7A2A: write8(0x0044,nzv8(read8(0x0044) | 0x04));
L7A2D: write8(0x0043,nzv8(read8(0x0043) | 0x80));
L7A30: goto L7A35;
L7A32: call_resident(0xF3E4,0x7A35);
L7A35: if (!(read8(0x0002) & 0x02)) goto L7A41;
L7A39: call_resident(0x93D0,0x7A3C);
L7A3C: call_resident(0xC4E5,0x7A3F);
L7A3F: goto L7A44;
L7A41: call_resident(0xB32D,0x7A44);

    // The phase's low nibble selects a big-endian address word.
L7A44: B=nzv8(read8(0x0002));
L7A46: B=nzv8(B & 0x0F);
L7A48: X=nzv16(0x7A85);
L7A4B: B=asl8(B);  // C = old bit 7; V = N xor C; H preserved.
L7A4C: X=u16(X+B); // ABX leaves CCR alone.
L7A4D: X=nzv16(read16(X));
L7A4F: call_resident(X,0x7A51);

    // Profile the phase read after the slot returns, then catch up or exit.
L7A51: I=1;
L7A52: write8(0x004F,nzv8(read8(0x004F) & 0xFB));
L7A55: if (!(read8(0x0086) & 0x40)) goto L7A79;
L7A59: B=nzv8(read8(0x0002));
L7A5B: B=nzv8(B & 0x0F);
L7A5D: B=asl8(B);
L7A5E: X=nzv16(0x02D3);
L7A61: X=u16(X+B);
L7A62: D=nzv16(read16(0x300E));
L7A65: D=sub16(D,read16(0x301A));
L7A68: D=add16(D,0x0333);
L7A6B: if (!(read8(0x003A) & 0x20)) goto L7A72;
L7A6F: D=add16(D,0x0333);
L7A72: sub16(D,read16(X));
L7A75: if (C || Z) goto L7A79;
L7A77: write16(X,nzv16(D));
L7A79: if (!(read8(0x003A) & 0x20)) goto L7A84;
L7A7D: write8(0x003A,nzv8(read8(0x003A) & 0xDF));
L7A80: cli_with_admission_rule();
L7A81: goto L7989; // Native JMP; the original interrupt frame remains stacked.
L7A84: rti_restore_frame();
}

/* Exact reviewed PC/byte anchors:
 * 7989  14 4F 04  BSET
 * 798C  13 3B 10 14  BRCLR
 * 7990  F6 03 8F  LDAB
 * 7993  C5 04  BITB
 * 7995  27 0D  BEQ
 * 7997  15 72 80  BCLR
 * 799A  F6 03 90  LDAB
 * 799D  C5 04  BITB
 * 799F  27 03  BEQ
 * 79A1  14 72 80  BSET
 * 79A4  96 02  LDAA
 * 79A6  4C  INCA
 * 79A7  81 A0  CMPA
 * 79A9  26 1A  BNE
 * 79AB  D6 43  LDAB
 * 79AD  C8 20  EORB
 * 79AF  D7 43  STAB
 * 79B1  13 4F 80 0F  BRCLR
 * 79B5  DE FD  LDX
 * 79B7  08  INX
 * 79B8  27 02  BEQ
 * 79BA  DF FD  STX
 * 79BC  BC 49 5D  CPX
 * 79BF  25 03  BCS
 * 79C1  15 04 10  BCLR
 * 79C4  4F  CLRA
 * 79C5  97 02  STAA
 * 79C7  0F  SEI
 * 79C8  96 3B  LDAA
 * 79CA  84 FB  ANDA
 * 79CC  12 51 08 04  BRSET
 * 79D0  85 18  BITA
 * 79D2  27 02  BEQ
 * 79D4  8A 04  ORAA
 * 79D6  97 3B  STAA
 * 79D8  0E  CLI
 * 79D9  13 1A 20 15  BRCLR
 * 79DD  13 02 01 63  BRCLR
 * 79E1  14 43 80  BSET
 * 79E4  BD AC 51  JSR
 * 79E7  CC AA 55  LDD
 * 79EA  B7 30 3A  STAA
 * 79ED  F7 30 3A  STAB
 * 79F0  20 52  BRA
 * 79F2  BD 7B A7  JSR
 * 79F5  12 02 01 20  BRSET
 * 79F9  BD 91 67  JSR
 * 79FC  BD A4 66  JSR
 * 79FF  BD D1 4E  JSR
 * 7A02  BD D1 F6  JSR
 * 7A05  BD F5 E8  JSR
 * 7A08  13 02 02 05  BRCLR
 * 7A0C  BD B5 6B  JSR
 * 7A0F  20 33  BRA
 * 7A11  BD D0 3E  JSR
 * 7A14  BD AE 85  JSR
 * 7A17  20 2B  BRA
 * 7A19  BD 7D 4B  JSR
 * 7A1C  BD CD F7  JSR
 * 7A1F  13 3B 10 0F  BRCLR
 * 7A23  B6 03 91  LDAA
 * 7A26  85 80  BITA
 * 7A28  27 08  BEQ
 * 7A2A  14 44 04  BSET
 * 7A2D  14 43 80  BSET
 * 7A30  20 03  BRA
 * 7A32  BD F3 E4  JSR
 * 7A35  13 02 02 08  BRCLR
 * 7A39  BD 93 D0  JSR
 * 7A3C  BD C4 E5  JSR
 * 7A3F  20 03  BRA
 * 7A41  BD B3 2D  JSR
 * 7A44  D6 02  LDAB
 * 7A46  C4 0F  ANDB
 * 7A48  CE 7A 85  LDX
 * 7A4B  58  ASLB
 * 7A4C  3A  ABX
 * 7A4D  EE 00  LDX
 * 7A4F  AD 00  JSR
 * 7A51  0F  SEI
 * 7A52  15 4F 04  BCLR
 * 7A55  13 86 40 20  BRCLR
 * 7A59  D6 02  LDAB
 * 7A5B  C4 0F  ANDB
 * 7A5D  58  ASLB
 * 7A5E  CE 02 D3  LDX
 * 7A61  3A  ABX
 * 7A62  FC 30 0E  LDD
 * 7A65  B3 30 1A  SUBD
 * 7A68  C3 03 33  ADDD
 * 7A6B  13 3A 20 03  BRCLR
 * 7A6F  C3 03 33  ADDD
 * 7A72  1A A3 00  CPD
 * 7A75  23 02  BLS
 * 7A77  ED 00  STD
 * 7A79  13 3A 20 07  BRCLR
 * 7A7D  15 3A 20  BCLR
 * 7A80  0E  CLI
 * 7A81  7E 79 89  JMP
 * 7A84  3B  RTI
 */
