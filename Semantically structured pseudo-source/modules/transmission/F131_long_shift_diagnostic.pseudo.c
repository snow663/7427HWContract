/* BMHM $31 — $F131–$F1DC.
 * Preserve first-use initialization, per-gear duration checks and evidence counters, and the fault write at the configured count.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state long_shift_diagnostic_F131() {
LF131: if ((read8(0x003B) & 0x04) == 0x04) goto LF1A1;
LF135: X=nzv16(0x5B00);
LF138: if ((read8(u16(X+0x08)) & 0x04) == 0) goto LF1A1;
LF13C: if ((read8(0x0096) & 0x40) == 0x40) goto LF156;
LF140: write8(0x0096,nzv8(read8(0x0096) | 0x40));
LF143: if ((read8(0x001E) & 0x04) == 0) goto LF1A1;
LF147: B=nzv8(read8(0x0031));
LF149: sub8(B,read8(u16(X+0xCA)));
LF14B: if (!C) goto LF1A1;
LF14D: B=inc8(B);
LF14E: B=inc8(B);
LF14F: write8(0x0031,nzv8(B));
LF151: write8(0x001E,nzv8(read8(0x001E) & 0xFB));
LF154: goto LF1A1;
LF156: if ((read8(0x001E) & 0x04) == 0x04) goto LF1A1;
LF15A: A=nzv8(read8(0x0148));
LF15D: A=asl8(A);
LF15E: if (C) goto LF166;
LF160: A=asl8(A);
LF161: if (C) goto LF166;
LF163: A=asl8(A);
LF164: if (!C) goto LF168;
LF166: A=nzv8(0xFF);
LF168: Y=nzv16(0xBC6B);
LF16C: B=nzv8(read8(0x00D9));
LF16E: B=dec8(B);
LF16F: if (N) goto LF1A1;
LF171: B=asl8(B);
LF172: Y=u16(Y+B);
LF174: push16(X);
LF175: X=nzv16(read16(Y));
LF178: push8(A);
LF179: A=nzv8(read8(0x00B2));
LF17B: call_resident(0xF4C1,0xF17E);
LF17E: A=sub8(A,0x80);
LF180: B=pull8();
LF181: X=pull16();
LF182: sub8(A,B);
LF183: if (!Z && N == V) goto LF1A1;
LF185: B=nzv8(read8(0x00D9));
LF187: B=dec8(B);
LF188: if (N) goto LF1A1;
LF18A: if (!Z) goto LF1A3;
LF18C: B=nzv8(read8(0x0136));
LF18F: sub8(B,read8(u16(X+0xC4)));
LF191: if (C || Z) goto LF1DC;
LF193: call_resident(0xF1DD,0xF196);
LF196: if (C) goto LF1DC;
LF198: A=nzv8(read8(0x0032));
LF19A: A=inc8(A);
LF19B: sub8(A,read8(u16(X+0xC7)));
LF19D: if (!C) goto LF1D9;
LF19F: write8(0x0032,nzv8(A));
LF1A1: goto LF1DC;
LF1A3: sub8(B,0x01);
LF1A5: if (!Z) goto LF1BE;
LF1A7: B=nzv8(read8(0x0137));
LF1AA: sub8(B,read8(u16(X+0xC5)));
LF1AC: if (C || Z) goto LF1DC;
LF1AE: call_resident(0xF1DD,0xF1B1);
LF1B1: if (C) goto LF1DC;
LF1B3: A=nzv8(read8(0x0033));
LF1B5: A=inc8(A);
LF1B6: sub8(A,read8(u16(X+0xC8)));
LF1B8: if (!C) goto LF1D9;
LF1BA: write8(0x0033,nzv8(A));
LF1BC: goto LF1DC;
LF1BE: sub8(B,0x02);
LF1C0: if (!Z) goto LF1DC;
LF1C2: B=nzv8(read8(0x0138));
LF1C5: sub8(B,read8(u16(X+0xC6)));
LF1C7: if (C || Z) goto LF1DC;
LF1C9: call_resident(0xF1DD,0xF1CC);
LF1CC: if (C) goto LF1DC;
LF1CE: A=nzv8(read8(0x0034));
LF1D0: A=inc8(A);
LF1D1: sub8(A,read8(u16(X+0xC9)));
LF1D3: if (!C) goto LF1D9;
LF1D5: write8(0x0034,nzv8(A));
LF1D7: goto LF1DC;
LF1D9: write8(0x001E,nzv8(read8(0x001E) | 0x04));
LF1DC: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F131  12 3B 04 6C  BRSET
 * F135  CE 5B 00  LDX
 * F138  1F 08 04 65  BRCLR
 * F13C  12 96 40 16  BRSET
 * F140  14 96 40  BSET
 * F143  13 1E 04 5A  BRCLR
 * F147  D6 31  LDAB
 * F149  E1 CA  CMPB
 * F14B  24 54  BCC
 * F14D  5C  INCB
 * F14E  5C  INCB
 * F14F  D7 31  STAB
 * F151  15 1E 04  BCLR
 * F154  20 4B  BRA
 * F156  12 1E 04 47  BRSET
 * F15A  B6 01 48  LDAA
 * F15D  48  ASLA
 * F15E  25 06  BCS
 * F160  48  ASLA
 * F161  25 03  BCS
 * F163  48  ASLA
 * F164  24 02  BCC
 * F166  86 FF  LDAA
 * F168  18 CE BC 6B  LDY
 * F16C  D6 D9  LDAB
 * F16E  5A  DECB
 * F16F  2B 30  BMI
 * F171  58  ASLB
 * F172  18 3A  ABY
 * F174  3C  PSHX
 * F175  CD EE 00  LDX
 * F178  36  PSHA
 * F179  96 B2  LDAA
 * F17B  BD F4 C1  JSR
 * F17E  80 80  SUBA
 * F180  33  PULB
 * F181  38  PULX
 * F182  11  CBA
 * F183  2E 1C  BGT
 * F185  D6 D9  LDAB
 * F187  5A  DECB
 * F188  2B 17  BMI
 * F18A  26 17  BNE
 * F18C  F6 01 36  LDAB
 * F18F  E1 C4  CMPB
 * F191  23 49  BLS
 * F193  BD F1 DD  JSR
 * F196  25 44  BCS
 * F198  96 32  LDAA
 * F19A  4C  INCA
 * F19B  A1 C7  CMPA
 * F19D  24 3A  BCC
 * F19F  97 32  STAA
 * F1A1  20 39  BRA
 * F1A3  C1 01  CMPB
 * F1A5  26 17  BNE
 * F1A7  F6 01 37  LDAB
 * F1AA  E1 C5  CMPB
 * F1AC  23 2E  BLS
 * F1AE  BD F1 DD  JSR
 * F1B1  25 29  BCS
 * F1B3  96 33  LDAA
 * F1B5  4C  INCA
 * F1B6  A1 C8  CMPA
 * F1B8  24 1F  BCC
 * F1BA  97 33  STAA
 * F1BC  20 1E  BRA
 * F1BE  C1 02  CMPB
 * F1C0  26 1A  BNE
 * F1C2  F6 01 38  LDAB
 * F1C5  E1 C6  CMPB
 * F1C7  23 13  BLS
 * F1C9  BD F1 DD  JSR
 * F1CC  25 0E  BCS
 * F1CE  96 34  LDAA
 * F1D0  4C  INCA
 * F1D1  A1 C9  CMPA
 * F1D3  24 04  BCC
 * F1D5  97 34  STAA
 * F1D7  20 03  BRA
 * F1D9  14 1E 04  BSET
 * F1DC  39  RTS
 */
