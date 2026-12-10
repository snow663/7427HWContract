/* BMHM $31 — $E2FB–$E303.
 * Raw battery selects the injector offset before the phase gate is evaluated.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state injector_offset_E2FB() {
LE2FB: A=nzv8(read8(0x00A7));
LE2FD: X=nzv16(0x4B05);
LE300: call_resident(0xF4C1,0xE303);
LE303: write8(0x0256,nzv8(A));
    transfer(0xE306); // Native fall-through.
}

/* Exact reviewed PC/byte anchors:
 * E2FB  96 A7  LDAA
 * E2FD  CE 4B 05  LDX
 * E300  BD F4 C1  JSR
 * E303  B7 02 56  STAA
 */
