/* BMHM $31 — CEDB..CF15;25 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/sensors/knock_sensor.c
 * Finding: Diagnostic option gates external mux0, literal SEI/CLI around ADCTL01 conversion; ADR4 read even on timeout. Inclusive valid bounds clear fault and count; old count strictly above delay latches fault without increment. Out-of-range count increments as byte, can wrap.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state knock_sensor_CEDB() {
LCEDB: A=nzv8(read8(0x5B03));
LCEDE: A=nzv8(A & 0x10);
LCEE0: if (Z) goto LCF15;
LCEE2: X=nzv16(0x3000);
LCEE5: A=nzv8(0x00);
LCEE7: call_resident(0xF275,0xCEEA);
LCEEA: I=1;
LCEEB: A=nzv8(0x01);
LCEED: call_resident(0xF25F,0xCEF0);
LCEF0: cli_with_admission_rule();
LCEF1: A=nzv8(read8(u16(X+0x34)));
LCEF3: (void)sub8(A,read8(0x4E75));
LCEF6: if (!C && !Z) goto LCEFD;
LCEF8: (void)sub8(A,read8(0x4E76));
LCEFB: if (!C) goto LCF0F;
LCEFD: A=nzv8(read8(0x0207));
LCF00: (void)sub8(A,read8(0x4E74));
LCF03: if (!C && !Z) goto LCF0A;
LCF05: write8(0x0207,inc8(read8(0x0207)));
LCF08: goto LCF15;
LCF0A: write8(0x0019,nzv8(read8(0x0019) | 0x10));
LCF0D: goto LCF15;
LCF0F: write8(0x0019,nzv8(read8(0x0019) & ~ 0x10));
LCF12: clear_memory8(0x0207);
LCF15: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * CEDB  B6 5B 03  LDAA
 * CEDE  84 10  ANDA
 * CEE0  27 33  BEQ
 * CEE2  CE 30 00  LDX
 * CEE5  86 00  LDAA
 * CEE7  BD F2 75  JSR
 * CEEA  0F  SEI
 * CEEB  86 01  LDAA
 * CEED  BD F2 5F  JSR
 * CEF0  0E  CLI
 * CEF1  A6 34  LDAA
 * CEF3  B1 4E 75  CMPA
 * CEF6  22 05  BHI
 * CEF8  B1 4E 76  CMPA
 * CEFB  24 12  BCC
 * CEFD  B6 02 07  LDAA
 * CF00  B1 4E 74  CMPA
 * CF03  22 05  BHI
 * CF05  7C 02 07  INC
 * CF08  20 0B  BRA
 * CF0A  14 19 10  BSET
 * CF0D  20 06  BRA
 * CF0F  15 19 10  BCLR
 * CF12  7F 02 07  CLR
 * CF15  39  RTS
 */
