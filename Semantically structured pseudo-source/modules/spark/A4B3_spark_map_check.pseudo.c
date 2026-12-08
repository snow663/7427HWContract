/* BMHM $31 — A4B3..A4E9;21 rooted starts
 * Admission: scoped_verified; instruction-indexed effects, original PC labels.
 * Legacy context: pseudo-source/src/spark/spark_map_check.c
 * Finding: Clear paired MAP indications first. Old count strictly greater than limit sets both fault bits without increment; other conditions reset or wrap count. No cached samples across gates.
 * Open scope: Joined execution of semantic notation, live bus/interrupt and stack alias permutations, physical output and independent full review remain open
 * Notation: contracts/machine_state.md, startup_operations.md.
 * D aliases A:B. Compare preserves operand. Loads/stores set NZV, preserve C.
 * MUL only changes C from product bit7. FDIV uses the documented indeterminate
 * remainder on overflow. XGDX, PSH/PUL, TSX preserve flags. transfer nonreturning.
 * Not compilable firmware.
 */
machine_state spark_map_check_A4B3() {
LA4B3: write8(0x0018,nzv8(read8(0x0018) & ~ 0x10));
LA4B6: write8(0x006F,nzv8(read8(0x006F) & ~ 0x08));
LA4B9: if (((read8(0x006F) & 0x04))) goto LA4E1;
LA4BD: A=nzv8(read8(0x082E));
LA4C0: (void)sub8(A,read8(0x4E64));
LA4C3: if (!C) goto LA4E1;
LA4C5: A=nzv8(read8(0x0229));
LA4C8: (void)sub8(A,read8(0x4E66));
LA4CB: if (!C && !Z) goto LA4E6;
LA4CD: A=nzv8(read8(0x0061));
LA4CF: (void)sub8(A,read8(0x4E65));
LA4D2: if (C) goto LA4DC;
LA4D4: A=nzv8(read8(0x01D9));
LA4D7: (void)sub8(A,read8(0x4E67));
LA4DA: if (C || Z) goto LA4E1;
LA4DC: write8(0x0229,inc8(read8(0x0229)));
LA4DF: transfer(0xA4EC);
LA4E1: clear_memory8(0x0229);
LA4E4: transfer(0xA4EC);
LA4E6: write8(0x0018,nzv8(read8(0x0018) | 0x10));
LA4E9: write8(0x006F,nzv8(read8(0x006F) | 0x08));
    transfer(0xA4EC);
}

/* Exact reviewed PC/byte anchors:
 * A4B3  15 18 10  BCLR
 * A4B6  15 6F 08  BCLR
 * A4B9  12 6F 04 24  BRSET
 * A4BD  B6 08 2E  LDAA
 * A4C0  B1 4E 64  CMPA
 * A4C3  24 1C  BCC
 * A4C5  B6 02 29  LDAA
 * A4C8  B1 4E 66  CMPA
 * A4CB  22 19  BHI
 * A4CD  96 61  LDAA
 * A4CF  B1 4E 65  CMPA
 * A4D2  25 08  BCS
 * A4D4  B6 01 D9  LDAA
 * A4D7  B1 4E 67  CMPA
 * A4DA  23 05  BLS
 * A4DC  7C 02 29  INC
 * A4DF  20 0B  BRA
 * A4E1  7F 02 29  CLR
 * A4E4  20 06  BRA
 * A4E6  14 18 10  BSET
 * A4E9  14 6F 08  BSET
 */
