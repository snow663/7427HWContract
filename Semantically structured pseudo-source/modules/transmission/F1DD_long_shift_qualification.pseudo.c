/* BMHM $31 — $F1DD–$F20C.
 * Return carry from the ordered fault, temperature, TPS and speed gates; equality at the three sensor limits qualifies.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state long_shift_qualification_F1DD() {
LF1DD: C=1;
LF1DE: if ((read8(0x001B) & 0x40) == 0x40) goto LF20C;
LF1E2: if ((read8(0x001B) & 0x20) == 0x20) goto LF20C;
LF1E6: B=nzv8(read8(0x00B5));
LF1E8: sub8(B,read8(u16(X+0xC1)));
LF1EA: if (C) goto LF20C;
LF1EC: C=1;
LF1ED: if ((read8(0x0016) & 0x01) == 0x01) goto LF20C;
LF1F1: if ((read8(0x0017) & 0x80) == 0x80) goto LF20C;
LF1F5: B=nzv8(read8(0x00B2));
LF1F7: sub8(B,read8(u16(X+0xC2)));
LF1F9: if (C) goto LF20C;
LF1FB: C=1;
LF1FC: if ((read8(0x0017) & 0x20) == 0x20) goto LF20C;
LF200: if ((read8(0x001C) & 0x04) == 0x04) goto LF20C;
LF204: if ((read8(0x001C) & 0x01) == 0x01) goto LF20C;
LF208: B=nzv8(read8(0x00D7));
LF20A: sub8(B,read8(u16(X+0xC3)));
LF20C: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * F1DD  0D  SEC
 * F1DE  12 1B 40 2A  BRSET
 * F1E2  12 1B 20 26  BRSET
 * F1E6  D6 B5  LDAB
 * F1E8  E1 C1  CMPB
 * F1EA  25 20  BCS
 * F1EC  0D  SEC
 * F1ED  12 16 01 1B  BRSET
 * F1F1  12 17 80 17  BRSET
 * F1F5  D6 B2  LDAB
 * F1F7  E1 C2  CMPB
 * F1F9  25 11  BCS
 * F1FB  0D  SEC
 * F1FC  12 17 20 0C  BRSET
 * F200  12 1C 04 08  BRSET
 * F204  12 1C 01 04  BRSET
 * F208  D6 D7  LDAB
 * F20A  E1 C3  CMPB
 * F20C  39  RTS
 */
