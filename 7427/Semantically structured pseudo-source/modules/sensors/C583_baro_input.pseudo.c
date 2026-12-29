/* BMHM $31 — $C583–$C612.
 * Choose separate ADC BARO or qualify a MAP-derived sample, preserving diagnostic fallback and the handoff to the shared BARO coordinate tail.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state baro_input_C583() {
LC583: X=nzv16(0x5D02);
LC586: if ((read8(X) & 0x04) == 0) goto LC5A6;
LC58A: X=nzv16(0x3000);
LC58D: I=1;
LC58E: A=nzv8(0x05);
LC590: call_resident(0xF275,0xC593);
LC593: A=nzv8(0x01);
LC595: call_resident(0xF25F,0xC598);
LC598: cli_with_admission_rule();
LC599: A=nzv8(read8(u16(X+0x34)));
LC59B: write8(0x02F3,nzv8(A));
LC59E: A=add8(A,0x0B);
LC5A0: if (!C) goto LC609;
LC5A2: A=nzv8(0xFF);
LC5A4: goto LC609;
LC5A6: A=clear8();
LC5A7: if ((read8(0x0044) & 0x10) == 0x10) goto LC5FF;
LC5AB: B=nzv8(read8(0x01C6));
LC5AE: sub8(B,read8(0x02F4));
LC5B1: if (!C && !Z) goto LC5FF;
LC5B3: if ((read8(0x006F) & 0x40) == 0x40) transfer(0xC619);
LC5B7: A=nzv8(read8(0x006F));
LC5B9: A=nzv8(A & 0x0C);
LC5BB: if (Z) goto LC5C2;
LC5BD: sub8(B,read8(0x4E68));
LC5C0: if (C) transfer(0xC619);
LC5C2: A=nzv8(read8(0x0061));
LC5C4: sub8(A,read8(0x4154));
LC5C7: if (!C && !Z) transfer(0xC614);
LC5C9: sub8(A,read8(0x4155));
LC5CC: if (C) transfer(0xC614);
LC5CE: A=nzv8(read8(0x0006));
LC5D0: sub8(A,read8(0x4159));
LC5D3: if (C) transfer(0xC614);
LC5D5: A=nzv8(read8(0x01D9));
LC5D8: sub8(A,read8(0x4156));
LC5DB: if (C || Z) transfer(0xC614);
LC5DD: A=sub8(A,read8(0x01DE));
LC5E0: if (!C) goto LC5E3;
LC5E2: A=neg8(A);
LC5E3: sub8(A,read8(0x4157));
LC5E6: if (!C && !Z) transfer(0xC614);
LC5E8: A=nzv8(read8(0x0062));
LC5EA: B=nzv8(0xAB);
LC5EC: D=u16(A*B); C=bit(D,7);
LC5ED: A=add8(A,0x00,C);
LC5EF: sub8(A,0x80);
LC5F1: if (C || Z) goto LC5F5;
LC5F3: A=nzv8(0x80);
LC5F5: B=nzv8(read8(0x01D9));
LC5F8: B=lsr8(B);
LC5F9: X=nzv16(0x4558);
LC5FC: call_resident(0xF4DE,0xC5FF);
LC5FF: A=add8(A,read8(0x01C6));
LC602: if (!C) goto LC606;
LC604: A=nzv8(0xFF);
LC606: write8(0x02F3,nzv8(A));
LC609: B=nzv8(read8(0x4158));
LC60C: X=nzv16(read16(0x02F4));
LC60F: call_resident(0xF459,0xC612);
LC612: transfer(0xC620);
}

/* Exact reviewed PC/byte anchors:
 * C583  CE 5D 02  LDX
 * C586  1F 00 04 1C  BRCLR
 * C58A  CE 30 00  LDX
 * C58D  0F  SEI
 * C58E  86 05  LDAA
 * C590  BD F2 75  JSR
 * C593  86 01  LDAA
 * C595  BD F2 5F  JSR
 * C598  0E  CLI
 * C599  A6 34  LDAA
 * C59B  B7 02 F3  STAA
 * C59E  8B 0B  ADDA
 * C5A0  24 67  BCC
 * C5A2  86 FF  LDAA
 * C5A4  20 63  BRA
 * C5A6  4F  CLRA
 * C5A7  12 44 10 54  BRSET
 * C5AB  F6 01 C6  LDAB
 * C5AE  F1 02 F4  CMPB
 * C5B1  22 4C  BHI
 * C5B3  12 6F 40 62  BRSET
 * C5B7  96 6F  LDAA
 * C5B9  84 0C  ANDA
 * C5BB  27 05  BEQ
 * C5BD  F1 4E 68  CMPB
 * C5C0  25 57  BCS
 * C5C2  96 61  LDAA
 * C5C4  B1 41 54  CMPA
 * C5C7  22 4B  BHI
 * C5C9  B1 41 55  CMPA
 * C5CC  25 46  BCS
 * C5CE  96 06  LDAA
 * C5D0  B1 41 59  CMPA
 * C5D3  25 3F  BCS
 * C5D5  B6 01 D9  LDAA
 * C5D8  B1 41 56  CMPA
 * C5DB  23 37  BLS
 * C5DD  B0 01 DE  SUBA
 * C5E0  24 01  BCC
 * C5E2  40  NEGA
 * C5E3  B1 41 57  CMPA
 * C5E6  22 2C  BHI
 * C5E8  96 62  LDAA
 * C5EA  C6 AB  LDAB
 * C5EC  3D  MUL
 * C5ED  89 00  ADCA
 * C5EF  81 80  CMPA
 * C5F1  23 02  BLS
 * C5F3  86 80  LDAA
 * C5F5  F6 01 D9  LDAB
 * C5F8  54  LSRB
 * C5F9  CE 45 58  LDX
 * C5FC  BD F4 DE  JSR
 * C5FF  BB 01 C6  ADDA
 * C602  24 02  BCC
 * C604  86 FF  LDAA
 * C606  B7 02 F3  STAA
 * C609  F6 41 58  LDAB
 * C60C  FE 02 F4  LDX
 * C60F  BD F4 59  JSR
 * C612  20 0C  BRA
 */
