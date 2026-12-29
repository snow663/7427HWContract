/* BMHM $31 — ordinary TOC3 tick service, $7B6D–$7BA6.
 * IAC step, current ADC and input acquisition, then current control/publication.
 * Called before the busy gate, including busy entries. Catch-up bypasses it.
 * Callee bodies and physical ADC/output behavior have separate evidence.
 * Conventions: contracts/machine_state.md, startup_operations.md.
 */
machine_state toc3_fast_service_7B6D() {
L7B6D: call_resident(0x91A3,0x7B70);
L7B70: I=1;
L7B71: A=nzv8(0x07);
L7B73: write8(0x3030,nzv8(A));
L7B76: X=nzv16(0x3000);
L7B79: if (!(read8(u16(X+0x30)) & 0x80)) goto L7B79;

    // Accumulate four ordered byte reads into D, then round the quotient.
L7B7D: A=clear8();
L7B7E: B=nzv8(read8(0x3031));
L7B81: B=add8(B,read8(0x3032));
L7B84: A=add8(A,0,C);
L7B86: B=add8(B,read8(0x3033));
L7B89: A=add8(A,0,C);
L7B8B: B=add8(B,read8(0x3034));
L7B8E: A=add8(A,0,C);
L7B90: D=lsrd(D);
L7B91: D=lsrd(D);
L7B92: B=add8(B,0,C);
L7B94: write8(0x014E,nzv8(B));
L7B97: call_resident(0xF245,0x7B9A);
L7B9A: cli_with_admission_rule();
L7B9B: call_resident(0x7C13,0x7B9E);

    // Reload the command after the callee, then issue the full board word.
L7B9E: B=nzv8(read8(0x014C));
L7BA1: A=nzv8(0x06);
L7BA3: write16(0x3068,nzv16(D));
L7BA6: PC=pull16(); transfer(PC);
}

/* Exact reviewed PC/byte anchors:
 * 7B6D  BD 91 A3  JSR
 * 7B70  0F  SEI
 * 7B71  86 07  LDAA
 * 7B73  B7 30 30  STAA
 * 7B76  CE 30 00  LDX
 * 7B79  1F 30 80 FC  BRCLR
 * 7B7D  4F  CLRA
 * 7B7E  F6 30 31  LDAB
 * 7B81  FB 30 32  ADDB
 * 7B84  89 00  ADCA
 * 7B86  FB 30 33  ADDB
 * 7B89  89 00  ADCA
 * 7B8B  FB 30 34  ADDB
 * 7B8E  89 00  ADCA
 * 7B90  04  LSRD
 * 7B91  04  LSRD
 * 7B92  C9 00  ADCB
 * 7B94  F7 01 4E  STAB
 * 7B97  BD F2 45  JSR
 * 7B9A  0E  CLI
 * 7B9B  BD 7C 13  JSR
 * 7B9E  F6 01 4C  LDAB
 * 7BA1  86 06  LDAA
 * 7BA3  FD 30 68  STD
 * 7BA6  39  RTS
 */
