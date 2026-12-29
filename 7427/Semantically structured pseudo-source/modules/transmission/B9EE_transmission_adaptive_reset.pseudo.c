/* BMHM $31 — $B9EE–$BA31.
 * Consume only the reset request. Replace each of three 17-cell banks with neutral 80 and adjust the checksum one cell at a time.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state transmission_adaptive_reset_B9EE() {
LB9EE: B=nzv8(read8(0x011A));
LB9F1: nzv8(B & 0x40);
LB9F3: if (Z) goto LBA31;
LB9F5: B=nzv8(B & 0xBF);
LB9F7: write8(0x011A,nzv8(B));
LB9FA: B=clear8();
LB9FB: write8(0x014A,nzv8(B));
LB9FE: B=nzv8(read8(0x014A));
LBA01: sub8(B,0x03);
LBA03: if (Z) goto LBA31;
LBA05: X=nzv16(0xBC65);
LBA08: B=asl8(B);
LBA09: X=u16(X+B);
LBA0A: X=nzv16(read16(X));
LBA0C: clear_memory8(0x014B);
LBA0F: A=nzv8(0x80);
LBA11: B=nzv8(read8(0x014B));
LBA14: sub8(B,0x11);
LBA16: if (!C) goto LBA2C;
LBA18: B=nzv8(read8(0x032B));
LBA1B: B=add8(B,read8(X));
LBA1D: B=sub8(B,0x80);
LBA1F: I=1;
LBA20: write8(X,nzv8(A));
LBA22: write8(0x032B,nzv8(B));
LBA25: cli_with_admission_rule();
LBA26: write8(0x014B,inc8(read8(0x014B)));
LBA29: X=inc16_z(X);
LBA2A: goto LBA11;
LBA2C: write8(0x014A,inc8(read8(0x014A)));
LBA2F: goto LB9FE;
LBA31: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * B9EE  F6 01 1A  LDAB
 * B9F1  C5 40  BITB
 * B9F3  27 3C  BEQ
 * B9F5  C4 BF  ANDB
 * B9F7  F7 01 1A  STAB
 * B9FA  5F  CLRB
 * B9FB  F7 01 4A  STAB
 * B9FE  F6 01 4A  LDAB
 * BA01  C1 03  CMPB
 * BA03  27 2C  BEQ
 * BA05  CE BC 65  LDX
 * BA08  58  ASLB
 * BA09  3A  ABX
 * BA0A  EE 00  LDX
 * BA0C  7F 01 4B  CLR
 * BA0F  86 80  LDAA
 * BA11  F6 01 4B  LDAB
 * BA14  C1 11  CMPB
 * BA16  24 14  BCC
 * BA18  F6 03 2B  LDAB
 * BA1B  EB 00  ADDB
 * BA1D  C0 80  SUBB
 * BA1F  0F  SEI
 * BA20  A7 00  STAA
 * BA22  F7 03 2B  STAB
 * BA25  0E  CLI
 * BA26  7C 01 4B  INC
 * BA29  08  INX
 * BA2A  20 E5  BRA
 * BA2C  7C 01 4A  INC
 * BA2F  20 CD  BRA
 * BA31  39  RTS
 */
