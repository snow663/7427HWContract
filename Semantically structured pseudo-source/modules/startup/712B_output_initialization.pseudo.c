/* BMHM $31 — 712B..7162;23 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/startup/reset_outputs.c;pseudo-source/src/drivers/board_latch.c
 * Finding: Live ROM[400B].0 selects B93A/B91A; legacy precomputed word abstracts that read. Two literal F3ED delays omitted from reset_outputs; retain ordered readback, SCI word read and 29 word stores.
 * Open scope: board electrical interpretation, timing and interrupt histories
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state reset_outputs_712B()
{
    X = nzv16(0xB93A); Y = nzv16(0x400B); // 712B/712E
    if ((read8(Y)&1)!=0) X = nzv16(0xB91A); // 7132/7137
    write16(0x3FFC,nzv16(X)); // 713A
    call_resident(0xF3ED,0x7140); // 713D
    D = nzv16(read16(0x3FFC)); // 7140
    call_resident(0xF3ED,0x7146); // 7143
    B = nzv8(B&0xFB); B = nzv8(B|8); // 7146/7148
    write16(0x3FFC,nzv16(D)); // 714A
    X = nzv16(0x3000); // 714D
    D = nzv16(read16(X+0x2E)); // 7150 SCSR/SCDR
    B = nzv8(0x26); write8(X+0x2D,nzv8(B)); // 7152/7154
    X = nzv16(0x3FC0); A = clear8(); B = clear8(); // 7156/7159/715A
    do {
        write16(X,nzv16(D)); // 715B
        X = inc16_z(X); X = inc16_z(X); // 715D/715E
        (void)sub16(X,0x3FFA); // 715F
    } while (!Z); // 7162; 29 stores; excludes 3FFA
    transfer(0x7164);
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 712B  CE B9 3A  LDX
 * 712E  18 CE 40 0B  LDY
 * 7132  18 1F 00 01 03  BRCLR
 * 7137  CE B9 1A  LDX
 * 713A  FF 3F FC  STX
 * 713D  BD F3 ED  JSR
 * 7140  FC 3F FC  LDD
 * 7143  BD F3 ED  JSR
 * 7146  C4 FB  ANDB
 * 7148  CA 08  ORAB
 * 714A  FD 3F FC  STD
 * 714D  CE 30 00  LDX
 * 7150  EC 2E  LDD
 * 7152  C6 26  LDAB
 * 7154  E7 2D  STAB
 * 7156  CE 3F C0  LDX
 * 7159  4F  CLRA
 * 715A  5F  CLRB
 * 715B  ED 00  STD
 * 715D  08  INX
 * 715E  08  INX
 * 715F  8C 3F FA  CPX
 * 7162  26 F7  BNE
 */
