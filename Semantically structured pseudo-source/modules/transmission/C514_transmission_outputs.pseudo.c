/* BMHM $31. Build the shared gear/current-enable shadow before sampling
 * the electronic TCC option. The raw byte index can reach B319..B418.
 * ABX and bit-test branches preserve CCR. sub16 compares without changing D.
 */
machine_state transmission_outputs_C514() {
LC514: B = nzv8(read8(0x00D9));
LC516: X = nzv16(0xB319);
LC519: X = u16(X + B);
LC51A: A = nzv8(read8(X));
LC51C: B = nzv8(read8(0x004C));
LC51F: B = nzv8(B & 0xFC);
LC521: A = add8(A, B, 0);
LC522: write8(0x004C, nzv8(A));

    /* Service selection bypasses the five normal inhibit reads. */
LC525: X = nzv16(0x0399);
LC528: if (!(read8(X+1) & 0x40)) goto LC532;
LC52C: if (read8(X+2) & 0x40) goto LC546;
LC530: goto LC54B;
LC532: if (read8(0x0099) & 0x08) goto LC54B;
LC536: if (read8(0x001C) & 0x02) goto LC54B;
LC53A: if (read8(0x001D) & 0x80) goto LC54B;
LC53E: if (read8(0x0086) & 0x01) goto LC54B;
LC542: if (read8(0x008E) & 0x80) goto LC54B;
LC546: write8(0x004C, nzv8(read8(0x004C) | 0x20));
LC549: goto LC54E;
LC54B: write8(0x004C, nzv8(read8(0x004C) & 0xDF));

    /* Compare the full sampled word, then publish only its high byte. */
LC54E: X = nzv16(0x400F);
LC551: if (read8(X) & 0x40) goto LC56E;
LC555: write8(0x008B, nzv8(read8(0x008B) & 0xFE));
LC558: D = nzv16(read16(0x0126));
LC55B: (void)sub16(D, read16(0x012B));
LC55F: if (C || Z) goto LC568;
LC561: if (!(read8(0x008A) & 0x04)) goto LC568;
LC565: write8(0x008B, nzv8(read8(0x008B) | 0x01));
LC568: B = nzv8(A);
LC569: A = nzv8(0x7F);
LC56B: write16(0x306A, nzv16(D));
LC56E: PC = pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * C514  D6 D9  LDAB
 * C516  CE B3 19  LDX
 * C519  3A  ABX
 * C51A  A6 00  LDAA
 * C51C  F6 00 4C  LDAB
 * C51F  C4 FC  ANDB
 * C521  1B  ABA
 * C522  B7 00 4C  STAA
 * C525  CE 03 99  LDX
 * C528  1F 01 40 06  BRCLR
 * C52C  1E 02 40 16  BRSET
 * C530  20 19  BRA
 * C532  12 99 08 15  BRSET
 * C536  12 1C 02 11  BRSET
 * C53A  12 1D 80 0D  BRSET
 * C53E  12 86 01 09  BRSET
 * C542  12 8E 80 05  BRSET
 * C546  14 4C 20  BSET
 * C549  20 03  BRA
 * C54B  15 4C 20  BCLR
 * C54E  CE 40 0F  LDX
 * C551  1E 00 40 19  BRSET
 * C555  15 8B 01  BCLR
 * C558  FC 01 26  LDD
 * C55B  1A B3 01 2B  CPD
 * C55F  23 07  BLS
 * C561  13 8A 04 03  BRCLR
 * C565  14 8B 01  BSET
 * C568  16  TAB
 * C569  86 7F  LDAA
 * C56B  FD 30 6A  STD
 * C56E  39  RTS
 */
