/* BMHM $31 — $F739–$F767.
 * Consume engine and transmission requests in order, then publish their edge latches only after native return.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state service_clear_F739() {
LF739: if ((read8(0x003B) & 0x02) == 0x02) goto LF748;
LF73D: if ((read8(0x003B) & 0x10) == 0) goto LF754;
LF741: A=nzv8(read8(0x0391));
LF744: nzv8(A & 0x40);
LF746: if (Z) goto LF754;
LF748: if ((read8(0x0045) & 0x80) == 0x80) goto LF757;
LF74C: call_resident(0xF333,0xF74F);
LF74F: write8(0x0045,nzv8(read8(0x0045) | 0x80));
LF752: goto LF757;
LF754: write8(0x0045,nzv8(read8(0x0045) & 0x7F));
LF757: if ((read8(0x003B) & 0x01) == 0) goto LF767;
LF75B: if ((read8(0x0045) & 0x40) == 0x40) transfer(0xF76A);
LF75F: call_resident(0xF380,0xF762);
LF762: write8(0x0045,nzv8(read8(0x0045) | 0x40));
LF765: transfer(0xF76A);
LF767: write8(0x0045,nzv8(read8(0x0045) & 0xBF));
    transfer(0xF76A); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F739  12 3B 02 0B  BRSET
 * F73D  13 3B 10 13  BRCLR
 * F741  B6 03 91  LDAA
 * F744  85 40  BITA
 * F746  27 0C  BEQ
 * F748  12 45 80 0B  BRSET
 * F74C  BD F3 33  JSR
 * F74F  14 45 80  BSET
 * F752  20 03  BRA
 * F754  15 45 80  BCLR
 * F757  13 3B 01 0C  BRCLR
 * F75B  12 45 40 0B  BRSET
 * F75F  BD F3 80  JSR
 * F762  14 45 40  BSET
 * F765  20 03  BRA
 * F767  15 45 40  BCLR
 */
