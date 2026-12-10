/* BMHM $31 — $E477–$E490.
 * Nonrunning bypasses the activity-age clear that is used by the fault routes.
 * Conventions: contracts/machine_state.md and startup_operations.md.
 */
machine_state closed_loop_fault_gate_E477() {
LE477: if ((read8(0x004F) & 0x10) == 0) goto LE490;
LE47B: if ((read8(0x0019) & 0x0C) == 0) goto LE481;
LE47F: goto LE48D;
LE481: if ((read8(0x0072) & 0x40) == 0x40) goto LE48D;
LE485: if ((read8(0x0018) & 0x30) == 0) transfer(0xE493);
LE489: if ((read8(0x0050) & 0x80) == 0) transfer(0xE493);
LE48D: clear_memory8(0x0241);
LE490: transfer(0xE516);
}

/* Exact reviewed PC/byte anchors:
 * E477  13 4F 10 15  BRCLR
 * E47B  13 19 0C 02  BRCLR
 * E47F  20 0C  BRA
 * E481  12 72 40 08  BRSET
 * E485  13 18 30 0A  BRCLR
 * E489  13 50 80 06  BRCLR
 * E48D  7F 02 41  CLR
 * E490  7E E5 16  JMP
 */
