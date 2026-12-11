/* BMHM $31 — $D3B0–$D471.
 * Use exact phase admission, saturating ages, signed AFR correction and retained rich-request hysteresis.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state catalyst_estimate_D3B0() {
LD3B0: X=nzv16(0x400F);
LD3B3: if ((read8(X) & 0x10) == 0x10) goto LD3BA;
LD3B7: goto LD471;
LD3BA: A=nzv8(read8(0x0002));
LD3BC: sub8(A,0x05);
LD3BE: if (!Z) goto LD3C4;
LD3C0: if ((read8(0x004F) & 0x80) == 0x80) goto LD3C7;
LD3C4: goto LD471;
LD3C7: A=nzv8(read8(0x01D9));
LD3CA: sub8(A,read8(0x4074));
LD3CD: if (!C && !Z) goto LD3D4;
LD3CF: clear_memory8(0x007E);
LD3D2: goto LD3EC;
LD3D4: A=nzv8(read8(0x0062));
LD3D6: sub8(A,read8(0x4075));
LD3D9: if (!C) goto LD3E2;
LD3DB: A=nzv8(read8(0x007E));
LD3DD: A=inc8(A);
LD3DE: if (Z) goto LD3E2;
LD3E0: write8(0x007E,nzv8(A));
LD3E2: A=nzv8(read8(0x007E));
LD3E4: sub8(A,read8(0x4076));
LD3E7: if (C) goto LD3EC;
LD3E9: goto LD471;
LD3EC: A=nzv8(read8(0x0232));
LD3EF: B=nzv8(A);
LD3F0: X=nzv16(0x4077);
LD3F3: call_resident(0xF4C1,0xD3F6);
LD3F6: write8(0x007C,nzv8(A));
LD3F8: A=nzv8(read8(0x0062));
LD3FA: A=lsr8(A);
LD3FB: X=nzv16(0x408F);
LD3FE: call_resident(0xF4DE,0xD401);
LD401: write8(0x007B,nzv8(A));
LD403: A=nzv8(read8(0x024A));
LD406: sub8(A,0x9B);
LD408: if (C || Z) goto LD40C;
LD40A: A=nzv8(0x9B);
LD40C: A=sub8(A,0x6B);
LD40E: if (!C) goto LD411;
LD410: A=clear8();
LD411: A=asl8(A);
LD412: X=nzv16(0x4088);
LD415: call_resident(0xF4C1,0xD418);
LD418: write8(0x007D,nzv8(A));
LD41A: A=sub8(A,0x80);
LD41C: if (N) goto LD426;
LD41E: A=add8(A,read8(0x007B));
LD420: if (!C) goto LD42B;
LD422: A=nzv8(0xFF);
LD424: goto LD42B;
LD426: A=add8(A,read8(0x007B));
LD428: if (C) goto LD42B;
LD42A: A=clear8();
LD42B: write8(0x007A,nzv8(A));
LD42D: A=nzv8(read8(0x007A));
LD42F: B=nzv8(read8(0x007C));
LD431: X=nzv16(read16(0x0078));
LD433: call_resident(0xF459,0xD436);
LD436: write16(0x0078,nzv16(D));
LD438: if ((read8(0x003E) & 0x80) == 0) goto LD459;
LD43C: B=nzv8(read8(0x0078));
LD43E: sub8(B,read8(0x406D));
LD441: if (C || Z) goto LD454;
LD443: A=nzv8(read8(0x084C));
LD446: A=inc8(A);
LD447: if (!Z) goto LD44A;
LD449: A=dec8(A);
LD44A: write8(0x084C,nzv8(A));
LD44D: sub8(A,read8(0x4073));
LD450: if (!C) goto LD46E;
LD452: goto LD45F;
LD454: sub8(B,read8(0x406E));
LD457: if (!C && !Z) goto LD45F;
LD459: A=clear8();
LD45A: write8(0x084C,nzv8(A));
LD45D: goto LD469;
LD45F: sub8(B,read8(0x406F));
LD462: if (!C && !Z) goto LD46E;
LD464: sub8(B,read8(0x4070));
LD467: if (!C && !Z) goto LD471;
LD469: write8(0x0052,nzv8(read8(0x0052) & 0xBF));
LD46C: goto LD471;
LD46E: write8(0x0052,nzv8(read8(0x0052) | 0x40));
LD471: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D3B0  CE 40 0F  LDX
 * D3B3  1E 00 10 03  BRSET
 * D3B7  7E D4 71  JMP
 * D3BA  96 02  LDAA
 * D3BC  81 05  CMPA
 * D3BE  26 04  BNE
 * D3C0  12 4F 80 03  BRSET
 * D3C4  7E D4 71  JMP
 * D3C7  B6 01 D9  LDAA
 * D3CA  B1 40 74  CMPA
 * D3CD  22 05  BHI
 * D3CF  7F 00 7E  CLR
 * D3D2  20 18  BRA
 * D3D4  96 62  LDAA
 * D3D6  B1 40 75  CMPA
 * D3D9  24 07  BCC
 * D3DB  96 7E  LDAA
 * D3DD  4C  INCA
 * D3DE  27 02  BEQ
 * D3E0  97 7E  STAA
 * D3E2  96 7E  LDAA
 * D3E4  B1 40 76  CMPA
 * D3E7  25 03  BCS
 * D3E9  7E D4 71  JMP
 * D3EC  B6 02 32  LDAA
 * D3EF  16  TAB
 * D3F0  CE 40 77  LDX
 * D3F3  BD F4 C1  JSR
 * D3F6  97 7C  STAA
 * D3F8  96 62  LDAA
 * D3FA  44  LSRA
 * D3FB  CE 40 8F  LDX
 * D3FE  BD F4 DE  JSR
 * D401  97 7B  STAA
 * D403  B6 02 4A  LDAA
 * D406  81 9B  CMPA
 * D408  23 02  BLS
 * D40A  86 9B  LDAA
 * D40C  80 6B  SUBA
 * D40E  24 01  BCC
 * D410  4F  CLRA
 * D411  48  ASLA
 * D412  CE 40 88  LDX
 * D415  BD F4 C1  JSR
 * D418  97 7D  STAA
 * D41A  80 80  SUBA
 * D41C  2B 08  BMI
 * D41E  9B 7B  ADDA
 * D420  24 09  BCC
 * D422  86 FF  LDAA
 * D424  20 05  BRA
 * D426  9B 7B  ADDA
 * D428  25 01  BCS
 * D42A  4F  CLRA
 * D42B  97 7A  STAA
 * D42D  96 7A  LDAA
 * D42F  D6 7C  LDAB
 * D431  DE 78  LDX
 * D433  BD F4 59  JSR
 * D436  DD 78  STD
 * D438  13 3E 80 1D  BRCLR
 * D43C  D6 78  LDAB
 * D43E  F1 40 6D  CMPB
 * D441  23 11  BLS
 * D443  B6 08 4C  LDAA
 * D446  4C  INCA
 * D447  26 01  BNE
 * D449  4A  DECA
 * D44A  B7 08 4C  STAA
 * D44D  B1 40 73  CMPA
 * D450  24 1C  BCC
 * D452  20 0B  BRA
 * D454  F1 40 6E  CMPB
 * D457  22 06  BHI
 * D459  4F  CLRA
 * D45A  B7 08 4C  STAA
 * D45D  20 0A  BRA
 * D45F  F1 40 6F  CMPB
 * D462  22 0A  BHI
 * D464  F1 40 70  CMPB
 * D467  22 08  BHI
 * D469  15 52 40  BCLR
 * D46C  20 03  BRA
 * D46E  14 52 40  BSET
 * D471  39  RTS
 */
