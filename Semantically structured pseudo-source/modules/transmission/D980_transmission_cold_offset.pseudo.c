/* BMHM $31 — $D980–$D9B6.
 * Scale signed magnitude including minimum negative, restore the sign, and saturate the mixed-sign sum while restoring X.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_cold_offset_D980() {
LD980: push16(X);
LD981: push8(A);
LD982: test8(A);
LD983: if (!N) goto LD989;
LD985: A=neg8(A);
LD986: B=neg8(B);
LD987: A=sub8_with_borrow(A,0x00,C);
LD989: push8(B);
LD98A: push8(A);
LD98B: X=u16(SP+1);
LD98C: A=nzv8(read8(0x00AB));
LD98E: call_resident(0xF550,0xD991);
LD991: X=pull16();
LD992: X=u16(SP+1);
LD993: test8(read8(X));
LD995: if (!N) goto LD99B;
LD997: A=neg8(A);
LD998: B=neg8(B);
LD999: A=sub8_with_borrow(A,0x00,C);
LD99B: SP=u16(SP+1);
LD99C: push8(A);
LD99D: D=add16(D,read16(u16(X+0x01)));
LD99F: if (C) goto LD9AB;
LD9A1: push8(A);
LD9A2: A=nzv8(A & read8(X));
LD9A4: A=pull8();
LD9A5: if (!N) goto LD9B4;
LD9A7: A=clear8();
LD9A8: B=clear8();
LD9A9: goto LD9B4;
LD9AB: push8(A);
LD9AC: A=nzv8(A | read8(X));
LD9AE: A=pull8();
LD9AF: if (N) goto LD9B4;
LD9B1: D=nzv16(0xFFFF);
LD9B4: SP=u16(SP+1);
LD9B5: X=pull16();
LD9B6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D980  3C  PSHX
 * D981  36  PSHA
 * D982  4D  TSTA
 * D983  2A 04  BPL
 * D985  40  NEGA
 * D986  50  NEGB
 * D987  82 00  SBCA
 * D989  37  PSHB
 * D98A  36  PSHA
 * D98B  30  TSX
 * D98C  96 AB  LDAA
 * D98E  BD F5 50  JSR
 * D991  38  PULX
 * D992  30  TSX
 * D993  6D 00  TST
 * D995  2A 04  BPL
 * D997  40  NEGA
 * D998  50  NEGB
 * D999  82 00  SBCA
 * D99B  31  INS
 * D99C  36  PSHA
 * D99D  E3 01  ADDD
 * D99F  25 0A  BCS
 * D9A1  36  PSHA
 * D9A2  A4 00  ANDA
 * D9A4  32  PULA
 * D9A5  2A 0D  BPL
 * D9A7  4F  CLRA
 * D9A8  5F  CLRB
 * D9A9  20 09  BRA
 * D9AB  36  PSHA
 * D9AC  AA 00  ORAA
 * D9AE  32  PULA
 * D9AF  2B 03  BMI
 * D9B1  CC FF FF  LDD
 * D9B4  31  INS
 * D9B5  38  PULX
 * D9B6  39  RTS
 */
