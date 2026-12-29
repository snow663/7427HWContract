/* BMHM $31 — $FACA–$FB47.
 * Qualify the cycling path, preserve the phase clamp and latch update, and select the cycling or default output row.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_outputs_FACA() {
LFACA: X=nzv16(0xFC01);
LFACD: test8(B);
LFACE: if (!Z) goto LFB39;
LFAD0: Y=nzv16(0x3064);
LFAD4: if ((read8(Y) & 0x80) == 0) goto LFB39;
LFAD9: X=nzv16(0xDFFF);
LFADC: write16(0x3FCC,nzv16(X));
LFADF: call_resident(0xFBD6,0xFAE2);
LFAE2: X=nzv16(0xDFFF);
LFAE5: write16(0x3FEA,nzv16(X));
LFAE8: call_resident(0xFBD6,0xFAEB);
LFAEB: D=nzv16(0x00C5);
LFAEE: write16(0x3FCE,nzv16(D));
LFAF1: call_resident(0xFBD6,0xFAF4);
LFAF4: X=nzv16(0x0042);
LFAF7: write16(0x3FDC,nzv16(X));
LFAFA: call_resident(0xFBD6,0xFAFD);
LFAFD: D=nzv16(0xFFF1);
LFB00: D=sub16(D,0x0005);
LFB03: write16(0x3FF6,nzv16(D));
LFB06: B=nzv8(read8(0x0002));
LFB08: sub8(B,0x4F);
LFB0A: if (C || Z) goto LFB0D;
LFB0C: B=clear8();
LFB0D: write8(0x0002,nzv8(B));
LFB0F: nzv8(B & 0x0F);
LFB11: if (!Z) transfer(0xFAC7);
LFB13: push8(B);
LFB14: A=nzv8(read8(0x3062));
LFB17: B=nzv8(A);
LFB18: A=nzv8(A & 0x0C);
LFB1A: if (Z) goto LFB24;
LFB1C: sub8(A,0x0C);
LFB1E: if (Z) goto LFB24;
LFB20: B=nzv8(B ^ 0x08);
LFB22: goto LFB26;
LFB24: B=nzv8(B ^ 0x04);
LFB26: B=nzv8(B | 0x30);
LFB28: write8(0x3062,nzv8(B));
LFB2B: B=pull8();
LFB2C: B=lsr8(B);
LFB2D: B=lsr8(B);
LFB2E: B=lsr8(B);
LFB2F: B=lsr8(B);
LFB30: A=nzv8(0x03);
LFB32: D=u16(A*B); C=bit(D,7);
LFB33: X=nzv16(0xFBF2);
LFB36: X=u16(X+B);
LFB37: transfer(0xFB4A);
LFB39: A=nzv8(read8(0x3062));
LFB3C: A=nzv8(A & 0xE3);
LFB3E: write8(0x3062,nzv8(A));
LFB41: D=nzv16(0x0000);
LFB44: write16(0x3FCE,nzv16(D));
LFB47: call_resident(0xFBD6,0xFB4A);
    transfer(0xFB4A); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * FACA  CE FC 01  LDX
 * FACD  5D  TSTB
 * FACE  26 69  BNE
 * FAD0  18 CE 30 64  LDY
 * FAD4  18 1F 00 80 60  BRCLR
 * FAD9  CE DF FF  LDX
 * FADC  FF 3F CC  STX
 * FADF  BD FB D6  JSR
 * FAE2  CE DF FF  LDX
 * FAE5  FF 3F EA  STX
 * FAE8  BD FB D6  JSR
 * FAEB  CC 00 C5  LDD
 * FAEE  FD 3F CE  STD
 * FAF1  BD FB D6  JSR
 * FAF4  CE 00 42  LDX
 * FAF7  FF 3F DC  STX
 * FAFA  BD FB D6  JSR
 * FAFD  CC FF F1  LDD
 * FB00  83 00 05  SUBD
 * FB03  FD 3F F6  STD
 * FB06  D6 02  LDAB
 * FB08  C1 4F  CMPB
 * FB0A  23 01  BLS
 * FB0C  5F  CLRB
 * FB0D  D7 02  STAB
 * FB0F  C5 0F  BITB
 * FB11  26 B4  BNE
 * FB13  37  PSHB
 * FB14  B6 30 62  LDAA
 * FB17  16  TAB
 * FB18  84 0C  ANDA
 * FB1A  27 08  BEQ
 * FB1C  81 0C  CMPA
 * FB1E  27 04  BEQ
 * FB20  C8 08  EORB
 * FB22  20 02  BRA
 * FB24  C8 04  EORB
 * FB26  CA 30  ORAB
 * FB28  F7 30 62  STAB
 * FB2B  33  PULB
 * FB2C  54  LSRB
 * FB2D  54  LSRB
 * FB2E  54  LSRB
 * FB2F  54  LSRB
 * FB30  86 03  LDAA
 * FB32  3D  MUL
 * FB33  CE FB F2  LDX
 * FB36  3A  ABX
 * FB37  20 11  BRA
 * FB39  B6 30 62  LDAA
 * FB3C  84 E3  ANDA
 * FB3E  B7 30 62  STAA
 * FB41  CC 00 00  LDD
 * FB44  FD 3F CE  STD
 * FB47  BD FB D6  JSR
 */
