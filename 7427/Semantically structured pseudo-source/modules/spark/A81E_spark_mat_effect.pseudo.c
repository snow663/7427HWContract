/* BMHM $31 — A81E..A84B;18 rooted starts
 * Admission: scoped_verified.
 * Legacy context: pseudo-source/src/spark/spark_mat_effect.c
 * Finding: Sign selects curve at first sample, then resampled after truncating MUL high byte store083C. Negative branch reloads effect from RAM; positive uses live A via TAB/ABX, not reread. Both wrap command; branch to A84E remains explicit.
 * Open scope: Live bus and alias permutations, joined execution of semantic notation, physical output and independent full semantic review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * ASLA/B sets NZVC; LSRA/B sets N=0, Z, C from old bit0, V=N xor C.
 * NEG sets NZVC. INX sets Z only. ABX/XGDX preserve flags.
 * SBCA subtracts operand and incoming C, sets NZVC. Compare leaves operand unchanged.
 * Not compilable firmware.
 */
machine_state spark_mat_effect_A81E() {
    A=nzv8(read8(0x01C0)); X=nzv16(0x449D); // A81E/A821
    if (!(read8(0x0041)&2)) X=nzv16(0x44AE); // A824/A828
    call_resident(0xF4C1,0xA82E); B=nzv8(read8(0x01FA)); D=u16(A*B); C=bit(D,7); // A82B..A831
    write8(0x083C,nzv8(A)); // A832
    if (read8(0x0041)&2) { // A835
        D=nzv16(read16(0x01FD)); B=sub8(B,read8(0x083C)); A=sub8_with_borrow(A,0,C);
        write16(0x01FD,nzv16(D)); transfer(0xA84E); // A839..A844
    }
    B=nzv8(A); X=nzv16(read16(0x01FD)); X=u16(X+B); write16(0x01FD,nzv16(X)); // A846..A84B
    transfer(0xA84E);
}

/* Exact reviewed PC/byte anchors:
 * A81E  B6 01 C0  LDAA
 * A821  CE 44 9D  LDX
 * A824  12 41 02 03  BRSET
 * A828  CE 44 AE  LDX
 * A82B  BD F4 C1  JSR
 * A82E  F6 01 FA  LDAB
 * A831  3D  MUL
 * A832  B7 08 3C  STAA
 * A835  13 41 02 0D  BRCLR
 * A839  FC 01 FD  LDD
 * A83C  F0 08 3C  SUBB
 * A83F  82 00  SBCA
 * A841  FD 01 FD  STD
 * A844  20 08  BRA
 * A846  16  TAB
 * A847  FE 01 FD  LDX
 * A84A  3A  ABX
 * A84B  FF 01 FD  STX
 */
