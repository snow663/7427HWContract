/* BMHM $31 — $E905–$E99D.
 * Track the low-speed brake-set episode, gate the retained age writes, and preserve the recovery path.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state diagnostic_brake_set_E905() {
LE905: if ((read8(0x003B) & 0x04) == 0x04) goto LE936;
LE909: X=nzv16(0x5B00);
LE90C: if ((read8(u16(X+0x02)) & 0x02) == 0) goto LE930;
LE910: if ((read8(0x009C) & 0x01) == 0x01) goto LE939;
LE914: write8(0x0094,nzv8(read8(0x0094) & 0xCF));
LE917: if ((read8(0x0018) & 0x02) == 0) goto LE930;
LE91B: A=nzv8(read8(0x0166));
LE91E: A=inc8(A);
LE91F: sub8(A,read8(u16(X+0x57)));
LE921: if (C) goto LE933;
LE923: B=nzv8(read8(0x0023));
LE925: sub8(B,read8(u16(X+0x58)));
LE927: if (!C) goto LE930;
LE929: B=inc8(B);
LE92A: B=inc8(B);
LE92B: write8(0x0023,nzv8(B));
LE92D: write8(0x0018,nzv8(read8(0x0018) & 0xFD));
LE930: goto LE999;
LE933: goto LE99A;
LE936: goto LE99D;
LE939: if ((read8(0x0018) & 0x02) == 0x02) goto LE999;
LE93D: B=nzv8(read8(0x00D7));
LE93F: sub8(B,read8(u16(X+0x53)));
LE941: if (!C && !Z) goto LE94F;
LE943: write8(0x0094,nzv8(read8(0x0094) | 0x10));
LE946: write8(0x0094,nzv8(read8(0x0094) & 0xDF));
LE949: A=clear8();
LE94A: write8(0x0182,nzv8(A));
LE94D: goto LE99D;
LE94F: if ((read8(0x0094) & 0x10) == 0) goto LE99D;
LE953: sub8(B,read8(u16(X+0x54)));
LE955: if (!C) goto LE96B;
LE957: if ((read8(0x0094) & 0x20) == 0x20) goto LE97F;
LE95B: A=nzv8(read8(0x0182));
LE95E: A=add8(A,0x01);
LE960: if (Z) goto LE966;
LE962: write8(0x0182,nzv8(A));
LE965: A=clear8();
LE966: write8(0x0183,nzv8(A));
LE969: goto LE99D;
LE96B: write8(0x0094,nzv8(read8(0x0094) | 0x20));
LE96E: A=nzv8(read8(0x0183));
LE971: A=add8(A,0x01);
LE973: if (Z) goto LE978;
LE975: write8(0x0183,nzv8(A));
LE978: A=nzv8(read8(0x0182));
LE97B: sub8(A,read8(u16(X+0x55)));
LE97D: if (!C && !Z) goto LE984;
LE97F: write8(0x0094,nzv8(read8(0x0094) & 0xCF));
LE982: goto LE99D;
LE984: A=nzv8(read8(0x0183));
LE987: sub8(A,read8(u16(X+0x56)));
LE989: if (C || Z) goto LE99D;
LE98B: write8(0x0094,nzv8(read8(0x0094) & 0xCF));
LE98E: A=nzv8(read8(0x0166));
LE991: A=inc8(A);
LE992: sub8(A,read8(u16(X+0x57)));
LE994: if (C) goto LE99A;
LE996: write8(0x0018,nzv8(read8(0x0018) | 0x02));
LE999: A=clear8();
LE99A: write8(0x0166,nzv8(A));
LE99D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * E905  12 3B 04 2D  BRSET
 * E909  CE 5B 00  LDX
 * E90C  1F 02 02 20  BRCLR
 * E910  12 9C 01 25  BRSET
 * E914  15 94 30  BCLR
 * E917  13 18 02 15  BRCLR
 * E91B  B6 01 66  LDAA
 * E91E  4C  INCA
 * E91F  A1 57  CMPA
 * E921  25 10  BCS
 * E923  D6 23  LDAB
 * E925  E1 58  CMPB
 * E927  24 07  BCC
 * E929  5C  INCB
 * E92A  5C  INCB
 * E92B  D7 23  STAB
 * E92D  15 18 02  BCLR
 * E930  7E E9 99  JMP
 * E933  7E E9 9A  JMP
 * E936  7E E9 9D  JMP
 * E939  12 18 02 5C  BRSET
 * E93D  D6 D7  LDAB
 * E93F  E1 53  CMPB
 * E941  22 0C  BHI
 * E943  14 94 10  BSET
 * E946  15 94 20  BCLR
 * E949  4F  CLRA
 * E94A  B7 01 82  STAA
 * E94D  20 4E  BRA
 * E94F  13 94 10 4A  BRCLR
 * E953  E1 54  CMPB
 * E955  24 14  BCC
 * E957  12 94 20 24  BRSET
 * E95B  B6 01 82  LDAA
 * E95E  8B 01  ADDA
 * E960  27 04  BEQ
 * E962  B7 01 82  STAA
 * E965  4F  CLRA
 * E966  B7 01 83  STAA
 * E969  20 32  BRA
 * E96B  14 94 20  BSET
 * E96E  B6 01 83  LDAA
 * E971  8B 01  ADDA
 * E973  27 03  BEQ
 * E975  B7 01 83  STAA
 * E978  B6 01 82  LDAA
 * E97B  A1 55  CMPA
 * E97D  22 05  BHI
 * E97F  15 94 30  BCLR
 * E982  20 19  BRA
 * E984  B6 01 83  LDAA
 * E987  A1 56  CMPA
 * E989  23 12  BLS
 * E98B  15 94 30  BCLR
 * E98E  B6 01 66  LDAA
 * E991  4C  INCA
 * E992  A1 57  CMPA
 * E994  25 04  BCS
 * E996  14 18 02  BSET
 * E999  4F  CLRA
 * E99A  B7 01 66  STAA
 * E99D  39  RTS
 */
