/* BMHM $31: 7AA5;A5D8;FF90;FF93;FF96;5 alternate starts
 * Admission: scoped_verified. No rooted caller established; do not schedule.
 * External caller reachability and downstream target behavior remain open; only the literal five instructions are reviewed
 * Source: alternate_instruction_pseudocode.md and recorded BMHM bytes.
 * RTS pulls a big-endian PC from SP+1/SP+2 and advances SP by two;
 * BRA/JMP change PC only. No arithmetic flags are changed by these instructions.
 * Target bodies are separate review scopes, not implied by these stubs.
 */
machine_state alternate_7AA5() { PC=pull16(); transfer(PC); } // 7AA5
machine_state alternate_A5D8() { transfer(0xA5D7); } // A5D8
machine_state alternate_FF90() { transfer(0x9899); } // FF90
machine_state alternate_FF93() { transfer(0xA3FA); } // FF93
machine_state alternate_FF96() { transfer(0xF326); } // FF96

/* Exact reviewed PC/byte anchors:
 * 7AA5  39  RTS
 * A5D8  20 FD  BRA
 * FF90  7E 98 99  JMP
 * FF93  7E A3 FA  JMP
 * FF96  7E F3 26  JMP
 */
