/* BMHM $31 — $E99E–$EA3F.
 * Track the separate brake-clear speed episode. Keep age, observation flags and recovery budget distinct.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_brake_clear_E99E() {
LE99E: if ((read8(0x003B) & 0x04) == 0x04) goto LE9D2;
LE9A2: X=nzv16(0x5B00);
LE9A5: if ((read8(u16(X+0x02)) & 0x01) == 0) goto LE9CC;
LE9A9: if ((read8(0x009C) & 0x01) == 0) goto LE9D5;
LE9AD: write8(0x0094,nzv8(read8(0x0094) & 0x7F));
LE9B0: write8(0x0094,nzv8(read8(0x0094) | 0x40));
LE9B3: if ((read8(0x0018) & 0x01) == 0) goto LE9CC;
LE9B7: A=nzv8(read8(0x0167));
LE9BA: A=inc8(A);
LE9BB: sub8(A,read8(u16(X+0x5D)));
LE9BD: if (C) goto LE9CF;
LE9BF: B=nzv8(read8(0x0024));
LE9C1: sub8(B,read8(u16(X+0x5E)));
LE9C3: if (!C) goto LE9CC;
LE9C5: B=inc8(B);
LE9C6: B=inc8(B);
LE9C7: write8(0x0024,nzv8(B));
LE9C9: write8(0x0018,nzv8(read8(0x0018) & 0xFE));
LE9CC: goto LEA3B;
LE9CF: goto LEA3C;
LE9D2: goto LEA3F;
LE9D5: if ((read8(0x0018) & 0x01) == 0x01) goto LEA3B;
LE9D9: B=nzv8(read8(0x00D7));
LE9DB: sub8(B,read8(u16(X+0x59)));
LE9DD: if (C || Z) goto LE9FD;
LE9DF: if ((read8(0x0094) & 0x40) == 0) goto LE9E7;
LE9E3: A=clear8();
LE9E4: write8(0x0185,nzv8(A));
LE9E7: write8(0x0094,nzv8(read8(0x0094) & 0xBF));
LE9EA: write8(0x0094,nzv8(read8(0x0094) | 0x80));
LE9ED: A=nzv8(read8(0x0185));
LE9F0: A=add8(A,0x01);
LE9F2: if (Z) goto LE9F8;
LE9F4: write8(0x0185,nzv8(A));
LE9F7: A=clear8();
LE9F8: write8(0x0184,nzv8(A));
LE9FB: goto LEA3F;
LE9FD: if ((read8(0x0094) & 0x80) == 0) goto LEA3F;
LEA01: sub8(B,read8(u16(X+0x5A)));
LEA03: if (C || Z) goto LEA14;
LEA05: write8(0x0094,nzv8(read8(0x0094) | 0x40));
LEA08: A=nzv8(read8(0x0184));
LEA0B: A=add8(A,0x01);
LEA0D: if (Z) goto LEA3F;
LEA0F: write8(0x0184,nzv8(A));
LEA12: goto LEA3F;
LEA14: A=nzv8(read8(0x0184));
LEA17: sub8(A,read8(u16(X+0x5B)));
LEA19: if (C || Z) goto LEA22;
LEA1B: A=nzv8(read8(0x0185));
LEA1E: sub8(A,read8(u16(X+0x5C)));
LEA20: if (!C && !Z) goto LEA2A;
LEA22: write8(0x0094,nzv8(read8(0x0094) & 0x7F));
LEA25: write8(0x0094,nzv8(read8(0x0094) | 0x40));
LEA28: goto LEA3F;
LEA2A: write8(0x0094,nzv8(read8(0x0094) & 0x7F));
LEA2D: write8(0x0094,nzv8(read8(0x0094) | 0x40));
LEA30: A=nzv8(read8(0x0167));
LEA33: A=inc8(A);
LEA34: sub8(A,read8(u16(X+0x5D)));
LEA36: if (C) goto LEA3C;
LEA38: write8(0x0018,nzv8(read8(0x0018) | 0x01));
LEA3B: A=clear8();
LEA3C: write8(0x0167,nzv8(A));
LEA3F: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E99E  12 3B 04 30  BRSET
 * E9A2  CE 5B 00  LDX
 * E9A5  1F 02 01 23  BRCLR
 * E9A9  13 9C 01 28  BRCLR
 * E9AD  15 94 80  BCLR
 * E9B0  14 94 40  BSET
 * E9B3  13 18 01 15  BRCLR
 * E9B7  B6 01 67  LDAA
 * E9BA  4C  INCA
 * E9BB  A1 5D  CMPA
 * E9BD  25 10  BCS
 * E9BF  D6 24  LDAB
 * E9C1  E1 5E  CMPB
 * E9C3  24 07  BCC
 * E9C5  5C  INCB
 * E9C6  5C  INCB
 * E9C7  D7 24  STAB
 * E9C9  15 18 01  BCLR
 * E9CC  7E EA 3B  JMP
 * E9CF  7E EA 3C  JMP
 * E9D2  7E EA 3F  JMP
 * E9D5  12 18 01 62  BRSET
 * E9D9  D6 D7  LDAB
 * E9DB  E1 59  CMPB
 * E9DD  23 1E  BLS
 * E9DF  13 94 40 04  BRCLR
 * E9E3  4F  CLRA
 * E9E4  B7 01 85  STAA
 * E9E7  15 94 40  BCLR
 * E9EA  14 94 80  BSET
 * E9ED  B6 01 85  LDAA
 * E9F0  8B 01  ADDA
 * E9F2  27 04  BEQ
 * E9F4  B7 01 85  STAA
 * E9F7  4F  CLRA
 * E9F8  B7 01 84  STAA
 * E9FB  20 42  BRA
 * E9FD  13 94 80 3E  BRCLR
 * EA01  E1 5A  CMPB
 * EA03  23 0F  BLS
 * EA05  14 94 40  BSET
 * EA08  B6 01 84  LDAA
 * EA0B  8B 01  ADDA
 * EA0D  27 30  BEQ
 * EA0F  B7 01 84  STAA
 * EA12  20 2B  BRA
 * EA14  B6 01 84  LDAA
 * EA17  A1 5B  CMPA
 * EA19  23 07  BLS
 * EA1B  B6 01 85  LDAA
 * EA1E  A1 5C  CMPA
 * EA20  22 08  BHI
 * EA22  15 94 80  BCLR
 * EA25  14 94 40  BSET
 * EA28  20 15  BRA
 * EA2A  15 94 80  BCLR
 * EA2D  14 94 40  BSET
 * EA30  B6 01 67  LDAA
 * EA33  4C  INCA
 * EA34  A1 5D  CMPA
 * EA36  25 04  BCS
 * EA38  14 18 01  BSET
 * EA3B  4F  CLRA
 * EA3C  B7 01 67  STAA
 * EA3F  39  RTS
 */
