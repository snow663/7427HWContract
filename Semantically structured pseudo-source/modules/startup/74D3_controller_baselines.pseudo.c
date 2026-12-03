/* BMHM $31 — 74D3..74E9;9 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/system/controller_baselines.c;pseudo-source/src/drivers/board_latch.c
 * Finding: Legacy ordered board words, delays and gear byte agree; explicit D/A/B, CCR and JSR/RTS stack semantics restored.
 * Open scope: physical board meanings, delay timing and interrupt histories
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state controller_baselines_74D3()
{
    D = nzv16(0xD000); write16(0x3FCC,nzv16(D)); // 74D3/74D6
    call_resident(0xF3ED,0x74DC); // 74D9
    D = nzv16(0xDFFF); write16(0x3FEA,nzv16(D)); // 74DC/74DF
    call_resident(0xF3ED,0x74E5); // 74E2
    A = nzv8(1); write8(0x00D9,nzv8(A)); // 74E5/74E7
    PC = pull16(); transfer(PC); // 74E9
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 74D3  CC D0 00  LDD
 * 74D6  FD 3F CC  STD
 * 74D9  BD F3 ED  JSR
 * 74DC  CC DF FF  LDD
 * 74DF  FD 3F EA  STD
 * 74E2  BD F3 ED  JSR
 * 74E5  86 01  LDAA
 * 74E7  97 D9  STAA
 * 74E9  39  RTS
 */
