/* BMHM $31 — $F64E–$F674.
 * Publish $0130 first. Sample and assemble the independent $0131 inputs after that store.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state service_status_F64E() {
LF64E: A=nzv8(read8(0x008C));
LF650: A=nzv8(A & 0xD9);
LF652: B=nzv8(read8(0x008D));
LF654: B=nzv8(B & 0x02);
LF656: A=add8(A,B);
LF657: B=nzv8(read8(0x0089));
LF659: B=nzv8(B & 0x20);
LF65B: A=add8(A,B);
LF65C: write8(0x0130,nzv8(A));
LF65F: A=nzv8(read8(0x0093));
LF661: A=nzv8(A & 0x49);
LF663: B=nzv8(read8(0x0090));
LF665: B=nzv8(B & 0x84);
LF667: A=add8(A,B);
LF668: B=nzv8(read8(0x0091));
LF66A: B=nzv8(B & 0x04);
LF66C: B=asl8(B);
LF66D: B=asl8(B);
LF66E: A=add8(A,B);
LF66F: B=nzv8(read8(0x0092));
LF671: B=nzv8(B & 0x02);
LF673: A=add8(A,B);
LF674: write8(0x0131,nzv8(A));
    transfer(0xF677); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F64E  96 8C  LDAA
 * F650  84 D9  ANDA
 * F652  D6 8D  LDAB
 * F654  C4 02  ANDB
 * F656  1B  ABA
 * F657  D6 89  LDAB
 * F659  C4 20  ANDB
 * F65B  1B  ABA
 * F65C  B7 01 30  STAA
 * F65F  96 93  LDAA
 * F661  84 49  ANDA
 * F663  D6 90  LDAB
 * F665  C4 84  ANDB
 * F667  1B  ABA
 * F668  D6 91  LDAB
 * F66A  C4 04  ANDB
 * F66C  58  ASLB
 * F66D  58  ASLB
 * F66E  1B  ABA
 * F66F  D6 92  LDAB
 * F671  C4 02  ANDB
 * F673  1B  ABA
 * F674  B7 01 31  STAA
 */
