/* BMHM $31 — $FB4A–$FBD1.
 * Publish the selected row with its native gaps. Only a cycling row starts the SCI acknowledgement.
 * bsr_resident pushes the literal return PC and transfers to the relative target.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_publish_FB4A() {
LFB4A: A=nzv8(read8(0x3060));
LFB4D: A=nzv8(A & 0x6F);
LFB4F: A=nzv8(A | read8(X));
LFB51: write8(0x3060,nzv8(A));
LFB54: A=nzv8(read8(0x3062));
LFB57: A=nzv8(A & 0xFC);
LFB59: A=nzv8(A | read8(u16(X+0x01)));
LFB5B: write8(0x3062,nzv8(A));
LFB5E: I=1;
LFB5F: D=nzv16(read16(0x3FFC));
LFB62: call_resident(0xFBD6,0xFB65);
LFB65: B=nzv8(B & 0xF7);
LFB67: B=nzv8(B | read8(u16(X+0x02)));
LFB69: write16(0x3FFC,nzv16(D));
LFB6C: call_resident(0xFBD6,0xFB6F);
LFB6F: cli_with_admission_rule();
LFB70: sub16(X,0xFC01);
LFB73: if (!Z) goto LFB98;
LFB75: X=nzv16(0xD000);
LFB78: write16(0x3FD4,nzv16(X));
LFB7B: bsr_resident(0xFBD6,0xFB7D);
LFB7D: write16(0x3FD6,nzv16(X));
LFB80: bsr_resident(0xFBD6,0xFB82);
LFB82: write16(0x3FD8,nzv16(X));
LFB85: bsr_resident(0xFBD6,0xFB87);
LFB87: write16(0x3FDA,nzv16(X));
LFB8A: write16(0x306A,nzv16(X));
LFB8D: write16(0x306C,nzv16(X));
LFB90: write16(0x306E,nzv16(X));
LFB93: write16(0x3068,nzv16(X));
LFB96: transfer(0xFBD4);
LFB98: X=nzv16(0xD399);
LFB9B: write16(0x3FD4,nzv16(X));
LFB9E: bsr_resident(0xFBD6,0xFBA0);
LFBA0: X=nzv16(0xD366);
LFBA3: write16(0x3FD6,nzv16(X));
LFBA6: bsr_resident(0xFBD6,0xFBA8);
LFBA8: X=nzv16(0xD332);
LFBAB: write16(0x3FD8,nzv16(X));
LFBAE: bsr_resident(0xFBD6,0xFBB0);
LFBB0: X=nzv16(0xD2FF);
LFBB3: write16(0x3FDA,nzv16(X));
LFBB6: X=nzv16(0x7FB3);
LFBB9: write16(0x306A,nzv16(X));
LFBBC: X=nzv16(0x7FA6);
LFBBF: write16(0x306C,nzv16(X));
LFBC2: X=nzv16(0x7F66);
LFBC5: write16(0x306E,nzv16(X));
LFBC8: X=nzv16(0x0D73);
LFBCB: write16(0x3068,nzv16(X));
LFBCE: X=nzv16(0xFBE0);
LFBD1: call_resident(0xFA28,0xFBD4);
    transfer(0xFBD4); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * FB4A  B6 30 60  LDAA
 * FB4D  84 6F  ANDA
 * FB4F  AA 00  ORAA
 * FB51  B7 30 60  STAA
 * FB54  B6 30 62  LDAA
 * FB57  84 FC  ANDA
 * FB59  AA 01  ORAA
 * FB5B  B7 30 62  STAA
 * FB5E  0F  SEI
 * FB5F  FC 3F FC  LDD
 * FB62  BD FB D6  JSR
 * FB65  C4 F7  ANDB
 * FB67  EA 02  ORAB
 * FB69  FD 3F FC  STD
 * FB6C  BD FB D6  JSR
 * FB6F  0E  CLI
 * FB70  8C FC 01  CPX
 * FB73  26 23  BNE
 * FB75  CE D0 00  LDX
 * FB78  FF 3F D4  STX
 * FB7B  8D 59  BSR
 * FB7D  FF 3F D6  STX
 * FB80  8D 54  BSR
 * FB82  FF 3F D8  STX
 * FB85  8D 4F  BSR
 * FB87  FF 3F DA  STX
 * FB8A  FF 30 6A  STX
 * FB8D  FF 30 6C  STX
 * FB90  FF 30 6E  STX
 * FB93  FF 30 68  STX
 * FB96  20 3C  BRA
 * FB98  CE D3 99  LDX
 * FB9B  FF 3F D4  STX
 * FB9E  8D 36  BSR
 * FBA0  CE D3 66  LDX
 * FBA3  FF 3F D6  STX
 * FBA6  8D 2E  BSR
 * FBA8  CE D3 32  LDX
 * FBAB  FF 3F D8  STX
 * FBAE  8D 26  BSR
 * FBB0  CE D2 FF  LDX
 * FBB3  FF 3F DA  STX
 * FBB6  CE 7F B3  LDX
 * FBB9  FF 30 6A  STX
 * FBBC  CE 7F A6  LDX
 * FBBF  FF 30 6C  STX
 * FBC2  CE 7F 66  LDX
 * FBC5  FF 30 6E  STX
 * FBC8  CE 0D 73  LDX
 * FBCB  FF 30 68  STX
 * FBCE  CE FB E0  LDX
 * FBD1  BD FA 28  JSR
 */
