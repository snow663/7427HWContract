/* BMHM $31 — 7100..7128;19 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/startup/reset_entry.c;pseudo-source/src/startup/reset_cpu.c
 * Finding: Legacy reset-entry delegates to a host task. Factory explicitly sets SP, relocates register base and performs ordered OPTION/TMSK2/OPT2/BPROT operations; CC7C call and port/board stores follow. No invented whole-CCR software reset.
 * Open scope: reset electrical admission and timed register restrictions; interrupt histories; remaining reset entry; downstream callee review
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state reset_prelude_7100()
{
    // Hardware reset supplies initial CCR and vector. Not a normal call.
    SP = nzv16(0x03FF);                    // 7100 LDS
    X = nzv16(0x1000); A = nzv8(3);        // 7103/7106
    write8(X + 0x3D, nzv8(A));             // 7108 INIT
    X = nzv16(0x3000);                    // 710A relocated base
    A = nzv8(0xB8); write8(X+0x39,nzv8(A)); // 710D/710F
    A = nzv8(3); write8(X+0x24,nzv8(A));  // 7111/7113
    write8(X+0x38,nzv8(read8(X+0x38)&0xDF)); // 7115 BCLR
    A = nzv8(0x1B); write8(X+0x35,nzv8(A)); // 7118/711A
    call_resident(0xCC7C,0x711F);          // 711C
    A = clear8();                         // 711F
    write8(X,nzv8(A)); write8(X+8,nzv8(A)); // 7120/7122
    A = nzv8(0x7F); B = nzv8(0xFF);       // 7124/7126
    write16(0x306E,nzv16(D));             // 7128
    transfer(0x712B);
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 7100  8E 03 FF  LDS
 * 7103  CE 10 00  LDX
 * 7106  86 03  LDAA
 * 7108  A7 3D  STAA
 * 710A  CE 30 00  LDX
 * 710D  86 B8  LDAA
 * 710F  A7 39  STAA
 * 7111  86 03  LDAA
 * 7113  A7 24  STAA
 * 7115  1D 38 20  BCLR
 * 7118  86 1B  LDAA
 * 711A  A7 35  STAA
 * 711C  BD CC 7C  JSR
 * 711F  4F  CLRA
 * 7120  A7 00  STAA
 * 7122  A7 08  STAA
 * 7124  86 7F  LDAA
 * 7126  C6 FF  LDAB
 * 7128  FD 30 6E  STD
 */
