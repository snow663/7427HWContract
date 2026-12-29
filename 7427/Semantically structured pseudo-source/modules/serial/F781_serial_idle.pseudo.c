/* BMHM $31 — $F781–$F7E9.
 * Protect the idle expiry stores, then update the active duration or inactive cooldown using the exact comparison words.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_idle_F781() {
LF781: I=1;
LF782: if ((read8(0x0042) & 0x03) == 0) goto LF7BA;
LF786: A=nzv8(read8(0x0367));
LF789: A=inc8(A);
LF78A: if (Z) goto LF793;
LF78C: write8(0x0367,nzv8(A));
LF78F: sub8(A,0xC8);
LF791: if (C) goto LF7BA;
LF793: clear_memory8(0x0399);
LF796: clear_memory8(0x038E);
LF799: write8(0x0042,nzv8(read8(0x0042) & 0xFC));
LF79C: write8(0x0045,nzv8(read8(0x0045) & 0x2F));
LF79F: write8(0x003B,nzv8(read8(0x003B) & 0xBC));
LF7A2: D=nzv16(read16(0x3FFC));
LF7A5: call_resident(0xF3ED,0xF7A8);
LF7A8: B=nzv8(B & 0xFB);
LF7AA: write16(0x3FFC,nzv16(D));
LF7AD: A=nzv8(0x26);
LF7AF: write8(0x302D,nzv8(A));
LF7B2: A=clear8();
LF7B3: B=clear8();
LF7B4: write16(0x0362,nzv16(D));
LF7B7: write16(0x0360,nzv16(D));
LF7BA: cli_with_admission_rule();
LF7BB: if ((read8(0x003B) & 0x18) == 0) goto LF7D3;
LF7BF: X=nzv16(read16(0x0368));
LF7C2: X=inc16_z(X);
LF7C3: write16(0x0368,nzv16(X));
LF7C6: sub16(X,read16(0x51BB));
LF7C9: if (C) goto LF7E9;
LF7CB: X=nzv16(0x0001);
LF7CE: write16(0x036A,nzv16(X));
LF7D1: goto LF7E9;
LF7D3: X=nzv16(read16(0x036A));
LF7D6: if (Z) goto LF7E9;
LF7D8: X=inc16_z(X);
LF7D9: write16(0x036A,nzv16(X));
LF7DC: sub16(X,read16(0x51BD));
LF7DF: if (C) goto LF7E9;
LF7E1: A=clear8();
LF7E2: B=clear8();
LF7E3: write16(0x036A,nzv16(D));
LF7E6: write16(0x0368,nzv16(D));
LF7E9: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F781  0F  SEI
 * F782  13 42 03 34  BRCLR
 * F786  B6 03 67  LDAA
 * F789  4C  INCA
 * F78A  27 07  BEQ
 * F78C  B7 03 67  STAA
 * F78F  81 C8  CMPA
 * F791  25 27  BCS
 * F793  7F 03 99  CLR
 * F796  7F 03 8E  CLR
 * F799  15 42 03  BCLR
 * F79C  15 45 D0  BCLR
 * F79F  15 3B 43  BCLR
 * F7A2  FC 3F FC  LDD
 * F7A5  BD F3 ED  JSR
 * F7A8  C4 FB  ANDB
 * F7AA  FD 3F FC  STD
 * F7AD  86 26  LDAA
 * F7AF  B7 30 2D  STAA
 * F7B2  4F  CLRA
 * F7B3  5F  CLRB
 * F7B4  FD 03 62  STD
 * F7B7  FD 03 60  STD
 * F7BA  0E  CLI
 * F7BB  13 3B 18 14  BRCLR
 * F7BF  FE 03 68  LDX
 * F7C2  08  INX
 * F7C3  FF 03 68  STX
 * F7C6  BC 51 BB  CPX
 * F7C9  25 1E  BCS
 * F7CB  CE 00 01  LDX
 * F7CE  FF 03 6A  STX
 * F7D1  20 16  BRA
 * F7D3  FE 03 6A  LDX
 * F7D6  27 11  BEQ
 * F7D8  08  INX
 * F7D9  FF 03 6A  STX
 * F7DC  BC 51 BD  CPX
 * F7DF  25 08  BCS
 * F7E1  4F  CLRA
 * F7E2  5F  CLRB
 * F7E3  FD 03 6A  STD
 * F7E6  FD 03 68  STD
 * F7E9  39  RTS
 */
