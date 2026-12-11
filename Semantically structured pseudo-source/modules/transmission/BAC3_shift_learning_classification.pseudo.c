/* BMHM $31 — $BAC3–$BB5F.
 * Classify the step, publish E1 before rereading the class, and preserve the special branch around the ordinary reason gate.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state shift_learning_classification_BAC3() {
LBAC3: Y=nzv16(0x68A8);
LBAC7: if ((read8(Y) & 0x02) == 0) goto LBAF9;
LBACC: X=nzv16(0xBC59);
LBACF: B=nzv8(read8(0x00D9));
LBAD1: B=dec8(B);
LBAD2: B=asl8(B);
LBAD3: X=u16(X+B);
LBAD4: X=nzv16(read16(X));
LBAD6: A=nzv8(read8(0x00B2));
LBAD8: call_resident(0xF4C1,0xBADB);
LBADB: X=nzv16(0x019C);
LBADE: B=nzv8(read8(0x00D9));
LBAE0: B=dec8(B);
LBAE1: X=u16(X+B);
LBAE2: B=nzv8(read8(X));
LBAE4: sub8(B,0xFF);
LBAE6: if (Z) goto LBAF9;
LBAE8: sub8(A,B);
LBAE9: if (!C) goto LBAF9;
LBAEB: write8(0x0093,nzv8(read8(0x0093) | 0x10));
LBAEE: X=nzv16(0x699F);
LBAF1: B=nzv8(read8(0x00D9));
LBAF3: B=dec8(B);
LBAF4: X=u16(X+B);
LBAF5: A=nzv8(read8(u16(X+0x0E)));
LBAF7: goto LBB4D;
LBAF9: X=nzv16(0x699F);
LBAFC: B=nzv8(read8(0x00D9));
LBAFE: B=dec8(B);
LBAFF: X=u16(X+B);
LBB00: A=nzv8(read8(0x68A8));
LBB03: nzv8(A & 0x01);
LBB05: if (!Z) goto LBB22;
LBB07: A=nzv8(read8(0x00DA));
LBB09: sub8(A,read8(u16(X+0x08)));
LBB0B: if (C) goto LBB22;
LBB0D: A=nzv8(read8(0x00B5));
LBB0F: sub8(A,read8(0x69A5));
LBB12: if (C || Z) goto LBB22;
LBB14: A=nzv8(read8(0x00B2));
LBB16: sub8(A,read8(0x69A6));
LBB19: if (C || Z) goto LBB22;
LBB1B: write8(0x0093,nzv8(read8(0x0093) | 0x04));
LBB1E: A=nzv8(read8(u16(X+0x0B)));
LBB20: goto LBB4D;
LBB22: A=nzv8(read8(0x00DD));
LBB24: sub8(A,read8(X));
LBB26: if (N == V) goto LBB2F;
LBB28: write8(0x0093,nzv8(read8(0x0093) | 0x08));
LBB2B: A=nzv8(read8(u16(X+0x03)));
LBB2D: goto LBB4D;
LBB2F: write8(0x0093,nzv8(read8(0x0093) | 0x20));
LBB32: X=nzv16(0xBC3B);
LBB35: B=nzv8(read8(0x00D9));
LBB37: B=dec8(B);
LBB38: B=asl8(B);
LBB39: X=u16(X+B);
LBB3A: X=nzv16(read16(X));
LBB3C: A=nzv8(read8(0x00DD));
LBB3E: A=add8(A,0x08);
LBB40: if (N == V) goto LBB43;
LBB42: A=clear8();
LBB43: sub8(A,0x10);
LBB45: if (C || Z) goto LBB49;
LBB47: A=nzv8(0x10);
LBB49: B=nzv8(A);
LBB4A: X=u16(X+B);
LBB4B: A=nzv8(read8(X));
LBB4D: write8(0x00E1,nzv8(A));
LBB4F: if ((read8(0x0093) & 0x04) == 0x04) transfer(0xBB62);
LBB53: if ((read8(0x0093) & 0x38) == 0) goto LBB5F;
LBB57: A=nzv8(read8(0x0091));
LBB59: A=nzv8(A | read8(0x0090));
LBB5B: A=nzv8(A | read8(0x0092));
LBB5D: if (Z) transfer(0xBB62);
LBB5F: transfer(0xBC3A);
}

/* Exact reviewed PC/byte anchors:
 * BAC3  18 CE 68 A8  LDY
 * BAC7  18 1F 00 02 2D  BRCLR
 * BACC  CE BC 59  LDX
 * BACF  D6 D9  LDAB
 * BAD1  5A  DECB
 * BAD2  58  ASLB
 * BAD3  3A  ABX
 * BAD4  EE 00  LDX
 * BAD6  96 B2  LDAA
 * BAD8  BD F4 C1  JSR
 * BADB  CE 01 9C  LDX
 * BADE  D6 D9  LDAB
 * BAE0  5A  DECB
 * BAE1  3A  ABX
 * BAE2  E6 00  LDAB
 * BAE4  C1 FF  CMPB
 * BAE6  27 11  BEQ
 * BAE8  11  CBA
 * BAE9  24 0E  BCC
 * BAEB  14 93 10  BSET
 * BAEE  CE 69 9F  LDX
 * BAF1  D6 D9  LDAB
 * BAF3  5A  DECB
 * BAF4  3A  ABX
 * BAF5  A6 0E  LDAA
 * BAF7  20 54  BRA
 * BAF9  CE 69 9F  LDX
 * BAFC  D6 D9  LDAB
 * BAFE  5A  DECB
 * BAFF  3A  ABX
 * BB00  B6 68 A8  LDAA
 * BB03  85 01  BITA
 * BB05  26 1B  BNE
 * BB07  96 DA  LDAA
 * BB09  A1 08  CMPA
 * BB0B  25 15  BCS
 * BB0D  96 B5  LDAA
 * BB0F  B1 69 A5  CMPA
 * BB12  23 0E  BLS
 * BB14  96 B2  LDAA
 * BB16  B1 69 A6  CMPA
 * BB19  23 07  BLS
 * BB1B  14 93 04  BSET
 * BB1E  A6 0B  LDAA
 * BB20  20 2B  BRA
 * BB22  96 DD  LDAA
 * BB24  A1 00  CMPA
 * BB26  2C 07  BGE
 * BB28  14 93 08  BSET
 * BB2B  A6 03  LDAA
 * BB2D  20 1E  BRA
 * BB2F  14 93 20  BSET
 * BB32  CE BC 3B  LDX
 * BB35  D6 D9  LDAB
 * BB37  5A  DECB
 * BB38  58  ASLB
 * BB39  3A  ABX
 * BB3A  EE 00  LDX
 * BB3C  96 DD  LDAA
 * BB3E  8B 08  ADDA
 * BB40  2C 01  BGE
 * BB42  4F  CLRA
 * BB43  81 10  CMPA
 * BB45  23 02  BLS
 * BB47  86 10  LDAA
 * BB49  16  TAB
 * BB4A  3A  ABX
 * BB4B  A6 00  LDAA
 * BB4D  97 E1  STAA
 * BB4F  12 93 04 0F  BRSET
 * BB53  13 93 38 08  BRCLR
 * BB57  96 91  LDAA
 * BB59  9A 90  ORAA
 * BB5B  9A 92  ORAA
 * BB5D  27 03  BEQ
 * BB5F  7E BC 3A  JMP
 */
