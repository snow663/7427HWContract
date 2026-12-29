/* BMHM $31 — $B835–$B88C.
 * Keep the native carry-based switch overflow repair, signed headrooms, reaction cap, and final service offset and pressure store.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state pressure_finalize_B835() {
LB835: write8(0x008E,nzv8(read8(0x008E) & 0xFD));
LB838: clear_memory8(0x0141);
LB83B: if ((read8(0x009C) & 0x02) == 0) goto LB850;
LB83F: B=nzv8(read8(0x00D9));
LB841: X=nzv16(0x5F21);
LB844: X=u16(X+B);
LB845: A=sub8(A,read8(X));
LB847: if (!V) goto LB84D;
LB849: A=nzv8(0x7F);
LB84B: A=add8(A,0x00,C);
LB84D: if (!N) goto LB850;
LB84F: A=clear8();
LB850: B=nzv8(A);
LB851: A=nzv8(read8(0x5F2C));
LB854: push8(A);
LB855: A=sub8(A,B);
LB856: A=ror8(A);
LB857: A=rol8(A);
LB858: if (!V) goto LB85E;
LB85A: A=nzv8(0x7F);
LB85C: A=add8(A,0x00,C);
LB85E: sub8(A,read8(0x00E0));
LB860: if (N == V) goto LB864;
LB862: write8(0x00E0,nzv8(A));
LB864: A=pull8();
LB865: sub8(B,read8(0x00DF));
LB867: if (N == V) goto LB86B;
LB869: write8(0x00DF,nzv8(B));
LB86B: if ((read8(0x0098) & 0x08) == 0x08) goto LB87E;
LB86F: push8(B);
LB870: push8(A);
LB871: call_resident(0xE664,0xB874);
LB874: A=pull8();
LB875: B=pull8();
LB876: if ((read8(0x0098) & 0x20) == 0x20) goto LB87E;
LB87A: sub8(A,B);
LB87B: if (C || Z) goto LB87E;
LB87D: A=nzv8(B);
LB87E: A=add8(A,read8(0x0112));
LB881: if (!V) goto LB887;
LB883: A=nzv8(0x7F);
LB885: A=add8(A,0x00,C);
LB887: if (!N) goto LB88A;
LB889: A=clear8();
LB88A: write8(0x00E2,nzv8(A));
LB88C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B835  15 8E 02  BCLR
 * B838  7F 01 41  CLR
 * B83B  13 9C 02 11  BRCLR
 * B83F  D6 D9  LDAB
 * B841  CE 5F 21  LDX
 * B844  3A  ABX
 * B845  A0 00  SUBA
 * B847  28 04  BVC
 * B849  86 7F  LDAA
 * B84B  89 00  ADCA
 * B84D  2A 01  BPL
 * B84F  4F  CLRA
 * B850  16  TAB
 * B851  B6 5F 2C  LDAA
 * B854  36  PSHA
 * B855  10  SBA
 * B856  46  RORA
 * B857  49  ROLA
 * B858  28 04  BVC
 * B85A  86 7F  LDAA
 * B85C  89 00  ADCA
 * B85E  91 E0  CMPA
 * B860  2C 02  BGE
 * B862  97 E0  STAA
 * B864  32  PULA
 * B865  D1 DF  CMPB
 * B867  2C 02  BGE
 * B869  D7 DF  STAB
 * B86B  12 98 08 0F  BRSET
 * B86F  37  PSHB
 * B870  36  PSHA
 * B871  BD E6 64  JSR
 * B874  32  PULA
 * B875  33  PULB
 * B876  12 98 20 04  BRSET
 * B87A  11  CBA
 * B87B  23 01  BLS
 * B87D  17  TBA
 * B87E  BB 01 12  ADDA
 * B881  28 04  BVC
 * B883  86 7F  LDAA
 * B885  89 00  ADCA
 * B887  2A 01  BPL
 * B889  4F  CLRA
 * B88A  97 E2  STAA
 * B88C  39  RTS
 */
