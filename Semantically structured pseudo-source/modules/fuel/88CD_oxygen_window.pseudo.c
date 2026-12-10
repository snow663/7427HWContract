/* BMHM $31 — $88CD–$88E6.
 * Use the P window carried in B. Integrator entry pulled the native stack byte.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state oxygen_window_88CD() {
L88CD: A=nzv8(read8(0x027C));
L88D0: sub8(A,B);
L88D1: if (C || Z) goto L88E2;
L88D3: B=add8(B,read8(0x494E));
L88D6: if (!C) goto L88DA;
L88D8: B=nzv8(0xFF);
L88DA: sub8(A,B);
L88DB: if (!C) goto L88E2;
L88DD: clear_memory8(0x027A);
L88E0: transfer(0x88E9);
L88E2: if ((read8(0x0052) & 0x80) == 0) transfer(0x88E9);
L88E6: clear_memory8(0x027A);
    transfer(0x88E9); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * 88CD  B6 02 7C  LDAA
 * 88D0  11  CBA
 * 88D1  23 0F  BLS
 * 88D3  FB 49 4E  ADDB
 * 88D6  24 02  BCC
 * 88D8  C6 FF  LDAB
 * 88DA  11  CBA
 * 88DB  24 05  BCC
 * 88DD  7F 02 7A  CLR
 * 88E0  20 07  BRA
 * 88E2  13 52 80 03  BRCLR
 * 88E6  7F 02 7A  CLR
 */
