/* BMHM $31 — $969E–$9746.
 * Age transition timers, latch RPM error polarity, select a forced deadband or filter the error.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_error_969E() {
L969E: A=nzv8(read8(0x4E90));
L96A1: nzv8(A & 0x02);
L96A3: if (Z) goto L96C2;
L96A5: call_resident(0x9247,0x96A8);
L96A8: if (!C) goto L96BF;
L96AA: write8(0x0036,nzv8(read8(0x0036) | 0x20));
L96AD: A=nzv8(read8(0x4F2E));
L96B0: write8(0x087B,nzv8(A));
L96B3: A=nzv8(read8(0x4F30));
L96B6: write8(0x087C,nzv8(A));
L96B9: A=nzv8(read8(0x4F2F));
L96BC: write8(0x0864,nzv8(A));
L96BF: write8(0x0036,nzv8(read8(0x0036) & 0xDF));
L96C2: A=nzv8(read8(0x087A));
L96C5: if (!Z) goto L96CC;
L96C7: write8(0x0879,nzv8(A));
L96CA: goto L96D0;
L96CC: A=dec8(A);
L96CD: write8(0x087A,nzv8(A));
L96D0: A=nzv8(read8(0x0877));
L96D3: if (Z) goto L96D9;
L96D5: A=dec8(A);
L96D6: write8(0x0877,nzv8(A));
L96D9: A=nzv8(read8(0x0869));
L96DC: if (!Z) goto L96E3;
L96DE: write8(0x0036,nzv8(read8(0x0036) & 0xEF));
L96E1: goto L96E7;
L96E3: A=dec8(A);
L96E4: write8(0x0869,nzv8(A));
L96E7: A=nzv8(read8(0x0884));
L96EA: if (Z) goto L96F0;
L96EC: A=dec8(A);
L96ED: write8(0x0884,nzv8(A));
L96F0: A=nzv8(read8(0x0063));
L96F2: A=sub8(A,read8(0x0857));
L96F5: write8(0x0036,nzv8(read8(0x0036) | 0x80));
L96F8: if (!C) goto L96FE;
L96FA: A=neg8(A);
L96FB: write8(0x0036,nzv8(read8(0x0036) & 0x7F));
L96FE: write8(0x0858,nzv8(A));
L9701: B=clear8();
L9702: test8(read8(0x087A));
L9705: if (Z) goto L970A;
L9707: B=nzv8(read8(0x4F80));
L970A: test8(read8(0x0877));
L970D: if (Z) goto L9717;
L970F: sub8(B,read8(0x4F81));
L9712: if (!C) goto L9717;
L9714: B=nzv8(read8(0x4F81));
L9717: test8(read8(0x087C));
L971A: if (Z) goto L9724;
L971C: sub8(B,read8(0x4F82));
L971F: if (!C) goto L9724;
L9721: B=nzv8(read8(0x4F82));
L9724: push8(B);
L9725: B=nzv8(read8(0x0882));
L9728: sub8(B,read8(0x0885));
L972B: B=pull8();
L972C: if (C || Z) goto L9736;
L972E: sub8(B,read8(0x4F7F));
L9731: if (!C) goto L9736;
L9733: B=nzv8(read8(0x4F7F));
L9736: test8(B);
L9737: if (Z) goto L973D;
L9739: A=nzv8(B);
L973A: B=clear8();
L973B: goto L9746;
L973D: X=nzv16(read16(0x0859));
L9740: B=nzv8(read8(0x4F7E));
L9743: call_resident(0xF459,0x9746);
L9746: write16(0x0859,nzv16(D));
    transfer(0x9749); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 969E  B6 4E 90  LDAA
 * 96A1  85 02  BITA
 * 96A3  27 1D  BEQ
 * 96A5  BD 92 47  JSR
 * 96A8  24 15  BCC
 * 96AA  14 36 20  BSET
 * 96AD  B6 4F 2E  LDAA
 * 96B0  B7 08 7B  STAA
 * 96B3  B6 4F 30  LDAA
 * 96B6  B7 08 7C  STAA
 * 96B9  B6 4F 2F  LDAA
 * 96BC  B7 08 64  STAA
 * 96BF  15 36 20  BCLR
 * 96C2  B6 08 7A  LDAA
 * 96C5  26 05  BNE
 * 96C7  B7 08 79  STAA
 * 96CA  20 04  BRA
 * 96CC  4A  DECA
 * 96CD  B7 08 7A  STAA
 * 96D0  B6 08 77  LDAA
 * 96D3  27 04  BEQ
 * 96D5  4A  DECA
 * 96D6  B7 08 77  STAA
 * 96D9  B6 08 69  LDAA
 * 96DC  26 05  BNE
 * 96DE  15 36 10  BCLR
 * 96E1  20 04  BRA
 * 96E3  4A  DECA
 * 96E4  B7 08 69  STAA
 * 96E7  B6 08 84  LDAA
 * 96EA  27 04  BEQ
 * 96EC  4A  DECA
 * 96ED  B7 08 84  STAA
 * 96F0  96 63  LDAA
 * 96F2  B0 08 57  SUBA
 * 96F5  14 36 80  BSET
 * 96F8  24 04  BCC
 * 96FA  40  NEGA
 * 96FB  15 36 80  BCLR
 * 96FE  B7 08 58  STAA
 * 9701  5F  CLRB
 * 9702  7D 08 7A  TST
 * 9705  27 03  BEQ
 * 9707  F6 4F 80  LDAB
 * 970A  7D 08 77  TST
 * 970D  27 08  BEQ
 * 970F  F1 4F 81  CMPB
 * 9712  24 03  BCC
 * 9714  F6 4F 81  LDAB
 * 9717  7D 08 7C  TST
 * 971A  27 08  BEQ
 * 971C  F1 4F 82  CMPB
 * 971F  24 03  BCC
 * 9721  F6 4F 82  LDAB
 * 9724  37  PSHB
 * 9725  F6 08 82  LDAB
 * 9728  F1 08 85  CMPB
 * 972B  33  PULB
 * 972C  23 08  BLS
 * 972E  F1 4F 7F  CMPB
 * 9731  24 03  BCC
 * 9733  F6 4F 7F  LDAB
 * 9736  5D  TSTB
 * 9737  27 04  BEQ
 * 9739  17  TBA
 * 973A  5F  CLRB
 * 973B  20 09  BRA
 * 973D  FE 08 59  LDX
 * 9740  F6 4F 7E  LDAB
 * 9743  BD F4 59  JSR
 * 9746  FD 08 59  STD
 */
