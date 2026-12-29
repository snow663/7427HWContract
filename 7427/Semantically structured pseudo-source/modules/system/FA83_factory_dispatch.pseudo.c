/* BMHM $31 — $FA83–$FA9B.
 * Enable IRQs, service the watchdog, then capture the accepted ID in B. The heartbeat preserves that captured ID.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state factory_dispatch_FA83() {
LFA83: cli_with_admission_rule();
LFA84: D=nzv16(0xAA55);
LFA87: write8(0x303A,nzv8(A));
LFA8A: write8(0x303A,nzv8(B));
LFA8D: B=nzv8(read8(0x0364));
LFA90: sub8(B,0x02);
LFA92: if (Z) transfer(0xFA9F);
LFA94: call_resident(0xF3E4,0xFA97);
LFA97: sub8(B,0x03);
LFA99: if (!Z) transfer(0xFAA9);
LFA9B: if ((read8(0x0001) & 0x01) == 0) transfer(0xFAA9);
    transfer(0xFA9F); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * FA83  0E  CLI
 * FA84  CC AA 55  LDD
 * FA87  B7 30 3A  STAA
 * FA8A  F7 30 3A  STAB
 * FA8D  F6 03 64  LDAB
 * FA90  C1 02  CMPB
 * FA92  27 0B  BEQ
 * FA94  BD F3 E4  JSR
 * FA97  C1 03  CMPB
 * FA99  26 0E  BNE
 * FA9B  13 01 01 0A  BRCLR
 */
