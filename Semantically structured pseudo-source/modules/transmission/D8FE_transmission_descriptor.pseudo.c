/* BMHM $31 — $D8FE–$D92D.
 * Preserve the gear-column offset, selected-null and terminating masks, stack restoration and returned carry.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_descriptor_D8FE() {
LD8FE: push8(B);
LD8FF: push8(A);
LD900: A=nzv8(read8(X));
LD902: push8(A);
LD903: A=nzv8(read8(u16(X+0x01)));
LD905: push8(A);
LD906: B=asl8(B);
LD907: X=u16(X+B);
LD908: A=nzv8(0x01);
LD90A: X=inc16_z(X);
LD90B: X=inc16_z(X);
LD90C: B=pull8();
LD90D: push16(X);
LD90E: X=u16(SP+1);
LD90F: nzv8(A & read8(u16(X+0x03)));
LD911: if (!Z) goto LD91E;
LD913: nzv8(A & read8(u16(X+0x02)));
LD915: if (!Z) goto LD925;
LD917: A=asl8(A);
LD918: if (C) goto LD925;
LD91A: X=pull16();
LD91B: X=u16(X+B);
LD91C: goto LD90D;
LD91E: X=pull16();
LD91F: X=nzv16(read16(X));
LD921: if (Z) goto LD926;
LD923: goto LD929;
LD925: X=pull16();
LD926: C=1;
LD927: goto LD92A;
LD929: C=0;
LD92A: SP=u16(SP+1);
LD92B: A=pull8();
LD92C: B=pull8();
LD92D: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * D8FE  37  PSHB
 * D8FF  36  PSHA
 * D900  A6 00  LDAA
 * D902  36  PSHA
 * D903  A6 01  LDAA
 * D905  36  PSHA
 * D906  58  ASLB
 * D907  3A  ABX
 * D908  86 01  LDAA
 * D90A  08  INX
 * D90B  08  INX
 * D90C  33  PULB
 * D90D  3C  PSHX
 * D90E  30  TSX
 * D90F  A5 03  BITA
 * D911  26 0B  BNE
 * D913  A5 02  BITA
 * D915  26 0E  BNE
 * D917  48  ASLA
 * D918  25 0B  BCS
 * D91A  38  PULX
 * D91B  3A  ABX
 * D91C  20 EF  BRA
 * D91E  38  PULX
 * D91F  EE 00  LDX
 * D921  27 03  BEQ
 * D923  20 04  BRA
 * D925  38  PULX
 * D926  0D  SEC
 * D927  20 01  BRA
 * D929  0C  CLC
 * D92A  31  INS
 * D92B  32  PULA
 * D92C  33  PULB
 * D92D  39  RTS
 */
