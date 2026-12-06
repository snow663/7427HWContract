/* BMHM $31 — 746C..74D1;47 rooted starts
 * Admission: scoped_verified (static instruction review).
 * Legacy context: pseudo-source/src/system/ram_refresh.c;pseudo-source/src/system/stack_watermark.c;pseudo-source/src/system/background_pass.c
 * Finding: Legacy per-block refresh and watermark logic largely correct. CLR029B byte operand read, retained X across CLI, second saved-watermark read and WAI frame/wake/branch explicit. Mask per block, not whole loop.
 * Open scope: interrupt admission histories, actual wake events, ISR bodies and hardware aliases
 * Source: maps/structure/factory_global_instructions.csv; recorded ROM evidence.
 * Notation: contracts/machine_state.md and startup_operations.md.
 * Not a compilable firmware translation.
 */
machine_state foreground_746C()
{
L746C:
    if ((read8(0x0051)&4)==0) goto scan_stack; // 746C
    X = nzv16(read16(0x029B)); // 7470
    for (;;) {
        (void)sub16(X,0x0400); // 7473
        if (Z) { // 7476
            X = nzv16(0x0800); write16(0x029B,nzv16(X)); // 7478/747B
        }
        (void)sub16(X,0x0900); if (Z) break; // 747E/7481
        I = 1; // 7483
        for_each_in_order(offset in {0,2,4,6,8,10,12,14}) {
            D = nzv16(read16(X+offset)); // 7484..74A0
            write16(X+offset,nzv16(D)); // 7486..74A2
        }
        B = nzv8(0x10); X = u16(X+B); // 74A4/74A6
        write16(0x029B,nzv16(X)); // 74A7
        cli_with_admission_rule(); // 74AA; next BRA 74AB
    }
    clear_memory8(0x029B); // 74AD byte only
    write8(0x0051,nzv8(read8(0x0051)&0xFB)); // 74B0
scan_stack:
    cli_with_admission_rule(); // 74B3; next LDX
    X = nzv16(0x03B0); // 74B4
    for (;;) {
        A = nzv8(read8(X)); if (!Z) break; // 74B7/74B9
        (void)sub16(X,0x03FF); if (!C) break; // 74BB/74BE
        X = inc16_z(X); // 74C0
    } // 74C1
    D = nzv16(read16(0x02D1)); // 74C3
    if (!Z) { // 74C6
        (void)sub16(X,read16(0x02D1)); // 74C8
        if (!C) goto wait; // 74CB
    }
    write16(0x02D1,nzv16(X)); // 74CD
wait:
    wai_prestack_and_wait(0x74D1); // 74D0
    goto L746C; // 74D1
}

/* Exact reviewed PC/byte anchors (not executable statements):
 * 746C  13 51 04 43  BRCLR
 * 7470  FE 02 9B  LDX
 * 7473  8C 04 00  CPX
 * 7476  26 06  BNE
 * 7478  CE 08 00  LDX
 * 747B  FF 02 9B  STX
 * 747E  8C 09 00  CPX
 * 7481  27 2A  BEQ
 * 7483  0F  SEI
 * 7484  EC 00  LDD
 * 7486  ED 00  STD
 * 7488  EC 02  LDD
 * 748A  ED 02  STD
 * 748C  EC 04  LDD
 * 748E  ED 04  STD
 * 7490  EC 06  LDD
 * 7492  ED 06  STD
 * 7494  EC 08  LDD
 * 7496  ED 08  STD
 * 7498  EC 0A  LDD
 * 749A  ED 0A  STD
 * 749C  EC 0C  LDD
 * 749E  ED 0C  STD
 * 74A0  EC 0E  LDD
 * 74A2  ED 0E  STD
 * 74A4  C6 10  LDAB
 * 74A6  3A  ABX
 * 74A7  FF 02 9B  STX
 * 74AA  0E  CLI
 * 74AB  20 C6  BRA
 * 74AD  7F 02 9B  CLR
 * 74B0  15 51 04  BCLR
 * 74B3  0E  CLI
 * 74B4  CE 03 B0  LDX
 * 74B7  A6 00  LDAA
 * 74B9  26 08  BNE
 * 74BB  8C 03 FF  CPX
 * 74BE  24 03  BCC
 * 74C0  08  INX
 * 74C1  20 F4  BRA
 * 74C3  FC 02 D1  LDD
 * 74C6  27 05  BEQ
 * 74C8  BC 02 D1  CPX
 * 74CB  24 03  BCC
 * 74CD  FF 02 D1  STX
 * 74D0  3E  WAI
 * 74D1  20 99  BRA
 */
