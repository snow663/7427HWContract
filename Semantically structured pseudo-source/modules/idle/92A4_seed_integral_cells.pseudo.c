/* BMHM $31 — 92A4..92F0;32 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/idle/iac_seed_cells.c
 * Finding: Coolant comparison CCR captured by TPA and restored twice by TAP, not two coolant reads. Two banks seeded in literal order, only high bytes and snapshots written. A/C additions independently reread selected calibration, saturate to FF on carry, preserve fractional bytes. Final baseline 50D4 to 02B1.
 * Open scope: TAP/IRQ history, raw owner bindings, varying calibration reads and hardware execution
 * Notation: contracts/machine_state.md, startup_operations.md,
 * retained_operations.md, acquisition_operations.md, environment_operations.md,
 * lag_iac_operations.md. Not a compilable firmware translation.
 */
machine_state iac_seed_cells_92A4()
{
    A=nzv8(read8(0x0006)); compare8(A,read8(0x4EB5)); A=CCR; // 92A4..92A9 TPA
    B=nzv8(read8(0x4EB2)); store8_nzv(0x02A7,B); store8_nzv(0x02A9,B); // 92AA..92B0
    tap_ccr(A); // 92B3
    if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0); // 92B4..92C0
    if(C) B=nzv8(0xFF); // 92C2
    store8_nzv(0x02AA,B); store8_nzv(0x02AC,B); // 92C4/92C7
    B=nzv8(read8(0x4EB1)); store8_nzv(0x029D,B); store8_nzv(0x029F,B); // 92CA..92D0
    tap_ccr(A); // 92D3
    if(C) B=add8(B,read8(0x4EB4),0); else B=add8(B,read8(0x4EB3),0); // 92D4..92E0
    if(C) B=nzv8(0xFF); // 92E2
    store8_nzv(0x02A0,B); store8_nzv(0x02A2,B); // 92E4/92E7
    A=nzv8(read8(0x50D4)); store8_nzv(0x02B1,A); // 92EA/92ED
    PC=pull16(); transfer(PC); // 92F0
}

/* Exact reviewed PC/byte anchors:
 * 92A4  96 06  LDAA
 * 92A6  B1 4E B5  CMPA
 * 92A9  07  TPA
 * 92AA  F6 4E B2  LDAB
 * 92AD  F7 02 A7  STAB
 * 92B0  F7 02 A9  STAB
 * 92B3  06  TAP
 * 92B4  25 07  BCS
 * 92B6  FB 4E B3  ADDB
 * 92B9  25 07  BCS
 * 92BB  20 07  BRA
 * 92BD  FB 4E B4  ADDB
 * 92C0  24 02  BCC
 * 92C2  C6 FF  LDAB
 * 92C4  F7 02 AA  STAB
 * 92C7  F7 02 AC  STAB
 * 92CA  F6 4E B1  LDAB
 * 92CD  F7 02 9D  STAB
 * 92D0  F7 02 9F  STAB
 * 92D3  06  TAP
 * 92D4  25 07  BCS
 * 92D6  FB 4E B3  ADDB
 * 92D9  25 07  BCS
 * 92DB  20 07  BRA
 * 92DD  FB 4E B4  ADDB
 * 92E0  24 02  BCC
 * 92E2  C6 FF  LDAB
 * 92E4  F7 02 A0  STAB
 * 92E7  F7 02 A2  STAB
 * 92EA  B6 50 D4  LDAA
 * 92ED  B7 02 B1  STAA
 * 92F0  39  RTS
 */
