/* BMHM $31 — $F715–$F736.
 * Qualify the engine selector independently of final cooldown cleanup. Rearm the BLM reset edge only on the admitted branch.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state service_engine_F715() {
LF715: if ((read8(0x0042) & 0x01) == 0) transfer(0xF739);
LF719: A=nzv8(read8(0x038E));
LF71C: sub8(A,0x04);
LF71E: if (!Z) transfer(0xF739);
LF720: write8(0x003B,nzv8(read8(0x003B) | 0x10));
LF723: A=nzv8(read8(0x0391));
LF726: nzv8(A & 0x10);
LF728: if (Z) goto LF736;
LF72A: if ((read8(0x0045) & 0x10) == 0x10) transfer(0xF739);
LF72E: call_resident(0xF280,0xF731);
LF731: write8(0x0045,nzv8(read8(0x0045) | 0x10));
LF734: transfer(0xF739);
LF736: write8(0x0045,nzv8(read8(0x0045) & 0xEF));
    transfer(0xF739); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * F715  13 42 01 20  BRCLR
 * F719  B6 03 8E  LDAA
 * F71C  81 04  CMPA
 * F71E  26 19  BNE
 * F720  14 3B 10  BSET
 * F723  B6 03 91  LDAA
 * F726  85 10  BITA
 * F728  27 0C  BEQ
 * F72A  12 45 10 0B  BRSET
 * F72E  BD F2 80  JSR
 * F731  14 45 10  BSET
 * F734  20 03  BRA
 * F736  15 45 10  BCLR
 */
