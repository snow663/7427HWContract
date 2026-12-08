/* BMHM $31 — CB15..CC34;107 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/sensors/ac_switch_inputs.c
 * Finding: Diagnostic prefix executes even when AC feature disabled. Literal SEI, clear0050 mask18, classify082F at 28/64 hex, then CLI. Timers have distinct strict/equality and wrap behavior; retained mirror controls separate thresholds. Native jumps share reload and guard paths.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state ac_switch_inputs_CB15() {
LCB15: I=1;
LCB16: write8(0x0050,nzv8(read8(0x0050) & ~ 0x18));
LCB19: A=nzv8(read8(0x082F));
LCB1C: (void)sub8(A,0x28);
LCB1E: if (C) goto LCB2D;
LCB20: (void)sub8(A,0x64);
LCB22: if (!C) goto LCB30;
LCB24: if ((!(read8(0x0044) & 0x01))) goto LCB30;
LCB28: write8(0x0050,nzv8(read8(0x0050) | 0x08));
LCB2B: goto LCB30;
LCB2D: write8(0x0050,nzv8(read8(0x0050) | 0x10));
LCB30: cli_with_admission_rule();
LCB31: X=nzv16(0x400F);
LCB34: if (((read8(u16(X+0x00)) & 0x04))) goto LCB3B;
LCB38: goto LCC34;
LCB3B: D=nzv16(read16(0x00FD));
LCB3D: (void)sub16(D,read16(0x4022));
LCB41: if (C) goto LCB47;
LCB43: if (((read8(0x004D) & 0x01))) goto LCB55;
LCB47: A=nzv8(read8(0x4012));
LCB4A: write8(0x0830,nzv8(A));
LCB4D: A=nzv8(read8(0x4013));
LCB50: write8(0x0831,nzv8(A));
LCB53: goto LCB86;
LCB55: A=nzv8(read8(0x0830));
LCB58: if (Z) goto LCB5F;
LCB5A: write8(0x0830,dec8(read8(0x0830)));
LCB5D: goto LCB86;
LCB5F: A=nzv8(read8(0x4011));
LCB62: if (((read8(0x0041) & 0x10))) goto LCB69;
LCB66: A=nzv8(read8(0x4010));
LCB69: (void)sub8(A,read8(0x01D9));
LCB6C: if (C) goto LCB7A;
LCB6E: X=nzv16(0x0000);
LCB71: write16(0x0834,nzv16(X));
LCB74: if ((!(read8(0x0036) & 0x10))) goto LCBBA;
LCB78: goto LCBB5;
LCB7A: X=nzv16(read16(0x0834));
LCB7D: (void)sub16(X,read16(0x4020));
LCB80: if (!C && !Z) goto LCB74;
LCB82: X=inc16_z(X);
LCB83: write16(0x0834,nzv16(X));
LCB86: if ((!(read8(0x004F) & 0x80))) goto LCBB2;
LCB8A: A=nzv8(read8(0x0062));
LCB8C: (void)sub8(A,read8(0x4019));
LCB8F: if (C || Z) goto LCB9F;
LCB91: write8(0x0052,nzv8(read8(0x0052) | 0x10));
LCB94: clear_memory8(0x0833);
LCB97: A=nzv8(read8(0x4013));
LCB9A: write8(0x0831,nzv8(A));
LCB9D: goto LCBB2;
LCB9F: A=nzv8(read8(0x0833));
LCBA2: (void)sub8(A,read8(0x4016));
LCBA5: if (C) goto LCBAC;
LCBA7: write8(0x0052,nzv8(read8(0x0052) & ~ 0x10));
LCBAA: goto LCBB2;
LCBAC: A=inc8(A);
LCBAD: if (Z) goto LCBB2;
LCBAF: write8(0x0833,nzv8(A));
LCBB2: write8(0x0052,nzv8(read8(0x0052) & ~ 0x20));
LCBB5: write8(0x0041,nzv8(read8(0x0041) & ~ 0x10));
LCBB8: goto LCC34;
LCBBA: A=nzv8(read8(0x401B));
LCBBD: if (((read8(0x0041) & 0x10))) goto LCBC4;
LCBC1: A=nzv8(read8(0x401A));
LCBC4: (void)sub8(A,read8(0x0006));
LCBC6: if (C) goto LCB4D;
LCBC8: A=nzv8(read8(0x401C));
LCBCB: if (((read8(0x0041) & 0x10))) goto LCBD2;
LCBCF: A=nzv8(read8(0x401D));
LCBD2: if (((read8(0x0016) & 0x10))) goto LCBFC;
LCBD6: (void)sub8(A,read8(0x0284));
LCBD9: if (C || Z) goto LCBFC;
LCBDB: A=nzv8(read8(0x401E));
LCBDE: if ((!(read8(0x0041) & 0x10))) goto LCBEB;
LCBE2: A=nzv8(read8(0x401F));
LCBE5: B=nzv8(read8(0x4014));
LCBE8: write8(0x0836,nzv8(B));
LCBEB: (void)sub8(A,read8(0x01D9));
LCBEE: if (!C) goto LCBFC;
LCBF0: A=nzv8(read8(0x0836));
LCBF3: if (Z) goto LCBFC;
LCBF5: A=dec8(A);
LCBF6: write8(0x0836,nzv8(A));
LCBF9: goto LCB4D;
LCBFC: A=nzv8(read8(0x4017));
LCBFF: if (((read8(0x0041) & 0x10))) goto LCC06;
LCC03: A=nzv8(read8(0x4018));
LCC06: (void)sub8(A,read8(0x0062));
LCC08: if (C) goto LCC0F;
LCC0A: clear_memory8(0x0832);
LCC0D: goto LCC1D;
LCC0F: A=nzv8(read8(0x0832));
LCC12: (void)sub8(A,read8(0x4015));
LCC15: if (!C) goto LCC21;
LCC17: A=inc8(A);
LCC18: if (Z) goto LCC1D;
LCC1A: write8(0x0832,nzv8(A));
LCC1D: if ((!(read8(0x0052) & 0x10))) goto LCC24;
LCC21: goto LCB86;
LCC24: write8(0x0052,nzv8(read8(0x0052) | 0x20));
LCC27: A=nzv8(read8(0x0831));
LCC2A: if (Z) goto LCC31;
LCC2C: write8(0x0831,dec8(read8(0x0831)));
LCC2F: goto LCC34;
LCC31: write8(0x0041,nzv8(read8(0x0041) | 0x10));
LCC34: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CB15  0F  SEI
 * CB16  15 50 18  BCLR
 * CB19  B6 08 2F  LDAA
 * CB1C  81 28  CMPA
 * CB1E  25 0D  BCS
 * CB20  81 64  CMPA
 * CB22  24 0C  BCC
 * CB24  13 44 01 08  BRCLR
 * CB28  14 50 08  BSET
 * CB2B  20 03  BRA
 * CB2D  14 50 10  BSET
 * CB30  0E  CLI
 * CB31  CE 40 0F  LDX
 * CB34  1E 00 04 03  BRSET
 * CB38  7E CC 34  JMP
 * CB3B  DC FD  LDD
 * CB3D  1A B3 40 22  CPD
 * CB41  25 04  BCS
 * CB43  12 4D 01 0E  BRSET
 * CB47  B6 40 12  LDAA
 * CB4A  B7 08 30  STAA
 * CB4D  B6 40 13  LDAA
 * CB50  B7 08 31  STAA
 * CB53  20 31  BRA
 * CB55  B6 08 30  LDAA
 * CB58  27 05  BEQ
 * CB5A  7A 08 30  DEC
 * CB5D  20 27  BRA
 * CB5F  B6 40 11  LDAA
 * CB62  12 41 10 03  BRSET
 * CB66  B6 40 10  LDAA
 * CB69  B1 01 D9  CMPA
 * CB6C  25 0C  BCS
 * CB6E  CE 00 00  LDX
 * CB71  FF 08 34  STX
 * CB74  13 36 10 42  BRCLR
 * CB78  20 3B  BRA
 * CB7A  FE 08 34  LDX
 * CB7D  BC 40 20  CPX
 * CB80  22 F2  BHI
 * CB82  08  INX
 * CB83  FF 08 34  STX
 * CB86  13 4F 80 28  BRCLR
 * CB8A  96 62  LDAA
 * CB8C  B1 40 19  CMPA
 * CB8F  23 0E  BLS
 * CB91  14 52 10  BSET
 * CB94  7F 08 33  CLR
 * CB97  B6 40 13  LDAA
 * CB9A  B7 08 31  STAA
 * CB9D  20 13  BRA
 * CB9F  B6 08 33  LDAA
 * CBA2  B1 40 16  CMPA
 * CBA5  25 05  BCS
 * CBA7  15 52 10  BCLR
 * CBAA  20 06  BRA
 * CBAC  4C  INCA
 * CBAD  27 03  BEQ
 * CBAF  B7 08 33  STAA
 * CBB2  15 52 20  BCLR
 * CBB5  15 41 10  BCLR
 * CBB8  20 7A  BRA
 * CBBA  B6 40 1B  LDAA
 * CBBD  12 41 10 03  BRSET
 * CBC1  B6 40 1A  LDAA
 * CBC4  91 06  CMPA
 * CBC6  25 85  BCS
 * CBC8  B6 40 1C  LDAA
 * CBCB  12 41 10 03  BRSET
 * CBCF  B6 40 1D  LDAA
 * CBD2  12 16 10 26  BRSET
 * CBD6  B1 02 84  CMPA
 * CBD9  23 21  BLS
 * CBDB  B6 40 1E  LDAA
 * CBDE  13 41 10 09  BRCLR
 * CBE2  B6 40 1F  LDAA
 * CBE5  F6 40 14  LDAB
 * CBE8  F7 08 36  STAB
 * CBEB  B1 01 D9  CMPA
 * CBEE  24 0C  BCC
 * CBF0  B6 08 36  LDAA
 * CBF3  27 07  BEQ
 * CBF5  4A  DECA
 * CBF6  B7 08 36  STAA
 * CBF9  7E CB 4D  JMP
 * CBFC  B6 40 17  LDAA
 * CBFF  12 41 10 03  BRSET
 * CC03  B6 40 18  LDAA
 * CC06  91 62  CMPA
 * CC08  25 05  BCS
 * CC0A  7F 08 32  CLR
 * CC0D  20 0E  BRA
 * CC0F  B6 08 32  LDAA
 * CC12  B1 40 15  CMPA
 * CC15  24 0A  BCC
 * CC17  4C  INCA
 * CC18  27 03  BEQ
 * CC1A  B7 08 32  STAA
 * CC1D  13 52 10 03  BRCLR
 * CC21  7E CB 86  JMP
 * CC24  14 52 20  BSET
 * CC27  B6 08 31  LDAA
 * CC2A  27 05  BEQ
 * CC2C  7A 08 31  DEC
 * CC2F  20 03  BRA
 * CC31  14 41 10  BSET
 * CC34  39  RTS
 */
