/* BMHM $31 — $C103–$C17D.
 * Preserve the upper-limit shortcut, timer updates, live F6 participation in the candidate and restoration of F2.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state tcc_apply_converged_C103() {
LC103: if ((read8(0x0083) & 0x03) == 0) goto LC117;
LC107: if ((read8(0x00A2) & 0x04) == 0) goto LC111;
LC10B: B=nzv8(read8(0x00D9));
LC10D: sub8(B,0x03);
LC10F: if (Z) goto LC117;
LC111: D=nzv16(read16(0x0129));
LC114: transfer(0xC26D);
LC117: X=nzv16(0x6E3B);
LC11A: Y=nzv16(0x010F);
LC11E: call_resident(0xC271,0xC121);
LC121: B=nzv8(read8(0x00EA));
LC123: if (Z) goto LC128;
LC125: B=dec8(B);
LC126: goto LC138;
LC128: B=nzv8(read8(u16(X+0x11)));
LC12A: if (Z) goto LC138;
LC12C: A=nzv8(read8(0x00E9));
LC12E: A=add8(A,read8(u16(X+0x12)));
LC130: if (!V) goto LC136;
LC132: A=nzv8(0x7F);
LC134: A=add8(A,0x00,C);
LC136: write8(0x00E9,nzv8(A));
LC138: write8(0x00EA,nzv8(B));
LC13A: Y=nzv16(read16(0x00ED));
LC13D: B=nzv8(read8(0x00F5));
LC13F: if (Z) goto LC144;
LC141: B=dec8(B);
LC142: goto LC157;
LC144: sub16(Y,read16(u16(X+0x13)));
LC147: if (C || Z) goto LC159;
LC149: A=nzv8(read8(0x00E9));
LC14B: A=add8(A,read8(u16(X+0x15)));
LC14D: if (!V) goto LC153;
LC14F: A=nzv8(0x7F);
LC151: A=add8(A,0x00,C);
LC153: write8(0x00E9,nzv8(A));
LC155: B=nzv8(read8(u16(X+0x16)));
LC157: write8(0x00F5,nzv8(B));
LC159: B=nzv8(read8(0x00F6));
LC15B: B=inc8(B);
LC15C: sub16(Y,read16(u16(X+0x17)));
LC15F: if (!C) goto LC162;
LC161: B=clear8();
LC162: write8(0x00F6,nzv8(B));
LC164: A=nzv8(read8(0x00F1));
LC166: D=lsrd(D);
LC167: A=sub8(A,0x80);
LC169: A=add8(A,read8(0x00E9));
LC16B: if (!V) goto LC171;
LC16D: A=nzv8(0x7F);
LC16F: A=add8(A,0x00,C);
LC171: A=add8(A,0x80);
LC173: D=asld(D);
LC174: B=nzv8(read8(0x00F2));
LC176: if (!C) goto LC17B;
LC178: D=nzv16(0xFFFF);
LC17B: write16(0x00F3,nzv16(D));
LC17D: transfer(0xC23F);
}

/* Exact reviewed PC/byte anchors:
 * C103  13 83 03 10  BRCLR
 * C107  13 A2 04 06  BRCLR
 * C10B  D6 D9  LDAB
 * C10D  C1 03  CMPB
 * C10F  27 06  BEQ
 * C111  FC 01 29  LDD
 * C114  7E C2 6D  JMP
 * C117  CE 6E 3B  LDX
 * C11A  18 CE 01 0F  LDY
 * C11E  BD C2 71  JSR
 * C121  D6 EA  LDAB
 * C123  27 03  BEQ
 * C125  5A  DECB
 * C126  20 10  BRA
 * C128  E6 11  LDAB
 * C12A  27 0C  BEQ
 * C12C  96 E9  LDAA
 * C12E  AB 12  ADDA
 * C130  28 04  BVC
 * C132  86 7F  LDAA
 * C134  89 00  ADCA
 * C136  97 E9  STAA
 * C138  D7 EA  STAB
 * C13A  18 DE ED  LDY
 * C13D  D6 F5  LDAB
 * C13F  27 03  BEQ
 * C141  5A  DECB
 * C142  20 13  BRA
 * C144  1A AC 13  CPY
 * C147  23 10  BLS
 * C149  96 E9  LDAA
 * C14B  AB 15  ADDA
 * C14D  28 04  BVC
 * C14F  86 7F  LDAA
 * C151  89 00  ADCA
 * C153  97 E9  STAA
 * C155  E6 16  LDAB
 * C157  D7 F5  STAB
 * C159  D6 F6  LDAB
 * C15B  5C  INCB
 * C15C  1A AC 17  CPY
 * C15F  24 01  BCC
 * C161  5F  CLRB
 * C162  D7 F6  STAB
 * C164  96 F1  LDAA
 * C166  04  LSRD
 * C167  80 80  SUBA
 * C169  9B E9  ADDA
 * C16B  28 04  BVC
 * C16D  86 7F  LDAA
 * C16F  89 00  ADCA
 * C171  8B 80  ADDA
 * C173  05  ASLD
 * C174  D6 F2  LDAB
 * C176  24 03  BCC
 * C178  CC FF FF  LDD
 * C17B  DD F3  STD
 * C17D  7E C2 3F  JMP
 */
