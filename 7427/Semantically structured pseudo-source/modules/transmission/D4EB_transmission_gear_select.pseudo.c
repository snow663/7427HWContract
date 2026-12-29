/* BMHM $31 — $D4EB–$D5B5.
 * Rebuild diagnostic reactions, record the tried threshold sources, and compute the tentative gear with asymmetric equality and sentinel rules.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_gear_select_D4EB() {
LD4EB: call_resident(0xE684,0xD4EE);
LD4EE: call_resident(0xE6AC,0xD4F1);
LD4F1: call_resident(0xE69C,0xD4F4);
LD4F4: A=clear8();
LD4F5: write8(0x0084,nzv8(A));
LD4F7: B=nzv8(read8(0x00D9));
LD4F9: sub8(B,0x03);
LD4FB: if (!C) goto LD557;
LD4FD: X=nzv16(0xD787);
LD500: call_resident(0xD8F0,0xD503);
LD503: if (Z) goto LD50A;
LD505: write8(0x0084,nzv8(read8(0x0084) | 0x08));
LD508: goto LD53E;
LD50A: X=nzv16(0xD763);
LD50D: call_resident(0xD8CE,0xD510);
LD510: if (C) goto LD517;
LD512: write8(0x0084,nzv8(read8(0x0084) | 0x04));
LD515: goto LD53E;
LD517: if ((read8(0x009C) & 0x10) == 0) goto LD532;
LD51B: Y=nzv16(0xD69F);
LD51F: call_resident(0xD840,0xD522);
LD522: if (C) goto LD532;
LD524: push8(A);
LD525: Y=nzv16(0xD6B7);
LD529: call_resident(0xD8A7,0xD52C);
LD52C: A=pull8();
LD52D: write8(0x0084,nzv8(read8(0x0084) | 0x02));
LD530: goto LD541;
LD532: Y=nzv16(0xD69F);
LD536: call_resident(0xD7E5,0xD539);
LD539: if (C) goto LD557;
LD53B: write8(0x0084,nzv8(read8(0x0084) | 0x01));
LD53E: X=nzv16(0x0000);
LD541: B=nzv8(0x01);
LD543: sub8(A,0xFF);
LD545: if (Z) goto LD557;
LD547: sub8(A,read8(0x00D7));
LD549: if (!C && !Z) goto LD557;
LD54B: if ((read8(0x0099) & 0x20) == 0) goto LD552;
LD54F: X=nzv16(0x0000);
LD552: sub16(X,read16(0x01AC));
LD555: if (C || Z) goto LD5A0;
LD557: A=clear8();
LD558: B=nzv8(read8(0x00D9));
LD55A: B=dec8(B);
LD55B: if (N) goto LD59F;
LD55D: X=nzv16(0xD79B);
LD560: call_resident(0xD8F0,0xD563);
LD563: if (Z) goto LD56A;
LD565: write8(0x0084,nzv8(read8(0x0084) | 0x80));
LD568: goto LD595;
LD56A: X=nzv16(0xD775);
LD56D: call_resident(0xD8CE,0xD570);
LD570: if (C) goto LD577;
LD572: write8(0x0084,nzv8(read8(0x0084) | 0x40));
LD575: goto LD595;
LD577: if ((read8(0x009C) & 0x10) == 0) goto LD589;
LD57B: Y=nzv16(0xD6AB);
LD57F: call_resident(0xD840,0xD582);
LD582: if (C) goto LD589;
LD584: write8(0x0084,nzv8(read8(0x0084) | 0x20));
LD587: goto LD595;
LD589: Y=nzv16(0xD6AB);
LD58D: call_resident(0xD7E5,0xD590);
LD590: if (C) goto LD59F;
LD592: write8(0x0084,nzv8(read8(0x0084) | 0x10));
LD595: B=nzv8(0xFF);
LD597: sub8(A,0x00);
LD599: if (Z) goto LD59F;
LD59B: sub8(A,read8(0x00D7));
LD59D: if (!C && !Z) goto LD5A0;
LD59F: B=clear8();
LD5A0: B=add8(B,read8(0x00D9));
LD5A2: sub8(B,read8(0x00D9));
LD5A4: if (Z) goto LD5A9;
LD5A6: write8(0x0187,nzv8(A));
LD5A9: if ((read8(0x0087) & 0x01) == 0x01) goto LD5B1;
LD5AD: if ((read8(0x0098) & 0x80) == 0) transfer(0xD5B7);
LD5B1: sub8(B,0x02);
LD5B3: if (C || Z) transfer(0xD5B7);
LD5B5: B=nzv8(0x02);
    transfer(0xD5B7); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * D4EB  BD E6 84  JSR
 * D4EE  BD E6 AC  JSR
 * D4F1  BD E6 9C  JSR
 * D4F4  4F  CLRA
 * D4F5  97 84  STAA
 * D4F7  D6 D9  LDAB
 * D4F9  C1 03  CMPB
 * D4FB  24 5A  BCC
 * D4FD  CE D7 87  LDX
 * D500  BD D8 F0  JSR
 * D503  27 05  BEQ
 * D505  14 84 08  BSET
 * D508  20 34  BRA
 * D50A  CE D7 63  LDX
 * D50D  BD D8 CE  JSR
 * D510  25 05  BCS
 * D512  14 84 04  BSET
 * D515  20 27  BRA
 * D517  13 9C 10 17  BRCLR
 * D51B  18 CE D6 9F  LDY
 * D51F  BD D8 40  JSR
 * D522  25 0E  BCS
 * D524  36  PSHA
 * D525  18 CE D6 B7  LDY
 * D529  BD D8 A7  JSR
 * D52C  32  PULA
 * D52D  14 84 02  BSET
 * D530  20 0F  BRA
 * D532  18 CE D6 9F  LDY
 * D536  BD D7 E5  JSR
 * D539  25 1C  BCS
 * D53B  14 84 01  BSET
 * D53E  CE 00 00  LDX
 * D541  C6 01  LDAB
 * D543  81 FF  CMPA
 * D545  27 10  BEQ
 * D547  91 D7  CMPA
 * D549  22 0C  BHI
 * D54B  13 99 20 03  BRCLR
 * D54F  CE 00 00  LDX
 * D552  BC 01 AC  CPX
 * D555  23 49  BLS
 * D557  4F  CLRA
 * D558  D6 D9  LDAB
 * D55A  5A  DECB
 * D55B  2B 42  BMI
 * D55D  CE D7 9B  LDX
 * D560  BD D8 F0  JSR
 * D563  27 05  BEQ
 * D565  14 84 80  BSET
 * D568  20 2B  BRA
 * D56A  CE D7 75  LDX
 * D56D  BD D8 CE  JSR
 * D570  25 05  BCS
 * D572  14 84 40  BSET
 * D575  20 1E  BRA
 * D577  13 9C 10 0E  BRCLR
 * D57B  18 CE D6 AB  LDY
 * D57F  BD D8 40  JSR
 * D582  25 05  BCS
 * D584  14 84 20  BSET
 * D587  20 0C  BRA
 * D589  18 CE D6 AB  LDY
 * D58D  BD D7 E5  JSR
 * D590  25 0D  BCS
 * D592  14 84 10  BSET
 * D595  C6 FF  LDAB
 * D597  81 00  CMPA
 * D599  27 04  BEQ
 * D59B  91 D7  CMPA
 * D59D  22 01  BHI
 * D59F  5F  CLRB
 * D5A0  DB D9  ADDB
 * D5A2  D1 D9  CMPB
 * D5A4  27 03  BEQ
 * D5A6  B7 01 87  STAA
 * D5A9  12 87 01 04  BRSET
 * D5AD  13 98 80 06  BRCLR
 * D5B1  C1 02  CMPB
 * D5B3  23 02  BLS
 * D5B5  C6 02  LDAB
 */
