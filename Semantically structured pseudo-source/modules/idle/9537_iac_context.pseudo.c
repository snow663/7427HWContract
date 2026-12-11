/* BMHM $31 — $9537–$969B.
 * Use live gear and AC conditions, byte-wrapped transition delays and selective retained-cell transfers.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state iac_context_9537() {
L9537: B=nzv8(read8(0x0036));
L9539: push8(B);
L953A: A=nzv8(read8(0x400F));
L953D: nzv8(A & 0x40);
L953F: if (Z) goto L9547;
L9541: if ((read8(0x0041) & 0x20) == 0x20) goto L9571;
L9545: goto L954F;
L9547: if ((read8(0x00A2) & 0x40) == 0x40) goto L9571;
L954B: if ((read8(0x00A2) & 0x10) == 0x10) goto L9571;
L954F: write8(0x0036,nzv8(read8(0x0036) | 0x02));
L9552: nzv8(B & 0x02);
L9554: if (!Z) goto L95A1;
L9556: A=nzv8(read8(0x4F23));
L9559: push8(A);
L955A: A=nzv8(read8(0x4F25));
L955D: B=nzv8(read8(0x4F24));
L9560: swap(D,X);
L9561: A=nzv8(read8(0x0006));
L9563: sub8(A,read8(0x4F29));
L9566: swap(D,X);
L9567: if (!C) goto L9591;
L9569: A=add8(A,read8(0x4F2A));
L956C: B=add8(B,read8(0x4F2B));
L956F: goto L9591;
L9571: write8(0x0036,nzv8(read8(0x0036) & 0xFD));
L9574: nzv8(B & 0x02);
L9576: if (Z) goto L95A1;
L9578: A=nzv8(read8(0x4F26));
L957B: push8(A);
L957C: A=nzv8(read8(0x4F28));
L957F: B=nzv8(read8(0x4F27));
L9582: swap(D,X);
L9583: A=nzv8(read8(0x0006));
L9585: sub8(A,read8(0x4F29));
L9588: swap(D,X);
L9589: if (!C) goto L9591;
L958B: A=add8(A,read8(0x4F2C));
L958E: B=add8(B,read8(0x4F2D));
L9591: write8(0x087A,nzv8(B));
L9594: A=add8(A,B);
L9595: B=pull8();
L9596: write8(0x0879,nzv8(B));
L9599: sub8(A,read8(0x0864));
L959C: if (C || Z) goto L95A1;
L959E: write8(0x0864,nzv8(A));
L95A1: if ((read8(0x0036) & 0x02) == 0x02) goto L95AD;
L95A5: A=nzv8(read8(0x02A0));
L95A8: A=sub8(A,read8(0x029D));
L95AB: goto L95B3;
L95AD: A=nzv8(read8(0x02AA));
L95B0: A=sub8(A,read8(0x02A7));
L95B3: B=pull8();
L95B4: push8(B);
L95B5: if ((read8(0x0052) & 0x20) == 0x20) goto L95E2;
L95B9: write8(0x0036,nzv8(read8(0x0036) & 0xFE));
L95BC: nzv8(B & 0x01);
L95BE: if (Z) goto L962C;
L95C0: test8(read8(0x0877));
L95C3: if (!Z) goto L962C;
L95C5: B=nzv8(read8(0x4F0F));
L95C8: D=u16(A*B); C=bit(D,7);
L95C9: sub8(A,read8(0x4F10));
L95CC: if (!C) goto L95D1;
L95CE: A=nzv8(read8(0x4F10));
L95D1: sub8(A,read8(0x4F11));
L95D4: if (C || Z) goto L95D9;
L95D6: A=nzv8(read8(0x4F11));
L95D9: B=nzv8(read8(0x4F13));
L95DC: push8(B);
L95DD: B=nzv8(read8(0x4F12));
L95E0: goto L961C;
L95E2: write8(0x0036,nzv8(read8(0x0036) | 0x01));
L95E5: nzv8(B & 0x01);
L95E7: if (!Z) goto L962C;
L95E9: B=nzv8(read8(0x4F22));
L95EC: write8(0x0878,nzv8(B));
L95EF: B=nzv8(read8(0x4E8F));
L95F2: nzv8(B & 0x40);
L95F4: if (Z) goto L9601;
L95F6: X=nzv16(0x4F14);
L95F9: A=nzv8(read8(0x022F));
L95FC: call_resident(0xF4A4,0x95FF);
L95FF: goto L9615;
L9601: B=nzv8(read8(0x4F1C));
L9604: D=u16(A*B); C=bit(D,7);
L9605: sub8(A,read8(0x4F1D));
L9608: if (!C) goto L960D;
L960A: A=nzv8(read8(0x4F1D));
L960D: sub8(A,read8(0x4F1E));
L9610: if (C || Z) goto L9615;
L9612: A=nzv8(read8(0x4F1E));
L9615: B=nzv8(read8(0x4F20));
L9618: push8(B);
L9619: B=nzv8(read8(0x4F1F));
L961C: write8(0x0876,nzv8(A));
L961F: write8(0x0877,nzv8(B));
L9622: A=pull8();
L9623: A=add8(A,B);
L9624: sub8(A,read8(0x0864));
L9627: if (C || Z) goto L962C;
L9629: write8(0x0864,nzv8(A));
L962C: A=pull8();
L962D: push8(A);
L962E: A=nzv8(A ^ read8(0x0036));
L9630: A=nzv8(A & 0x03);
L9632: if (!Z) goto L9637;
L9634: A=pull8();
L9635: transfer(0x969E);
L9637: B=nzv8(read8(0x0036));
L9639: nzv8(B & 0x02);
L963B: if (!Z) goto L9659;
L963D: nzv8(B & 0x01);
L963F: if (!Z) goto L964D;
L9641: if ((read8(0x0038) & 0x01) == 0) goto L9673;
L9645: X=nzv16(read16(0x088F));
L9648: write16(0x029D,nzv16(X));
L964B: goto L9673;
L964D: if ((read8(0x0038) & 0x02) == 0) goto L9673;
L9651: X=nzv16(read16(0x0891));
L9654: write16(0x02A0,nzv16(X));
L9657: goto L9673;
L9659: nzv8(B & 0x01);
L965B: if (!Z) goto L9669;
L965D: if ((read8(0x0038) & 0x04) == 0) goto L9673;
L9661: X=nzv16(read16(0x0895));
L9664: write16(0x02A7,nzv16(X));
L9667: goto L9673;
L9669: if ((read8(0x0038) & 0x08) == 0) goto L9673;
L966D: X=nzv16(read16(0x0897));
L9670: write16(0x02AA,nzv16(X));
L9673: B=pull8();
L9674: if ((read8(0x0038) & 0x10) == 0) goto L969B;
L9678: A=nzv8(read8(0x02A5));
L967B: A=nzv8(A | read8(0x02AF));
L967E: if (Z) goto L9698;
L9680: B=nzv8(B ^ read8(0x0036));
L9682: nzv8(B & 0x02);
L9684: if (Z) goto L969B;
L9686: if ((read8(0x0036) & 0x02) == 0x02) goto L9692;
L968A: D=nzv16(read16(0x0893));
L968D: write16(0x02A3,nzv16(D));
L9690: goto L9698;
L9692: D=nzv16(read16(0x0899));
L9695: write16(0x02AD,nzv16(D));
L9698: write8(0x0038,nzv8(read8(0x0038) & 0xEF));
L969B: write8(0x0038,nzv8(read8(0x0038) & 0xF0));
    transfer(0x969E); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 9537  D6 36  LDAB
 * 9539  37  PSHB
 * 953A  B6 40 0F  LDAA
 * 953D  85 40  BITA
 * 953F  27 06  BEQ
 * 9541  12 41 20 2C  BRSET
 * 9545  20 08  BRA
 * 9547  12 A2 40 26  BRSET
 * 954B  12 A2 10 22  BRSET
 * 954F  14 36 02  BSET
 * 9552  C5 02  BITB
 * 9554  26 4B  BNE
 * 9556  B6 4F 23  LDAA
 * 9559  36  PSHA
 * 955A  B6 4F 25  LDAA
 * 955D  F6 4F 24  LDAB
 * 9560  8F  XGDX
 * 9561  96 06  LDAA
 * 9563  B1 4F 29  CMPA
 * 9566  8F  XGDX
 * 9567  24 28  BCC
 * 9569  BB 4F 2A  ADDA
 * 956C  FB 4F 2B  ADDB
 * 956F  20 20  BRA
 * 9571  15 36 02  BCLR
 * 9574  C5 02  BITB
 * 9576  27 29  BEQ
 * 9578  B6 4F 26  LDAA
 * 957B  36  PSHA
 * 957C  B6 4F 28  LDAA
 * 957F  F6 4F 27  LDAB
 * 9582  8F  XGDX
 * 9583  96 06  LDAA
 * 9585  B1 4F 29  CMPA
 * 9588  8F  XGDX
 * 9589  24 06  BCC
 * 958B  BB 4F 2C  ADDA
 * 958E  FB 4F 2D  ADDB
 * 9591  F7 08 7A  STAB
 * 9594  1B  ABA
 * 9595  33  PULB
 * 9596  F7 08 79  STAB
 * 9599  B1 08 64  CMPA
 * 959C  23 03  BLS
 * 959E  B7 08 64  STAA
 * 95A1  12 36 02 08  BRSET
 * 95A5  B6 02 A0  LDAA
 * 95A8  B0 02 9D  SUBA
 * 95AB  20 06  BRA
 * 95AD  B6 02 AA  LDAA
 * 95B0  B0 02 A7  SUBA
 * 95B3  33  PULB
 * 95B4  37  PSHB
 * 95B5  12 52 20 29  BRSET
 * 95B9  15 36 01  BCLR
 * 95BC  C5 01  BITB
 * 95BE  27 6C  BEQ
 * 95C0  7D 08 77  TST
 * 95C3  26 67  BNE
 * 95C5  F6 4F 0F  LDAB
 * 95C8  3D  MUL
 * 95C9  B1 4F 10  CMPA
 * 95CC  24 03  BCC
 * 95CE  B6 4F 10  LDAA
 * 95D1  B1 4F 11  CMPA
 * 95D4  23 03  BLS
 * 95D6  B6 4F 11  LDAA
 * 95D9  F6 4F 13  LDAB
 * 95DC  37  PSHB
 * 95DD  F6 4F 12  LDAB
 * 95E0  20 3A  BRA
 * 95E2  14 36 01  BSET
 * 95E5  C5 01  BITB
 * 95E7  26 43  BNE
 * 95E9  F6 4F 22  LDAB
 * 95EC  F7 08 78  STAB
 * 95EF  F6 4E 8F  LDAB
 * 95F2  C5 40  BITB
 * 95F4  27 0B  BEQ
 * 95F6  CE 4F 14  LDX
 * 95F9  B6 02 2F  LDAA
 * 95FC  BD F4 A4  JSR
 * 95FF  20 14  BRA
 * 9601  F6 4F 1C  LDAB
 * 9604  3D  MUL
 * 9605  B1 4F 1D  CMPA
 * 9608  24 03  BCC
 * 960A  B6 4F 1D  LDAA
 * 960D  B1 4F 1E  CMPA
 * 9610  23 03  BLS
 * 9612  B6 4F 1E  LDAA
 * 9615  F6 4F 20  LDAB
 * 9618  37  PSHB
 * 9619  F6 4F 1F  LDAB
 * 961C  B7 08 76  STAA
 * 961F  F7 08 77  STAB
 * 9622  32  PULA
 * 9623  1B  ABA
 * 9624  B1 08 64  CMPA
 * 9627  23 03  BLS
 * 9629  B7 08 64  STAA
 * 962C  32  PULA
 * 962D  36  PSHA
 * 962E  98 36  EORA
 * 9630  84 03  ANDA
 * 9632  26 03  BNE
 * 9634  32  PULA
 * 9635  20 67  BRA
 * 9637  D6 36  LDAB
 * 9639  C5 02  BITB
 * 963B  26 1C  BNE
 * 963D  C5 01  BITB
 * 963F  26 0C  BNE
 * 9641  13 38 01 2E  BRCLR
 * 9645  FE 08 8F  LDX
 * 9648  FF 02 9D  STX
 * 964B  20 26  BRA
 * 964D  13 38 02 22  BRCLR
 * 9651  FE 08 91  LDX
 * 9654  FF 02 A0  STX
 * 9657  20 1A  BRA
 * 9659  C5 01  BITB
 * 965B  26 0C  BNE
 * 965D  13 38 04 12  BRCLR
 * 9661  FE 08 95  LDX
 * 9664  FF 02 A7  STX
 * 9667  20 0A  BRA
 * 9669  13 38 08 06  BRCLR
 * 966D  FE 08 97  LDX
 * 9670  FF 02 AA  STX
 * 9673  33  PULB
 * 9674  13 38 10 23  BRCLR
 * 9678  B6 02 A5  LDAA
 * 967B  BA 02 AF  ORAA
 * 967E  27 18  BEQ
 * 9680  D8 36  EORB
 * 9682  C5 02  BITB
 * 9684  27 15  BEQ
 * 9686  12 36 02 08  BRSET
 * 968A  FC 08 93  LDD
 * 968D  FD 02 A3  STD
 * 9690  20 06  BRA
 * 9692  FC 08 99  LDD
 * 9695  FD 02 AD  STD
 * 9698  15 38 10  BCLR
 * 969B  15 38 0F  BCLR
 */
