/* BMHM $31 — F25F..F274;9 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/drivers/adc_convert.c
 * Finding: Existing twelve-poll timeout logic is correct for X=3000. Literal 001A.1 is cleared first; ADCTL start is absolute 3030 while status poll is X+30. Timeout sets 003A.0 and 001A.1 but returns normally. No abort or fresh-result guarantee; B contains remaining poll count.
 * Open scope: physical ADC completion timing and device read side effects; interrupt interleavings
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md and acquisition_operations.md.
 * Not a compilable firmware translation.
 */
machine_state adc_convert_F25F()
{
    write8(0x001A,nzv8(read8(0x001A)&0xFD)); // F25F
    write8(0x3030,nzv8(A)); // F262, absolute start
    B=nzv8(0x0C); // F265
    do {
        if ((read8(X+0x30)&0x80)!=0) goto done; // F267
        B=dec8(B); // F26B
    } while (!Z); // F26C
    write8(0x003A,nzv8(read8(0x003A)|1)); // F26E
    write8(0x001A,nzv8(read8(0x001A)|2)); // F271
done:
    PC=pull16(); transfer(PC); // F274
}

/* Exact reviewed PC/byte anchors:
 * F25F  15 1A 02  BCLR
 * F262  B7 30 30  STAA
 * F265  C6 0C  LDAB
 * F267  1E 30 80 09  BRSET
 * F26B  5A  DECB
 * F26C  26 F9  BNE
 * F26E  14 3A 01  BSET
 * F271  14 1A 02  BSET
 * F274  39  RTS
 */
