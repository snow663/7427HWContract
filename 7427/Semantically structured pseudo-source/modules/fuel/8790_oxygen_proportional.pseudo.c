/* BMHM $31 — $8790–$886C.
 * Preserve the stack-resident P window and the masked idle context update.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_proportional_8790() {
L8790: A=nzv8(read8(0x01D2));
L8793: sub8(A,read8(0x026D));
L8796: if (!C && !Z) goto L87A6;
L8798: A=sub8(A,read8(0x026E));
L879B: if (C) goto L87A0;
L879D: A=clear8();
L879E: goto L87BE;
L87A0: A=neg8(A);
L87A1: write8(0x0046,nzv8(read8(0x0046) & 0xFD));
L87A4: goto L87B0;
L87A6: A=sub8(A,read8(0x026D));
L87A9: B=nzv8(read8(0x4955));
L87AC: D=u16(A*B); C=bit(D,7);
L87AD: write8(0x0046,nzv8(read8(0x0046) | 0x02));
L87B0: if ((read8(0x0050) & 0x80) == 0) goto L87B8;
L87B4: B=nzv8(read8(0x4956));
L87B7: D=u16(A*B); C=bit(D,7);
L87B8: sub8(A,0x60);
L87BA: if (C || Z) goto L87BE;
L87BC: A=nzv8(0x60);
L87BE: write8(0x0280,nzv8(A));
L87C1: A=asl8(A);
L87C2: X=nzv16(0x4D0E);
L87C5: call_resident(0xF4C1,0x87C8);
L87C8: write8(0x027A,nzv8(A));
L87CB: if ((read8(0x0050) & 0x80) == 0) goto L8813;
L87CF: A=nzv8(read8(0x494D));
L87D2: push8(A);
L87D3: X=nzv16(0x494F);
L87D6: Y=nzv16(0x4952);
L87DA: if ((read8(0x003E) & 0x40) == 0x40) goto L87E6;
L87DE: I=1;
L87DF: A=nzv8(read8(0x003F));
L87E1: A=nzv8(A ^ 0x05);
L87E3: write8(0x003F,nzv8(A));
L87E5: cli_with_admission_rule();
L87E6: if ((read8(0x003F) & 0x03) == 0x03) goto L87F8;
L87EA: if ((read8(0x003F) & 0x0C) == 0x0C) goto L87F8;
L87EE: A=nzv8(read8(u16(Y+0x01)));
L87F1: write8(0x0262,nzv8(A));
L87F4: X=inc16_z(X);
L87F5: X=inc16_z(X);
L87F6: goto L8803;
L87F8: A=nzv8(read8(Y));
L87FB: write8(0x0262,nzv8(A));
L87FE: if ((read8(0x003E) & 0x40) == 0x40) goto L8803;
L8802: X=inc16_z(X);
L8803: A=nzv8(read8(X));
L8805: B=nzv8(read8(0x027A));
L8808: D=u16(A*B); C=bit(D,7);
L8809: D=asld(D);
L880A: if (C) goto L880F;
L880C: D=asld(D);
L880D: if (!C) goto L883C;
L880F: A=nzv8(0xFF);
L8811: goto L883C;
L8813: A=nzv8(read8(0x027B));
L8816: X=nzv16(0x4D28);
L8819: call_resident(0xF4C1,0x881C);
L881C: push8(A);
L881D: A=nzv8(read8(0x0062));
L881F: sub8(A,0x90);
L8821: if (C || Z) goto L8825;
L8823: A=nzv8(0x90);
L8825: B=nzv8(read8(0x01C0));
L8828: B=lsr8(B);
L8829: X=nzv16(0x4D31);
L882C: call_resident(0xF4DE,0x882F);
L882F: B=nzv8(read8(0x027A));
L8832: D=u16(A*B); C=bit(D,7);
L8833: D=add16(D,0x0040);
L8836: D=asld(D);
L8837: if (!C) goto L883C;
L8839: D=nzv16(0xFFFF);
L883C: write8(0x027A,nzv8(A));
L883F: A=nzv8(read8(0x0280));
L8842: A=asl8(A);
L8843: X=nzv16(0x4D1B);
L8846: call_resident(0xF4C1,0x8849);
L8849: B=pull8();
L884A: A=add8(A,B);
L884B: if (!C) goto L884F;
L884D: A=nzv8(0xFF);
L884F: push8(A);
L8850: A=nzv8(read8(0x0280));
L8853: A=asl8(A);
L8854: X=nzv16(0x4D85);
L8857: call_resident(0xF4C1,0x885A);
L885A: B=nzv8(read8(0x026B));
L885D: D=u16(A*B); C=bit(D,7);
L885E: if ((read8(0x0050) & 0x80) == 0) goto L8869;
L8862: A=add8(A,read8(0x0262));
L8865: if (!C) goto L8869;
L8867: A=nzv8(0xFF);
L8869: write8(0x026B,nzv8(A));
L886C: write8(0x0281,nzv8(A));
    transfer(0x886F); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 8790  B6 01 D2  LDAA
 * 8793  B1 02 6D  CMPA
 * 8796  22 0E  BHI
 * 8798  B0 02 6E  SUBA
 * 879B  25 03  BCS
 * 879D  4F  CLRA
 * 879E  20 1E  BRA
 * 87A0  40  NEGA
 * 87A1  15 46 02  BCLR
 * 87A4  20 0A  BRA
 * 87A6  B0 02 6D  SUBA
 * 87A9  F6 49 55  LDAB
 * 87AC  3D  MUL
 * 87AD  14 46 02  BSET
 * 87B0  13 50 80 04  BRCLR
 * 87B4  F6 49 56  LDAB
 * 87B7  3D  MUL
 * 87B8  81 60  CMPA
 * 87BA  23 02  BLS
 * 87BC  86 60  LDAA
 * 87BE  B7 02 80  STAA
 * 87C1  48  ASLA
 * 87C2  CE 4D 0E  LDX
 * 87C5  BD F4 C1  JSR
 * 87C8  B7 02 7A  STAA
 * 87CB  13 50 80 44  BRCLR
 * 87CF  B6 49 4D  LDAA
 * 87D2  36  PSHA
 * 87D3  CE 49 4F  LDX
 * 87D6  18 CE 49 52  LDY
 * 87DA  12 3E 40 08  BRSET
 * 87DE  0F  SEI
 * 87DF  96 3F  LDAA
 * 87E1  88 05  EORA
 * 87E3  97 3F  STAA
 * 87E5  0E  CLI
 * 87E6  12 3F 03 0E  BRSET
 * 87EA  12 3F 0C 0A  BRSET
 * 87EE  18 A6 01  LDAA
 * 87F1  B7 02 62  STAA
 * 87F4  08  INX
 * 87F5  08  INX
 * 87F6  20 0B  BRA
 * 87F8  18 A6 00  LDAA
 * 87FB  B7 02 62  STAA
 * 87FE  12 3E 40 01  BRSET
 * 8802  08  INX
 * 8803  A6 00  LDAA
 * 8805  F6 02 7A  LDAB
 * 8808  3D  MUL
 * 8809  05  ASLD
 * 880A  25 03  BCS
 * 880C  05  ASLD
 * 880D  24 2D  BCC
 * 880F  86 FF  LDAA
 * 8811  20 29  BRA
 * 8813  B6 02 7B  LDAA
 * 8816  CE 4D 28  LDX
 * 8819  BD F4 C1  JSR
 * 881C  36  PSHA
 * 881D  96 62  LDAA
 * 881F  81 90  CMPA
 * 8821  23 02  BLS
 * 8823  86 90  LDAA
 * 8825  F6 01 C0  LDAB
 * 8828  54  LSRB
 * 8829  CE 4D 31  LDX
 * 882C  BD F4 DE  JSR
 * 882F  F6 02 7A  LDAB
 * 8832  3D  MUL
 * 8833  C3 00 40  ADDD
 * 8836  05  ASLD
 * 8837  24 03  BCC
 * 8839  CC FF FF  LDD
 * 883C  B7 02 7A  STAA
 * 883F  B6 02 80  LDAA
 * 8842  48  ASLA
 * 8843  CE 4D 1B  LDX
 * 8846  BD F4 C1  JSR
 * 8849  33  PULB
 * 884A  1B  ABA
 * 884B  24 02  BCC
 * 884D  86 FF  LDAA
 * 884F  36  PSHA
 * 8850  B6 02 80  LDAA
 * 8853  48  ASLA
 * 8854  CE 4D 85  LDX
 * 8857  BD F4 C1  JSR
 * 885A  F6 02 6B  LDAB
 * 885D  3D  MUL
 * 885E  13 50 80 07  BRCLR
 * 8862  BB 02 62  ADDA
 * 8865  24 02  BCC
 * 8867  86 FF  LDAA
 * 8869  B7 02 6B  STAA
 * 886C  B7 02 81  STAA
 */
