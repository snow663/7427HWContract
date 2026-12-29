/* BMHM $31 — $BA38–$BA5E.
 * Count a qualified learning event once using the existing classification latch and live coordinate.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_learning_count_BA38() {
LBA38: A=nzv8(read8(0x0093));
LBA3A: A=nzv8(A & 0x60);
LBA3C: sub8(A,0x20);
LBA3E: if (!Z) goto LBA52;
LBA40: X=nzv16(0xBA5F);
LBA43: B=nzv8(read8(0x00D9));
LBA45: B=dec8(B);
LBA46: B=asl8(B);
LBA47: X=u16(X+B);
LBA48: X=nzv16(read16(X));
LBA4A: if (Z) goto LBA52;
LBA4C: B=nzv8(read8(0x0149));
LBA4F: X=u16(X+B);
LBA50: write8(X,inc8(read8(X)));
LBA52: nzv8(A & 0x20);
LBA54: if (Z) goto LBA5B;
LBA56: write8(0x0093,nzv8(read8(0x0093) | 0x40));
LBA59: goto LBA5E;
LBA5B: write8(0x0093,nzv8(read8(0x0093) & 0xBF));
LBA5E: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * BA38  96 93  LDAA
 * BA3A  84 60  ANDA
 * BA3C  81 20  CMPA
 * BA3E  26 12  BNE
 * BA40  CE BA 5F  LDX
 * BA43  D6 D9  LDAB
 * BA45  5A  DECB
 * BA46  58  ASLB
 * BA47  3A  ABX
 * BA48  EE 00  LDX
 * BA4A  27 06  BEQ
 * BA4C  F6 01 49  LDAB
 * BA4F  3A  ABX
 * BA50  6C 00  INC
 * BA52  85 20  BITA
 * BA54  27 05  BEQ
 * BA56  14 93 40  BSET
 * BA59  20 03  BRA
 * BA5B  15 93 40  BCLR
 * BA5E  39  RTS
 */
