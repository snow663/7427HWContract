/* BMHM $31 — $C40A–$C482.
 * A nonzero override publishes immediately. Otherwise the shift window runs first and the independently gated range window can scale its result again.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_spark_coolant_C40A() {
LC40A: A=nzv8(read8(0x0119));
LC40D: if (!Z) goto LC47F;
LC40F: if ((read8(0x00A4) & 0x08) == 0) goto LC447;
LC413: B=nzv8(read8(0x00A9));
LC416: sub8(B,read8(0x70B2));
LC419: if (!C) goto LC425;
LC41B: A=nzv8(read8(0x70B7));
LC41E: push8(A);
LC41F: push8(B);
LC420: B=nzv8(read8(0x70B2));
LC423: goto LC434;
LC425: sub8(B,read8(0x70B3));
LC428: if (C || Z) goto LC447;
LC42A: A=nzv8(read8(0x70B7));
LC42D: push8(A);
LC42E: B=nzv8(~B); C=1;
LC42F: push8(B);
LC430: B=nzv8(read8(0x70B3));
LC433: B=nzv8(~B); C=1;
LC434: A=clear8();
LC435: swap(D,X);
LC436: A=clear8();
LC437: B=pull8();
LC438: fdiv();
LC439: swap(D,X);
LC43A: B=pull8();
LC43B: D=u16(A*B); C=bit(D,7);
LC43C: A=add8(A,0x00,C);
LC43E: B=nzv8(read8(0x015A));
LC441: D=u16(A*B); C=bit(D,7);
LC442: A=add8(A,0x00,C);
LC444: write8(0x015A,nzv8(A));
LC447: if ((read8(0x00A4) & 0x17) == 0) goto LC482;
LC44B: B=nzv8(read8(0x00A9));
LC44E: sub8(B,read8(0x70B4));
LC451: if (!C) goto LC45D;
LC453: A=nzv8(read8(0x70B6));
LC456: push8(A);
LC457: push8(B);
LC458: B=nzv8(read8(0x70B4));
LC45B: goto LC46F;
LC45D: B=nzv8(read8(0x00A9));
LC460: sub8(B,read8(0x70B5));
LC463: if (C || Z) goto LC482;
LC465: A=nzv8(read8(0x70B6));
LC468: push8(A);
LC469: B=nzv8(~B); C=1;
LC46A: push8(B);
LC46B: B=nzv8(read8(0x70B5));
LC46E: B=nzv8(~B); C=1;
LC46F: A=clear8();
LC470: swap(D,X);
LC471: A=clear8();
LC472: B=pull8();
LC473: fdiv();
LC474: swap(D,X);
LC475: B=pull8();
LC476: D=u16(A*B); C=bit(D,7);
LC477: A=add8(A,0x00,C);
LC479: B=nzv8(read8(0x015A));
LC47C: D=u16(A*B); C=bit(D,7);
LC47D: A=add8(A,0x00,C);
LC47F: write8(0x015A,nzv8(A));
LC482: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C40A  B6 01 19  LDAA
 * C40D  26 70  BNE
 * C40F  13 A4 08 34  BRCLR
 * C413  F6 00 A9  LDAB
 * C416  F1 70 B2  CMPB
 * C419  24 0A  BCC
 * C41B  B6 70 B7  LDAA
 * C41E  36  PSHA
 * C41F  37  PSHB
 * C420  F6 70 B2  LDAB
 * C423  20 0F  BRA
 * C425  F1 70 B3  CMPB
 * C428  23 1D  BLS
 * C42A  B6 70 B7  LDAA
 * C42D  36  PSHA
 * C42E  53  COMB
 * C42F  37  PSHB
 * C430  F6 70 B3  LDAB
 * C433  53  COMB
 * C434  4F  CLRA
 * C435  8F  XGDX
 * C436  4F  CLRA
 * C437  33  PULB
 * C438  03  FDIV
 * C439  8F  XGDX
 * C43A  33  PULB
 * C43B  3D  MUL
 * C43C  89 00  ADCA
 * C43E  F6 01 5A  LDAB
 * C441  3D  MUL
 * C442  89 00  ADCA
 * C444  B7 01 5A  STAA
 * C447  13 A4 17 37  BRCLR
 * C44B  F6 00 A9  LDAB
 * C44E  F1 70 B4  CMPB
 * C451  24 0A  BCC
 * C453  B6 70 B6  LDAA
 * C456  36  PSHA
 * C457  37  PSHB
 * C458  F6 70 B4  LDAB
 * C45B  20 12  BRA
 * C45D  F6 00 A9  LDAB
 * C460  F1 70 B5  CMPB
 * C463  23 1D  BLS
 * C465  B6 70 B6  LDAA
 * C468  36  PSHA
 * C469  53  COMB
 * C46A  37  PSHB
 * C46B  F6 70 B5  LDAB
 * C46E  53  COMB
 * C46F  4F  CLRA
 * C470  8F  XGDX
 * C471  4F  CLRA
 * C472  33  PULB
 * C473  03  FDIV
 * C474  8F  XGDX
 * C475  33  PULB
 * C476  3D  MUL
 * C477  89 00  ADCA
 * C479  F6 01 5A  LDAB
 * C47C  3D  MUL
 * C47D  89 00  ADCA
 * C47F  B7 01 5A  STAA
 * C482  39  RTS
 */
