/* BMHM $31 — $F927–$F939.
 * Follow stored descriptor links and use the first matching ID. An exhausted search takes the native abort continuation.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state serial_find_F927() {
LF927: X=nzv16(0x51BF);
LF92A: if ((read8(0x0050) & 0x08) == 0) goto LF931;
LF92E: X=nzv16(0xFBD7);
LF931: sub8(A,read8(u16(X+0x02)));
LF933: if (Z) transfer(0xF93B);
LF935: X=nzv16(read16(X));
LF937: if (!Z) goto LF931;
LF939: transfer(0xF9B6);
}

/* Exact reviewed PC/byte anchors:
 * F927  CE 51 BF  LDX
 * F92A  13 50 08 03  BRCLR
 * F92E  CE FB D7  LDX
 * F931  A1 02  CMPA
 * F933  27 06  BEQ
 * F935  EE 00  LDX
 * F937  26 F8  BNE
 * F939  20 7B  BRA
 */
