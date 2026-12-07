/* BMHM $31 — F2AA..F2FC;47 rooted starts
 * Admission: scoped_verified (static instruction and legacy source review).
 * Legacy context: pseudo-source/src/system/rom_checksum.c
 * Finding: Legacy restricted X=4008 byte sum and COP cadence agree. Preserve general incoming X alignment prefix, stack-temporary extraction, D/Y exchange and Y result, 8-byte unrolled additions with carry, actual COMA and wrap-to-zero exit. General alternate X entry is represented but not validated as a supported caller.
 * Open scope: unrooted/nonstandard X inputs, exact stack writes and flags under IRQ, hardware watchdog behavior
 * Notation: contracts/machine_state.md, startup_operations.md, retained_operations.md.
 * Not a compilable firmware translation.
 */
machine_state rom_checksum_F2AA()
{
    Y=nzv16(0); push16(X); A=pull8(); A=pull8(); // F2AA..F2B0
    B=clear8(); D=lsrd(D); D=lsrd(D); D=lsrd(D); // F2B1..F2B4
    push8(A); A=nzv8(B); // F2B5/F2B6
    if (!Z) { // F2B7
        do {
            B=nzv8(read8(X)); Y=u16(Y+B); X=inc16_z(X); // F2B9/F2BB/F2BD
            A=add8(A,0x20,0); // F2BE
        } while (!Z); // F2C0
    }
    B=nzv8(8); A=pull8(); // F2C2/F2C4
    for (;;) {
        do {
            swap(D,Y); // F2C5 XGDY, no flags
            for_each_in_order(i in {0,1,2,3,4,5,6,7}) {
                B=add8(B,read8(X+i),0); A=add8(A,0,C); // F2C7..F2E5
            }
            swap(D,Y); X=u16(X+B); A=inc8(A); // F2E7/F2E9/F2EA
        } while (!Z); // F2EB
        A=nzv8(0x55); write8(0x303A,nzv8(A)); // F2ED/F2EF
        A=nzv8(~A); C=1; write8(0x303A,nzv8(A)); // F2F2/F2F3 COMA
        A=clear8(); (void)sub16(X,0); // F2F6/F2F7
        if (Z) break; // F2FA
    }
    PC=pull16(); transfer(PC); // F2FC, Y=sum; X=0, D=0008 on normal exit
}

/* Exact reviewed PC/byte anchors:
 * F2AA  18 CE 00 00  LDY
 * F2AE  3C  PSHX
 * F2AF  32  PULA
 * F2B0  32  PULA
 * F2B1  5F  CLRB
 * F2B2  04  LSRD
 * F2B3  04  LSRD
 * F2B4  04  LSRD
 * F2B5  36  PSHA
 * F2B6  17  TBA
 * F2B7  27 09  BEQ
 * F2B9  E6 00  LDAB
 * F2BB  18 3A  ABY
 * F2BD  08  INX
 * F2BE  8B 20  ADDA
 * F2C0  26 F7  BNE
 * F2C2  C6 08  LDAB
 * F2C4  32  PULA
 * F2C5  18 8F  XGDY
 * F2C7  EB 00  ADDB
 * F2C9  89 00  ADCA
 * F2CB  EB 01  ADDB
 * F2CD  89 00  ADCA
 * F2CF  EB 02  ADDB
 * F2D1  89 00  ADCA
 * F2D3  EB 03  ADDB
 * F2D5  89 00  ADCA
 * F2D7  EB 04  ADDB
 * F2D9  89 00  ADCA
 * F2DB  EB 05  ADDB
 * F2DD  89 00  ADCA
 * F2DF  EB 06  ADDB
 * F2E1  89 00  ADCA
 * F2E3  EB 07  ADDB
 * F2E5  89 00  ADCA
 * F2E7  18 8F  XGDY
 * F2E9  3A  ABX
 * F2EA  4C  INCA
 * F2EB  26 D8  BNE
 * F2ED  86 55  LDAA
 * F2EF  B7 30 3A  STAA
 * F2F2  43  COMA
 * F2F3  B7 30 3A  STAA
 * F2F6  4F  CLRA
 * F2F7  8C 00 00  CPX
 * F2FA  26 C9  BNE
 * F2FC  39  RTS
 */
