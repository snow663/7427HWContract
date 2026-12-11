/* BMHM $31 — $D8CE–$D8EF.
 * Qualify the range override and use the original byte arithmetic for the pointer displacement.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_threshold_select_D8CE() {
LD8CE: push8(B);
LD8CF: if ((read8(0x0098) & 0x04) == 0x04) goto LD8EC;
LD8D3: A=nzv8(read8(0x00A2));
LD8D5: A=nzv8(A & 0x07);
LD8D7: if (Z) goto LD8EC;
LD8D9: A=lsr8(A);
LD8DA: push8(B);
LD8DB: B=nzv8(0x03);
LD8DD: D=u16(A*B); C=bit(D,7);
LD8DE: A=pull8();
LD8DF: A=add8(A,B);
LD8E0: A=asl8(A);
LD8E1: B=nzv8(A);
LD8E2: X=u16(X+B);
LD8E3: X=nzv16(read16(X));
LD8E5: if (Z) goto LD8EC;
LD8E7: A=nzv8(read8(X));
LD8E9: C=0;
LD8EA: goto LD8EE;
LD8EC: A=clear8();
LD8ED: C=1;
LD8EE: B=pull8();
LD8EF: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D8CE  37  PSHB
 * D8CF  12 98 04 19  BRSET
 * D8D3  96 A2  LDAA
 * D8D5  84 07  ANDA
 * D8D7  27 13  BEQ
 * D8D9  44  LSRA
 * D8DA  37  PSHB
 * D8DB  C6 03  LDAB
 * D8DD  3D  MUL
 * D8DE  32  PULA
 * D8DF  1B  ABA
 * D8E0  48  ASLA
 * D8E1  16  TAB
 * D8E2  3A  ABX
 * D8E3  EE 00  LDX
 * D8E5  27 05  BEQ
 * D8E7  A6 00  LDAA
 * D8E9  0C  CLC
 * D8EA  20 02  BRA
 * D8EC  4F  CLRA
 * D8ED  0D  SEC
 * D8EE  33  PULB
 * D8EF  39  RTS
 */
