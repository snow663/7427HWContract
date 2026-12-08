/* BMHM $31 — CEBB..CED8;14 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/knock_decay.c
 * Finding: Phase bit4 skips decay but transfers to CEDB diagnostic. Rounded decrement uses NEGA, zero maps to FF, adds fresh020C, carry admits result else clears; minimum decrement one.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical device qualification and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * Compare preserves operand. Loads/stores set NZV, preserve C.
 * INC/DEC preserve C; INX changes only Z. MUL updates only C from bit7.
 * NEG sets NZVC, clear sets Z and clears NVC. CLI uses actual admission rule.
 * transfer nonreturning; JSR/RTS use native frame. Not compilable firmware.
 */
machine_state knock_decay_CEBB() {
LCEBB: if (((read8(0x0002) & 0x10))) transfer(0xCEDB);
LCEBF: X=nzv16(0x45A5);
LCEC2: A=nzv8(read8(0x0062));
LCEC4: call_resident(0xF4C1,0xCEC7);
LCEC7: B=nzv8(read8(0x020C));
LCECA: D=u16(A*B); C=bit(D,7);
LCECB: A=add8(A,0x00,C);
LCECD: A=neg8(A);
LCECE: if (!Z) goto LCED2;
LCED0: A=nzv8(0xFF);
LCED2: A=add8(A,read8(0x020C),0);
LCED5: if (C) goto LCED8;
LCED7: A=clear8();
LCED8: write8(0x020C,nzv8(A));
    transfer(0xCEDB);
}

/* Exact reviewed PC/byte anchors:
 * CEBB  12 02 10 1C  BRSET
 * CEBF  CE 45 A5  LDX
 * CEC2  96 62  LDAA
 * CEC4  BD F4 C1  JSR
 * CEC7  F6 02 0C  LDAB
 * CECA  3D  MUL
 * CECB  89 00  ADCA
 * CECD  40  NEGA
 * CECE  26 02  BNE
 * CED0  86 FF  LDAA
 * CED2  BB 02 0C  ADDA
 * CED5  25 01  BCS
 * CED7  4F  CLRA
 * CED8  B7 02 0C  STAA
 */
