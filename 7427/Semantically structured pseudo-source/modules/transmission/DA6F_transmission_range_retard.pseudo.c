/* BMHM $31 — $DA6F–$DAE1.
 * Resolve fault before shift retention. Write the scaled decay before decrementing the timer, then apply the optional floor and clear decay.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_range_retard_DA6F() {
LDA6F: if ((read8(0x0099) & 0x10) == 0x10) goto LDA87;
LDA73: if ((read8(0x00A4) & 0x08) == 0x08) goto LDAE1;
LDA77: if ((read8(0x00A4) & 0x01) == 0x01) goto LDA8A;
LDA7B: if ((read8(0x00A4) & 0x02) == 0x02) goto LDAA3;
LDA7F: if ((read8(0x00A4) & 0x10) == 0x10) goto LDAA8;
LDA83: if ((read8(0x00A4) & 0x04) == 0x04) goto LDADB;
LDA87: A=clear8();
LDA88: goto LDADE;
LDA8A: X=nzv16(0x55F5);
LDA8D: B=nzv8(read8(0x01C0));
LDA90: A=nzv8(read8(0x0061));
LDA92: sub8(A,0x40);
LDA94: if (C || Z) goto LDA9E;
LDA96: A=nzv8(read8(0x0062));
LDA98: A=add8(A,0x10);
LDA9A: if (!C) goto LDA9E;
LDA9C: A=nzv8(0xFF);
LDA9E: call_resident(0xF4DE,0xDAA1);
LDAA1: goto LDADE;
LDAA3: A=nzv8(read8(0x55F3));
LDAA6: goto LDADE;
LDAA8: B=clear8();
LDAA9: A=nzv8(read8(0x70D2));
LDAAC: swap(D,X);
LDAAD: B=clear8();
LDAAE: A=nzv8(read8(0x015E));
LDAB1: fdiv();
LDAB2: swap(D,X);
LDAB3: B=nzv8(read8(0x55F3));
LDAB6: D=u16(A*B); C=bit(D,7);
LDAB7: write8(0x015A,nzv8(A));
LDABA: write8(0x015E,dec8(read8(0x015E)));
LDABD: if ((read8(0x00A4) & 0x04) == 0) goto LDAD1;
LDAC1: A=nzv8(read8(0x015A));
LDAC4: sub8(A,read8(0x55F4));
LDAC7: if (!C && !Z) goto LDAD1;
LDAC9: A=nzv8(read8(0x55F4));
LDACC: write8(0x015A,nzv8(A));
LDACF: goto LDAD6;
LDAD1: A=nzv8(read8(0x015E));
LDAD4: if (!Z) goto LDAE1;
LDAD6: write8(0x00A4,nzv8(read8(0x00A4) & 0xEF));
LDAD9: goto LDAE1;
LDADB: A=nzv8(read8(0x55F4));
LDADE: write8(0x015A,nzv8(A));
LDAE1: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * DA6F  12 99 10 14  BRSET
 * DA73  12 A4 08 6A  BRSET
 * DA77  12 A4 01 0F  BRSET
 * DA7B  12 A4 02 24  BRSET
 * DA7F  12 A4 10 25  BRSET
 * DA83  12 A4 04 54  BRSET
 * DA87  4F  CLRA
 * DA88  20 54  BRA
 * DA8A  CE 55 F5  LDX
 * DA8D  F6 01 C0  LDAB
 * DA90  96 61  LDAA
 * DA92  81 40  CMPA
 * DA94  23 08  BLS
 * DA96  96 62  LDAA
 * DA98  8B 10  ADDA
 * DA9A  24 02  BCC
 * DA9C  86 FF  LDAA
 * DA9E  BD F4 DE  JSR
 * DAA1  20 3B  BRA
 * DAA3  B6 55 F3  LDAA
 * DAA6  20 36  BRA
 * DAA8  5F  CLRB
 * DAA9  B6 70 D2  LDAA
 * DAAC  8F  XGDX
 * DAAD  5F  CLRB
 * DAAE  B6 01 5E  LDAA
 * DAB1  03  FDIV
 * DAB2  8F  XGDX
 * DAB3  F6 55 F3  LDAB
 * DAB6  3D  MUL
 * DAB7  B7 01 5A  STAA
 * DABA  7A 01 5E  DEC
 * DABD  13 A4 04 10  BRCLR
 * DAC1  B6 01 5A  LDAA
 * DAC4  B1 55 F4  CMPA
 * DAC7  22 08  BHI
 * DAC9  B6 55 F4  LDAA
 * DACC  B7 01 5A  STAA
 * DACF  20 05  BRA
 * DAD1  B6 01 5E  LDAA
 * DAD4  26 0B  BNE
 * DAD6  15 A4 10  BCLR
 * DAD9  20 06  BRA
 * DADB  B6 55 F4  LDAA
 * DADE  B7 01 5A  STAA
 * DAE1  39  RTS
 */
